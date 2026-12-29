import argparse
import fnmatch
import pathlib
import os
import re
import sys
import urllib.request
from urllib.parse import urlencode # getCapabilities
import urllib.error
import xml.etree.ElementTree as ET
# from pyproj import CRS

import rack.config
import rack.log
import rack.variables


logger = rack.log.logger.getChild(pathlib.Path(__file__).stem)

# maps.wms_BBOX=-15000,6508000,625000,6892000_MAPCONF=geoserver-natural_PROJ=3067_SIZE=1280,768.png
# http://map.fmi.fi/geoserver/wms?service=WMS&version=1.3.0&request=GetMap&format=image/png&layers=world-map-combo-en&srs=EPSG:3067&bbox=-15000,6508000,625000,6892000&width=1280&height=768    
# https://ows.terrestris.de/osm/service?SERVICE=WMS&VERSION=1.3.0&REQUEST=GetMap&LAYERS=OSM-WMS&STYLES=&CRS=EPSG:3857&BBOX=2610000,7500000,2620000,7510000&WIDTH=800&HEIGHT=600&FORMAT=image/png
server_conf = {
        "internal-mundialis": {
            "endpoint": "https://ows.mundialis.de/osm/service",
            "layers": [
                "OSM-WMS", # (standard map)
                "TOPO-WMS", # (terrain colored)
                "TOPO-OSM-WMS" # (overlay combo)
            ],
            "epsg": [3035, 4326] # (EPSG:3067 is default, but also support 4326)
        },
        "internal-fmi": {
            "endpoint": "http://map.fmi.fi/geoserver/wms",
            "version": "1.3.0",
            "layers": ["world-map-combo-en"], # (standard map)
            "epsg": [4326, 3035, 3067, 5120] # (EPSG:3067 is default, but also support 4326)
        },
        "internal-terrestris": {
            "endpoint": "https://ows.terrestris.de/osm/service",
            "version": "1.3.0",
            "layers": ["OSM-WMS"], # default, but shoud be more?
        },
        "internal-nasa-neo": {
            "endpoint": "https://neo.sci.gsfc.nasa.gov/wms", 
            "version": "1.3.0",
            "layers": ["MODIS_Terra_CorrectedReflectance_TrueColor"]    
        }
        
    }

GEO_CONF_PATH_SYNTAX  = "geoconf/geo-{key}" # (default path syntax for geoconf files)
SERVER_CONF_PATH_SYNTAX  = "geoconf/server-{key}" # (default path syntax for geoconf files)
#MAP_CACHE_PATH_SYNTAX = "./mapcache/{mapServer}/{CRS}/BBOX={BBOX}_LAYERS={layers}_SIZE={WIDTH},{HEIGHT}_STYLES={styles}.png" # (default path syntax for cached map files)
MAP_CACHE_PATH_SYNTAX = "./mapcache/{CRS}/BBOX={BBOX}_LAYERS={layers}_SIZE={WIDTH},{HEIGHT}_STYLES={styles}.png" # (default path syntax for cached map files)

def build_parser() -> argparse.ArgumentParser:

    parser = argparse.ArgumentParser(
        description="Example app with JSON config support")

    add_arguments(parser)

    return parser


def print_argument_help(parser: argparse.ArgumentParser, name: str) -> bool:
    """Print help (incl. default value) for a single named argument, e.g. 'cache' or '--cache'.

    Returns True if a matching argument was found and printed.
    """

    key = name.lstrip('-').upper()
    for action in parser._actions:
        candidates = [opt.lstrip('-').upper() for opt in action.option_strings]
        if action.dest:
            candidates.append(action.dest.upper())
        if key in candidates:
            # Show the default here only, not in the general -h listing.
            formatter = argparse.ArgumentDefaultsHelpFormatter(prog=parser.prog)
            formatter.add_argument(action)
            print(formatter.format_help().strip())
            return True

    return False


def add_basic_arguments(parser: argparse.ArgumentParser) -> argparse.ArgumentParser:

    # NOTE: keep None's as default for optional args, 
    # so GEOCONF can override only those with None value.
    parser.add_argument(
        "--BBOX",
        default=None,
        #default='6,51.3,49,70.2',
        metavar="<lonLL,latLL,lonUR,latUR>",
        help="Bounding box [cBBox]")  # FMI Scandinavia

    parser.add_argument(
        "--PROJ",
        #"--EPSG",
        default=None,
        metavar="<epsg>",
        help="EPSG code of the target projection (CRS), e.g. 3067 or 4326")

    parser.add_argument(
        "--SIZE",
        default=None,
        #default="800,800",
        metavar="<width>[,<height>]",
        help="Requested map image size in pixels (e.g. 800,600)")

    parser.add_argument(
        "--GEOCONF",
        metavar="<KEY>|<filepath>-<KEY>.json>",
        help="Read BBOX, PROJ, SIZE from file, default: map/geo-<KEY>.json or .cnf")



def add_arguments(parser: argparse.ArgumentParser) -> argparse.ArgumentParser:
    
    add_basic_arguments(parser)

    parser.add_argument(
        "--mapLayers",
        type=str,
        default="",
        help="Layers to request, comma-separated, e.g. 'OSM-WMS,TOPO-WMS'") 

    parser.add_argument(
        "--mapFile",
        type=str,
        default="",
        metavar="<filename>",
        help="Filename of the map file to save, e.g. 'my-map.png'") 

    parser.add_argument(
        "--mapStyles",
        type=str,
        default="",
        #metavar="",
        help="WMS style name(s) to request, comma-separated")

    parser.add_argument(
        "--mapServer",
        type=str,
        default=None,
        metavar="<name>[,<name>…]",
        help=(
            "WMS server(s) to search. Accepts a single built-in name "
            f"(one of {list(server_conf.keys())}), "
            "a comma-separated list ('internal-mundialis,internal-fmi'), "
            "or a fnmatch-style glob ('internal-*'). "
            "Omit (or use '*') to search all configured servers automatically."
        )
    )

    # TODO LINK GEOCONF
    parser.add_argument(
        "--mapCache",
        default=MAP_CACHE_PATH_SYNTAX,
        metavar="<syntax>",
        help="Path pattern for the cached map file")

    parser.add_argument(
        "--mapForce",
        action='store_true',
        help="bypass cache and force retrieval of map from server") 

    parser.add_argument(
        "OUTFILE",
        nargs='*',
        metavar="<path>",
        help=(
            "One or more literal output paths for the desired map file(s). "
            "Internal variables (CRS, BBOX, layers, SIZE, …) are derived from each path "
            f"using the cache syntax ({MAP_CACHE_PATH_SYNTAX!r}). "
            "Missing files are retrieved from the WMS server."
        ),
    )

    parser.add_argument(
        "--mapLink",
        type=str,
        default=None,
        metavar="path/filename.png",
        help="Link cached file at this path")

    parser.add_argument(
        "--get_layers",
        action='store_true',
        help="Show all available layers from the WMS server")

    parser.add_argument(
        "--show_layer",
        type=str,
        default=None,
        metavar="<layer_name>",
        help="Show details for a specific WMS layer")

    return parser
    




# EPSG codes registered with (north, east)/(lat, lon) axis order rather than
# (east, north)/(lon, lat). WMS 1.3.0 (CRS=) requires BBOX in the CRS's registered
# axis order, so these need swapping; WMS < 1.3.0 (SRS=) always used (lon,lat)-like
# order, regardless of CRS. This is a property of each specific EPSG definition, not
# just "geographic vs projected": e.g. 3035 is projected but still north/east.
# Extend this set if other such CRSs are used, e.g. 4269 (NAD83).
LATLON_AXIS_EPSG = {4326, 4258, 3035, 5120}


def bbox_needs_swap(version:str, crs:str|int) -> bool:
    """
    Return True if WMS 1.3.0 expects BBOX coordinates in Y,X order
    for the given CRS.

    Assumes the application's internal BBOX order is always:
        xmin, ymin, xmax, ymax
    """
    try:
        major, minor = str(version).split('.')[:2]
        version_tuple = (int(major), int(minor))
    except (ValueError, AttributeError):
        return False

    if version_tuple < (1, 3):
        return False

    if isinstance(crs, str):
        crs = crs.rsplit(':', 1)[-1]

    try:
        epsg = int(crs)
    except (TypeError, ValueError):
        return False

    return epsg in LATLON_AXIS_EPSG

"""
from pyproj import CRS
def bbox_needs_swap_CRS_based(version:str, crs:str|int) -> bool:
    "
    Return True if WMS 1.3.0 expects BBOX coordinates in Y,X order
    for the given CRS.

    Assumes the application's internal BBOX order is always:
        xmin, ymin, xmax, ymax
    "
    if version < "1.3.0":
        return False

    if type(crs) is int:
        crs = f"EPSG:{crs}"

    crs = CRS.from_user_input(crs)

    if len(crs.axis_info) < 2:
        return False

    axis1 = crs.axis_info[0]
    axis2 = crs.axis_info[1]

    return (
        axis1.direction.lower() in ("north", "south")
        and axis2.direction.lower() in ("east", "west")
    )
"""

def construct_http_get(defaults: dict,
                    layers, 
                    BBOX,
                    CRS,
                    EPSG=0,
                    SIZE="",
                    WIDTH=800,
                    HEIGHT=600,
                    styles="", 
                    #format="image/png",
                    **args) -> dict:

    get_params = {} #defaults.copy()
    # keys = args2.keys()

    for (k,v) in defaults.items():
        if k in ["endpoint"]:
            continue
        if k in args and args[k] != None:
            v = args[k]
        get_params[k] = v

    get_params["layers"] = layers 
    get_params["styles"] = styles 



    if not CRS:
        CRS = f"EPSG:{EPSG}"
    get_params["CRS"] = CRS

    if SIZE:
        (WIDTH,HEIGHT) = rack.typical(SIZE, tuple, separator=',')
    get_params["WIDTH"]  = WIDTH
    get_params["HEIGHT"] = HEIGHT

    VERSION = defaults.get('VERSION')
    # CLI/API convention: always lonLL,latLL,lonUR,latUR.
    BBOX = rack.typical(BBOX, tuple, separator=',')
    if bbox_needs_swap(VERSION, CRS): #args.get('PROJ')):
        lonLL, latLL, lonUR, latUR = BBOX
        BBOX = (latLL, lonLL, latUR, lonUR)
        logger.info(f"WMS {VERSION} + EPSG:{EPSG}: swapping BBOX axis order -> {BBOX}")
    get_params["BBOX"] = rack.typical(BBOX, str, separator=',')
        # args['BBOX'].strip() # Remove possible quotes, e.g. from JSON string.

    get_params["format"] = "image/png"
    # logger.info(get_params)
    # print(get_params)
    return get_params

def get_cache_path(cache_syntax:str, **kw_args):
    try:
        return cache_syntax.format(**kw_args)
    except KeyError as e:
        logger.warning(f"Args: {kw_args}")
        logger.error(f"Missing key in cache syntax= {cache_syntax}: {e}")
        raise


def extract_wms_error(text):
    """Try to extract a readable WMS ServiceException / ExceptionText."""
    try:
        root = ET.fromstring(text)

        # Common WMS exception formats
        for elem in root.iter():
            tag = elem.tag.lower()
            if tag.endswith("serviceexception") or tag.endswith("exceptiontext"):
                if elem.text and elem.text.strip():
                    return elem.text.strip()

        # Fallback: return whole XML/text
        return text.strip()

    except ET.ParseError:
        return text.strip()

def suggest_server_conf(server: str): # -> dict:
    """No server conf found for `server`, neither built in nor as a file.

    Create a template file at geoconf/server-<server>.json by copying the
    first entry of rack.maps.server_conf, so there's a starting point to edit.
    """
    #SERVER_CONF_PATH_SYNTAX
    #filepath = pathlib.Path(f'geoconf/server-{server}.json')
    filepath = pathlib.Path(SERVER_CONF_PATH_SYNTAX.format(key=server)+'.json')
    template_name, template = next(iter(server_conf.items()))
    conf = dict(template)

    logger.warning(
        f"No server conf found for '{server}' (in code or file). "
        f"Creating a template at {filepath}' - please edit it." # , copied from '{template_name}
    )
    logger.info(
        f"Copying from: '{template_name}"
    )

    os.makedirs(filepath.parent, exist_ok=True)
    rack.config.write(str(filepath), conf)
    


def get_server_conf(server:str="", layers:str="", epsg:int=None) -> dict:
    """ Todo

        Tries to find a server conf with given name.
        If found, optionally checks if desired layers and projection (epsg) exists.
    """

    logger.debug(f"First, looking for built-in config for server='{server}', layer='{layers}'")
    if layers:
        layers = rack.typical(layers, [str])
    else:
        layers = []


    conf = dict(server_conf)
    
    if server:
        if server in conf:
            logger.info(f"Found built-in config for server='{server}'")
            v = conf[server]
        else:
            logger.info(f"Searching for conf FILE server='{server}'")
            # Not a built-in server: look for a file-based conf next.
            # (Built directly, not via path_syntax: resolve_path only auto-applies
            # path_syntax for ALL-CAPS-style keys, and server names are lowercase.)
            # filename = f'geoconf/server-{server}'
            # filename = pathlib.Path(f'geoconf/server-{server}.json')
            filename = pathlib.Path(SERVER_CONF_PATH_SYNTAX.format(key=server))

            v = rack.config.read(filename, formats=['.json', '.cnf'], lenient=True)
            if v:
                logger.info(f"Found server conf file '{filename}' for '{server}'.")
            else:
                suggest_server_conf(server)
                sys.exit(1)

        supported_layers = set(v.get("layers", []))
        if layers:
            # Override server's default layers with requested layers
            if not supported_layers.intersection(set(layers)):
                logger.warning(f"Server '{server}' may not have all layers '{layers}' in its configuration: {supported_layers}.")
            v["layers"] = layers
        
        if epsg is not None:
            supported_epsg = v.get("epsg", [])
            if epsg in supported_epsg:
                logger.info(f"Server '{server}' supports EPSG:{epsg}.")
                v["CRS"] = f"EPSG:{epsg}"
            else:
                logger.warning(f"Server '{server}' does not support EPSG:{epsg} in its configuration: {supported_epsg}. Using default CRS.")
        else:
            #raise ValueError(f"Server '{server}' does not have layer '{layers}' in its configuration.")
            #raise KeyError(f"EPSG' {epsg}' not found in configuration.")
            pass
        logger.info(f"Server '{server}' :{v}.")
        return v
    
    # Try exact match first, then look for layer in any server config.
    for (k,v) in conf.items():
        supported_layers = set(v.get("layers", []))
        if supported_layers.issuperset(set(layers)):
            logger.info(f"Found server '{k}' providing all the layers {layers} in its configuration.")
            v["layers"] = layers # Override with requested layers, if server provides all of them.
            return v
        else:
            logger.info(f"Server '{k}' does not have layer '{layers}' in its configuration: {supported_layers}.")

    # Try exact match first, then look for layer in any server config.
    for (k,v) in conf.items():
        supported_layers = set(v.get("layers", []))
        if supported_layers.intersection(set(layers)):
            logger.info(f"Found server '{k}' providing some of the layers {layers} in its configuration: {supported_layers}.")
            v["layers"] = list(supported_layers.intersection(set(layers))) # Note: order mat change?
            return v
        else:
            logger.info(f"Server '{k}' does not have layer '{layers}' in its configuration: {supported_layers}.")

    raise ValueError(f"No layer '{layers}' configurations.")


def find_servers(
    layers: list | None = None,
    epsg: int | None = None,
    server_pattern: str | None = None,
) -> list:
    """Return all configured servers supporting the requested layers and CRS.

    Args:
        layers:         Required WMS layer names; all must be available.
                        ``None`` or empty list → no layer filter.
        epsg:           Required EPSG code, or ``None`` for no CRS filter.
        server_pattern: Comma-separated server names or fnmatch globs
                        (e.g. ``"internal-*"`` or ``"internal-mundialis,internal-fmi"``).
                        ``None`` or ``"*"`` searches all built-in servers.

    Returns:
        List of ``(server_name, conf_dict)`` pairs.  Full layer-set matches
        precede partial matches; within each group the original conf order is
        preserved.  Each ``conf_dict["layers"]`` contains only the matched
        subset (in the requested order); the original full list is in
        ``conf_dict["_full_layers"]``.
    """
    all_confs = dict(server_conf)   # start from built-ins

    # Resolve which servers to consider, filtering by pattern if given.
    if server_pattern and server_pattern.strip() not in ('', '*'):
        patterns = [p.strip() for p in server_pattern.split(',') if p.strip()]
        matched_names = [
            name for name in all_confs
            if any(fnmatch.fnmatch(name, pat) for pat in patterns)
        ]
        # Exact names that didn't match built-ins: try file-based conf.
        for pat in patterns:
            if any(c in pat for c in ('*', '?', '[')):
                continue
            if pat not in all_confs:
                filename = pathlib.Path(SERVER_CONF_PATH_SYNTAX.format(key=pat))
                v = rack.config.read(filename, formats=['.json', '.cnf'], lenient=True)
                if v:
                    all_confs[pat] = v
                    matched_names.append(pat)
                else:
                    logger.warning(f"Server '{pat}' not found (built-in or file).")
        candidates = {n: all_confs[n] for n in matched_names}
    else:
        candidates = all_confs

    layer_set = set(layers) if layers else set()
    full_matches:    list = []
    partial_matches: list = []

    for name, conf in candidates.items():
        supported_layers = set(conf.get('layers', []))
        supported_epsg   = conf.get('epsg', [])

        # CRS filter: skip if server declares EPSG support and the requested code is absent.
        if epsg is not None and supported_epsg and epsg not in supported_epsg:
            logger.debug(f"Server '{name}': EPSG:{epsg} not in {supported_epsg}")
            continue

        # Layer filter.
        common = supported_layers & layer_set
        if layer_set and not common:
            logger.debug(f"Server '{name}': no layers in common with {layer_set}")
            continue

        entry = dict(conf)
        entry['_full_layers'] = sorted(supported_layers)
        # Preserve requested order; include only layers this server actually supports.
        entry['layers'] = (
            [l for l in layers if l in supported_layers]
            if layer_set else sorted(supported_layers)
        )

        if not layer_set or layer_set.issubset(supported_layers):
            full_matches.append((name, entry))
        else:
            partial_matches.append((name, entry))

    return full_matches + partial_matches


def _query_servers(layers: list, epsg: int | None, server_pattern: str | None):
    """Print servers that support the given layers / CRS to stdout."""
    matches = find_servers(layers=layers, epsg=epsg, server_pattern=server_pattern)

    parts = []
    if layers:
        parts.append(f"layers={layers}")
    if epsg is not None:
        parts.append(f"EPSG:{epsg}")
    print(f"Servers supporting {', '.join(parts) or '(any)'}:")

    if not matches:
        print("  (none found)")
        return

    for name, conf in matches:
        full_layers    = conf.get('_full_layers', conf['layers'])
        matched_layers = conf['layers']
        supported_epsg = conf.get('epsg', [])
        is_full = not layers or set(layers).issubset(set(full_layers))
        tag      = '[full]' if is_full else '[partial]'
        epsg_str = ', '.join(f'EPSG:{e}' for e in supported_epsg) if supported_epsg else '(any EPSG)'
        print(f"\n  {tag} {name}")
        print(f"    endpoint : {conf.get('endpoint', '?')}")
        print(f"    layers   : {full_layers}")
        if not is_full:
            print(f"    matched  : {matched_layers}")
        print(f"    CRS      : {epsg_str}")


def get_wms_capabilities(endpoint):
    params = {
        "SERVICE": "WMS",
        "VERSION": "1.3.0",
        "REQUEST": "GetCapabilities",
    }

    url = endpoint + "?" + urlencode(params)

    with urllib.request.urlopen(url, timeout=10) as response:
        xml_data = response.read()

    return ET.fromstring(xml_data)

def get_endpoint(server:str) -> str:
    """Return the endpoint URL for a given server name, if known."""
    conf = get_server_conf(server)
    return conf.get("endpoint", None)
    #root = rack.maps.get_wms_capabilities("https://ows.mundialis.de/osm/service")

    # rack.maps.show_wms_layers(root)



def _collect_wms_layers(node, ns, inherited_crs=None):
    """Recursively yield (layer_element, effective_crs_set) for named layers.

    WMS 1.3.0 §7.2.4.8: a child layer inherits all CRS codes from its
    ancestors and may add its own.  Walking the tree here (rather than a flat
    findall) preserves that parent→child relationship.
    """
    if inherited_crs is None:
        inherited_crs = set()

    own_crs = {elem.text for elem in node.findall("wms:CRS", ns) if elem.text}
    effective_crs = inherited_crs | own_crs

    name = node.findtext("wms:Name", namespaces=ns)
    if name:
        yield node, effective_crs

    for child in node.findall("wms:Layer", ns):
        yield from _collect_wms_layers(child, ns, effective_crs)


def show_wms_layers(root):
    """Show all named layers from the WMS GetCapabilities response.

    CRS codes shown per layer are the *effective* set: the layer's own codes
    plus any inherited from ancestor (container) layers, as required by the
    WMS 1.3.0 spec.
    """

    ns = {"wms": "http://www.opengis.net/wms"}

    service_layer = root.find(".//wms:Layer", ns)
    if service_layer is None:
        print("(no Layer element found in capabilities)")
        return

    for layer, effective_crs in _collect_wms_layers(service_layer, ns):
        name = layer.findtext("wms:Name", namespaces=ns)
        title = layer.findtext("wms:Title", default="", namespaces=ns)

        styles = []
        for style in layer.findall("wms:Style", ns):
            style_name = style.findtext("wms:Name", default="", namespaces=ns)
            style_title = style.findtext("wms:Title", default="", namespaces=ns)
            styles.append((style_name, style_title))

        print()
        print(f'  "Layer": "{name}",')
        print(f'  "Title": "{title}",')
        crs_str = ", ".join(sorted(effective_crs)) if effective_crs else "(no CRS advertised)"
        print(f'  "CRS":    [{crs_str}]')

        if styles:
            print('  "Styles": {')
            for style_name, style_title in styles:
                print(f'    "{style_name}": "{style_title}"')
            print('  }')
        else:
            print("  # Styles: (no named styles advertised)")



def show_wms_layer(root, requested_name):
    """ Show details on a specific layer.
        
    """

    ns = {"wms": "http://www.opengis.net/wms"}

    service_layer = root.find(".//wms:Layer", ns)
    if service_layer is None:
        print("(no Layer element found in capabilities)")
        return

    for layer, effective_crs in _collect_wms_layers(service_layer, ns):
        name = layer.findtext("wms:Name", namespaces=ns)

        if name != requested_name:
            continue

        print(f'Layer: "{name}",')
        print("Title:", layer.findtext("wms:Title", default="", namespaces=ns))

        print("CRS (effective, including inherited):")
        for code in sorted(effective_crs):
            print(" ", code)

        print("Styles:")
        styles = layer.findall("wms:Style", ns)

        if not styles:
            print("  (default style only / no named styles advertised)")
        else:
            for style in styles:
                print(
                    " ",
                    style.findtext("wms:Name", default="", namespaces=ns),
                    "-",
                    style.findtext("wms:Title", default="", namespaces=ns),
                )

        return

    print(f"Layer {requested_name!r} not found")

def link_map(cache_path: pathlib.Path, mapLink: str = None):
    """Link `mapLink` to the retrieved/cached file at `cache_path`.

    If `mapLink` does not exist, it is created as a symlink to `cache_path`.
    If it already exists, it is considered correct only if it is a symlink
    pointing at this exact `cache_path` - i.e. the current mapCache syntax
    (which identifies the file's contents) would produce the same file.
    Otherwise, raise rather than silently overwrite or ignore the mismatch.
    """

    if not mapLink:
        return

    link_path = pathlib.Path(mapLink)
    target = cache_path.resolve()

    if link_path.is_symlink() or link_path.exists(): 
        # symlink may point to a non-existing file, but we want to check if it points to the correct target.
        #    if link_path.is_symlink() and link_path.resolve() == target:
        #if link_path.exists():
        if link_path.resolve() == target:
            logger.info(f"Link already exists and is correct: {link_path} -> {cache_path}")
            return
        else:
            logger.warning(f"Dst :{target}")
            logger.warning(f"New :{link_path.resolve()}")
        raise FileExistsError(
            f"'{link_path}' already exists but is not a link to the expected cache file "
            f"'{cache_path}' (as produced by the current mapCache syntax). Refusing to overwrite."
        )

    logger.info(f"Linking {link_path} -> {cache_path}")
    if link_path.parent != pathlib.Path('.'):
        logger.info(f"Creating parent directory for link: {link_path.parent}")
        os.makedirs(link_path.parent, exist_ok=True)
        #os.makedirs(link_path.parent, exist_ok=True)
    link_path.symlink_to(relative_link_target(cache_path, link_path))


def relative_link_target(cache_path: pathlib.Path, link_path: pathlib.Path) -> str:
    """Target for a symlink `link_path` pointing to `cache_path`, always relative.

    Absolute paths would reveal local directory structures, and would break if the
    directory tree were moved or cloned. Directory links, like "mapcache", are kept
    in the target when possible.
    """
    target = os.path.relpath(cache_path, start=link_path.parent)
    # relpath() compares the names only, so ".." may go astray if there are linked directories
    if (link_path.parent / target).resolve() != cache_path.resolve():
        target = os.path.relpath(cache_path.resolve(), start=link_path.parent.resolve())
    return target


def get(serverConf, EPSG:int, mapCache:str = MAP_CACHE_PATH_SYNTAX, mapLayers=None, mapForce=False, mapLink:str=None, **kw_args) -> pathlib.Path:
    """ Retrieve map, if not already in cache.

    Parameters:
    - servertConf 
    - EPSG
    - mapCache: cache path syntax, e.g. "./mapcache/{layers}/BBOX={BBOX}_CRS={CRS}_SIZE={WIDTH},{HEIGHT}_STYLES={styles}.png"
    - mapServer: server name, e.g. "mundialis", "terrestris", "fmi", "nasa-neo"
    - mapLayers: list of layers to request, e.g. ["OSM-WMS", "TOPO-WMS"]
    - mapLink: if given, link this path to the retrieved/cached file
    - kw_args: additional parameters, e.g. BBOX, PROJ, SIZE,
        which will be used to construct the HTTP GET request and the cache path.
    Returns:
    - pathlib.Path to the cached map file, if successful.
    - None, if retrieval failed.
    """




    # Currently, built-in defaults...
    # terrestris
    # https://ows.terrestris.de/osm/service?
    # https://ows.terrestris.de/osm/service?SERVICE=WMS&VERSION=1.3.0&REQUEST=GetMap&LAYERS=OSM-WMS&STYLES=&CRS=EPSG:3035&BBOX=2500000,1500000,6500000,5500000&WIDTH=800&HEIGHT=600&FORMAT=image/png
    server_params = {
        "endpoint": "https://ows.terrestris.de/osm/service",
        "SERVICE": "WMS",
        "VERSION": "1.3.0",
        "REQUEST": "GetMap",
        #"layers": ["OSM-WMS"],
    }

    get_params = {
        "layers": "", # should not stay empty
        "styles": "",
        #"CRS": "EPSG:3067",
        "BBOX": "-80000,6390000,944000,7926000",
        #"CRS": "EPSG:3857",
        #"BBOX": "2610000,7500000,2620000,7510000",
        "WIDTH": "800",
        "HEIGHT": "600",
        "FORMAT": "image/png"
    }

    # Ensure: set of integers.
    EPSG:list = rack.typical(EPSG, [int])
    
    if not serverConf:
        logger.warning("No server conf, using defaults")
    else:
        # Upper/Lowercase?
        for i in ["endpoint", "VERSION"]: # "REQUEST", "SERVICE",  
            if i in serverConf:
                server_params[i] = serverConf[i]
        # Default get params (1st value)
        for i in ["layers", "styles"]:
            if i in serverConf:
                v = rack.typical(serverConf[i], [str])
                logger.warning(f"serverConf:'{i}' = {v}")
                if len(v) > 0:
                    get_params[i] = v[0]
        if ('epsg' in serverConf):
            supported_epsgs = rack.typical(serverConf['epsg'], [int])
            for i in EPSG:
                epsg = None
                if i in supported_epsgs:
                    epsg = i
                    break
                if epsg:
                    logger.note("EPSG:{epsg} supported")
                    EPSG = [epsg]
                else:
                    logger.warning(f"Consider using: {supported_epsgs}")
                    logger.error(f"None of requested EPSG:{EPSG} supported")
                    exit(11)

            #shared_epsgs = set(EPSG).intersection(rack.typical(serverConf['epsg'], [int]))
            #if shared_epsgs:
            #    logger.warning(f"shared {shared_epsgs}")
            #EPSG = rack.typical(serverConf['epsg'], [str])[0]
            #

    #EPSG = EPSG[0]
    get_params["CRS"] = f"EPSG:{EPSG[0]}"
    logger.info(f"EPSG(s): {EPSG}")

    logger.debug(f"default server_params: {server_params}")
    #logger.info(f"get_params: {get_params}")

    get_params.update(kw_args)
    if mapLayers:
        get_params["layers"] = mapLayers
    logger.debug(f"get_params: {get_params}")

    # Preserve the canonical (unswapped) BBOX before construct_http_get may
    # swap it for WMS 1.3.0+. Cache paths must be WMS-version-independent.
    canonical_bbox = get_params.get("BBOX", "")

    get_params = construct_http_get(defaults=server_params, **get_params)
    logger.debug(f"get_param_str: {get_params}")

    cache_path = pathlib.Path(get_cache_path(cache_syntax=MAP_CACHE_PATH_SYNTAX,
                                              mapServer="any",
                                              **{**get_params, "BBOX": canonical_bbox}))
    logger.info(f"Cache path: {cache_path}")
    
    if not cache_path.exists() or mapForce:
        logger.debug(f"ensuring dir: {cache_path.parent}")
        os.makedirs(cache_path.parent ,exist_ok=True) 
        # TODO: lock and/or tmpfile
        endpoint = server_params["endpoint"] #url = "https://ows.terrestris.de/osm/service

        get_param_str = "&".join([f"{k}={v}" for k,v in get_params.items()])
        url = f'{endpoint}?{get_param_str}'
        logger.info(f'retrieving: {url}')

        get_param_str = urllib.parse.urlencode(get_params)
        url = f'{endpoint}?{get_param_str}'
        logger.info(f'retrieving: {url}')

        # Assume myURL is already defined and valid
        #output_file = "wms_image.png"

        try:
            with urllib.request.urlopen(url) as response:
                content_type = response.headers.get("Content-Type", "")
                data = response.read()

                if "image/png" not in content_type.lower():
                    text = data.decode("utf-8", errors="replace")
                    msg = extract_wms_error(text)
                    raise RuntimeError(
                        f"WMS error: server did not return PNG.\n"
                        f"Content-Type: {content_type}\n"
                        f"Message: {msg}"
                    )

            with open(cache_path, "wb") as f:
                f.write(data)

            logger.info(f"Saved WMS image to {cache_path}")
            # link_map(cache_path, mapLink)
            # return cache_path
        
        except urllib.error.HTTPError as e:
            logger.error(f"HTTP error: {e.code} {e.reason}")

            try:
                text = e.read().decode("utf-8", errors="replace")
                msg = extract_wms_error(text)
                logger.error(f"WMS/server message: {msg}")
                raise e
            except Exception:
                #pass
                return None
            #return None

        except urllib.error.URLError as e:
            logger.error(f"Connection error: {e.reason}")
            raise e
        except Exception as e:
            logger.error(e)
            raise e

    logger.info(f"EXIST: {cache_path}")
    if mapLink:
        logger.info(f"Linking: {cache_path} to {mapLink}")
        link_map(cache_path, mapLink)

    return cache_path
   


"""
    urllib.request.urlopen("mika")
    with urllib.request.urlopen(myURL) as response:
        image_data = response.read()  # bytes

        with open(output_file, "wb") as f:
            f.write(image_data)

    print(f"Saved WMS image to {output_file}")
"""



def main():

    parser = build_parser()

    argv = sys.argv[1:]
    if not argv:
        parser.print_help()
        sys.exit(0)
    if len(argv) >= 2 and argv[0] in ('-h', '--help'):
        if print_argument_help(parser, argv[1]):
            return
        print(f"Unknown argument: {argv[1]}\n")
        parser.print_help()
        sys.exit(2)

    # Apply --GEOCONF as new parser defaults *before* the real parse, so that
    # CLI-given values (which always beat argparse defaults) still win over
    # the geoconf file, and the geoconf file still wins over the built-in
    # defaults. Same pattern as --config in rack.composite / rack.vertical / rack.args.
    known_args, _ = parser.parse_known_args(argv)
    geoconf_key = None
    if known_args.GEOCONF:
        geoconf_key, geoconf_path = rack.config.resolve_path(known_args.GEOCONF, "geoconf/geo-{key}")
        conf = rack.config.read(geoconf_path)
        logger.debug(f"Setting parser defaults: {conf}")
        parser.set_defaults(**conf)

    args = parser.parse_args(argv)
    if geoconf_key:
        args.GEOCONF = geoconf_key
    #print(args)

    if args.get_layers:
        logger.info(f"Requested layers: {args.get_layers}")
        endpoint = get_endpoint(args.mapServer)
        if endpoint:
            root = get_wms_capabilities(endpoint)
            show_wms_layers(root)
        else:
            logger.error(f"No endpoint found for server '{args.mapServer}'")
        return
    elif args.show_layer:
        logger.info(f"Requested layer: {args.show_layer}")
        endpoint = get_endpoint(args.mapServer)
        if endpoint:
            root = get_wms_capabilities(endpoint)
            show_wms_layer(root, args.show_layer)
        else:
            logger.error(f"No endpoint found for server '{args.mapServer}'")
        return

    # Implicit query mode: PROJ or mapLayers given but no map output requested
    # (no OUTFILE, no BBOX, no SIZE).  List matching servers and exit.
    if not args.OUTFILE and not args.BBOX and not args.SIZE:
        layers_q = [l.strip() for l in args.mapLayers.split(',') if l.strip()] if args.mapLayers else []
        epsg_q   = int(args.PROJ) if args.PROJ is not None else None
        if layers_q or epsg_q is not None:
            _query_servers(layers_q, epsg_q, args.mapServer)
            return

    if args.OUTFILE:
        if len(args.OUTFILE) > 1 and args.mapLink:
            logger.warning(
                "--mapLink is ignored when multiple OUTFILEs are given "
                "(cannot link multiple files to one path)."
            )

        cache_syntax = args.mapCache  # honour any user-supplied --mapCache syntax

        for outfile in args.OUTFILE:
            # Reverse-derive internal variables from the literal path, then fetch if missing.
            path_vars = rack.variables.match_syntax(cache_syntax, outfile)
            if path_vars is None:
                logger.error(
                    f"OUTFILE '{outfile}' does not match the cache syntax "
                    f"'{cache_syntax}'. Cannot derive WMS parameters."
                )
                sys.exit(1)
            logger.info(f"Variables derived from '{outfile}': {path_vars}")

            cache_path = pathlib.Path(outfile)
            if cache_path.exists() and not args.mapForce:
                logger.info(f"Map already exists at: {cache_path}")
                if args.mapLink and len(args.OUTFILE) == 1:
                    link_map(cache_path, args.mapLink)
                continue

            # Reconstruct the WMS parameters needed to fetch the map.
            CRS = path_vars.get('CRS', '')
            epsg_str = CRS.rsplit(':', 1)[-1] if ':' in CRS else CRS
            try:
                EPSG = int(epsg_str)
            except ValueError:
                logger.error(f"Cannot parse EPSG code from CRS='{CRS}' (in '{outfile}').")
                sys.exit(1)

            layers_str = path_vars.get('layers', '')
            layers_list = [l.strip() for l in layers_str.split(',') if l.strip()]
            server_matches = find_servers(layers=layers_list, epsg=EPSG, server_pattern=args.mapServer)
            if not server_matches:
                logger.error(
                    f"No server found supporting layers={layers_list}, EPSG:{EPSG}. "
                    "Use --mapServer to specify a server, or run without OUTFILE/BBOX/SIZE to query."
                )
                sys.exit(1)
            server_name, server_conf_data = server_matches[0]
            logger.info(f"Using server '{server_name}' for '{outfile}'.")
            if len(server_matches) > 1:
                logger.info(f"  Other supporting servers: {[n for n, _ in server_matches[1:]]}")

            # SIZE is stored as separate WIDTH / HEIGHT fields in the path syntax.
            SIZE = f"{path_vars.get('WIDTH', '800')},{path_vars.get('HEIGHT', '600')}"

            mapLink = args.mapLink if len(args.OUTFILE) == 1 else None
            get(
                serverConf=server_conf_data,
                EPSG=EPSG,
                mapLayers=layers_str,
                mapForce=args.mapForce,
                mapLink=mapLink,
                BBOX=path_vars.get('BBOX', ''),
                SIZE=SIZE,
                styles=path_vars.get('styles', ''),
            )
        return

    layers_list = [l.strip() for l in args.mapLayers.split(',') if l.strip()] if args.mapLayers else []
    epsg_val    = int(args.PROJ) if args.PROJ is not None else None
    server_matches = find_servers(layers=layers_list, epsg=epsg_val, server_pattern=args.mapServer)
    if not server_matches:
        logger.error(f"No server found for layers={layers_list}, EPSG:{epsg_val}.")
        sys.exit(1)
    server_name, server_conf_result = server_matches[0]
    logger.info(f"Using server '{server_name}'.")
    if len(server_matches) > 1:
        logger.info(f"Other supporting servers: {[n for n, _ in server_matches[1:]]}")
    args_dict = vars(args)
    if 'PROJ' in args_dict:
        args_dict['EPSG'] = args_dict['PROJ']
    get(serverConf=server_conf_result, **vars(args))


    #
    #if isinstance(args, dict):
    #    args = argparse.Namespace(**args)


if __name__ == "__main__":
    main()
