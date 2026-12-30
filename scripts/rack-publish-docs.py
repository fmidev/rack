#!/usr/bin/env python3
"""Synchronize the published documentation (docs/) with a fresh Doxygen build.

Usually run as ``make doc-publish``. Changes are staged in git, not committed.

Copies new and changed files. Removes published files that are neither in the build
nor referenced by the built pages or the *.md files; docs/cover/ is always kept.

Nothing is changed if a picture has shrunk to less than half of its published size
(typically a failed test output; see --keep-shrunk and --accept), or if a built text file contains the home directory.
"""

import argparse
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path
from urllib.parse import unquote

PROTECTED = ('cover/', 'CNAME', '.nojekyll')
PICTURES = {'.png', '.svg', '.jpg', '.jpeg', '.gif'}
TEXT = {'.html', '.css', '.js', '.svg', '.txt', '.json', '.xml'}
# Pictures smaller than this are not checked for shrinking
SHRINK_MIN_BYTES = 5000

LINK = re.compile(r"""(?:\b(?:src|href|data)\s*=\s*|url\()\s*(["']?)([^"'()<>\s]+)\1""")
MD_LINK = re.compile(r"""(?:\bdocs/|fmidev\.github\.io/rack/)([\w.+\-/%]+)""")


def list_files(root):
    return {p.relative_to(root).as_posix() for p in root.rglob('*') if p.is_file()}


def links_in(path, relpath):
    """Local targets referenced by a file, relative to the documentation root."""
    if path.suffix not in ('.html', '.css', '.svg'):
        return set()
    result = set()
    for match in LINK.finditer(path.read_text(errors='replace')):
        target = unquote(match.group(2).split('#')[0].split('?')[0])
        if not target or ':' in target or target.startswith(('/', '$')):
            continue
        target = os.path.normpath(os.path.join(os.path.dirname(relpath), target))
        if target != '.' and not target.startswith('..'):
            result.add(target)
    return result


def markdown_links(repo):
    """Targets in docs/ referenced by the version-controlled *.md files."""
    names = subprocess.run(['git', '-C', str(repo), 'ls-files', '*.md'],
                           check=True, capture_output=True, text=True).stdout.splitlines()
    result = set()
    for name in names:
        path = repo / name
        if path.is_file():
            result.update(unquote(m).rstrip('./') for m in MD_LINK.findall(path.read_text(errors='replace')))
    return result


def report(title, items, limit=20):
    if items:
        print(f'{title}: {len(items)}')
        for item in items[:limit]:
            print(f'  {item}')
        if len(items) > limit:
            print(f'  ... and {len(items) - limit} more (--verbose lists all)')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('build', type=Path, help='Doxygen HTML output, for example doc/rack/html')
    parser.add_argument('docs', type=Path, help='published directory, for example docs')
    parser.add_argument('-n', '--dry-run', action='store_true', help='only report')
    parser.add_argument('--keep-shrunk', action='store_true',
                        help='keep the published version of shrunk pictures, publish the rest')
    parser.add_argument('--accept', action='append', default=[], metavar='NAME',
                        help='publish this shrunk picture (repeatable)')
    parser.add_argument('-v', '--verbose', action='store_true', help='list all files')
    args = parser.parse_args()
    limit = 10**9 if args.verbose else 20

    build, docs = args.build.resolve(), args.docs.resolve()
    if not (build / 'index.html').is_file():
        sys.exit(f'{args.build}: no index.html, not a documentation build')
    if not docs.is_dir():
        sys.exit(f'{args.docs}: no such directory')
    repo = Path(subprocess.run(['git', '-C', str(docs), 'rev-parse', '--show-toplevel'],
                               check=True, capture_output=True, text=True).stdout.strip())
    tracked = set(subprocess.run(['git', '-C', str(docs), 'ls-files', '-z'],
                                 check=True, capture_output=True, text=True).stdout.split('\0')) - {''}

    new_files = list_files(build)
    old_files = list_files(docs)

    # Everything referenced by the build or *.md, following links of files kept from docs/
    queue = [(build / f, f) for f in new_files]
    used = markdown_links(repo)
    for name in used:
        if name in old_files and name not in new_files:
            queue.append((docs / name, name))
    missing = {}
    while queue:
        path, relpath = queue.pop()
        for target in links_in(path, relpath):
            if target in new_files:
                continue
            if target in old_files:
                if target not in used:
                    queue.append((docs / target, target))
            elif Path(target).suffix in PICTURES and path.suffix == '.html':
                missing.setdefault(target, relpath)
            used.add(target)

    shrunk, added, changed = [], [], []
    for name in sorted(new_files):
        if name not in old_files:
            added.append(name)
            continue
        new, old = build / name, docs / name
        if new.read_bytes() == old.read_bytes():
            continue
        if (Path(name).suffix in PICTURES and old.stat().st_size > SHRINK_MIN_BYTES
                and new.stat().st_size < old.stat().st_size / 2):
            shrunk.append(name)
        changed.append(name)

    stale = sorted(f for f in old_files - new_files if not f.startswith(PROTECTED))
    kept = [f for f in stale if f in used]
    removed = [f for f in stale if f not in used and f in tracked]
    untracked = [f for f in stale if f not in used and f not in tracked]

    home = str(Path.home())
    leaks = sorted(f for f in new_files
                   if Path(f).suffix in TEXT and home in (build / f).read_text(errors='replace'))

    report('New files', added, limit)
    report('Changed files', changed, limit)
    report('Removed files', removed, limit)
    report('Kept, not in this build but still referenced', kept, limit)
    report('Untracked files in the published directory, left alone', untracked, limit)
    report('Pictures missing both here and on the site',
           [f'{name}  (in {page})' for name, page in sorted(missing.items())], limit)
    report('Pictures shrunk to less than half',
           [f'{f}  ({(docs / f).stat().st_size} -> {(build / f).stat().st_size} bytes)' for f in shrunk], limit)
    report('Files containing your home directory', leaks, limit)

    if args.dry_run:
        print('Dry run: nothing changed.')
        return 0
    if leaks:
        print('Nothing changed. Remove the home directory paths from the sources and rebuild.')
        return 1
    unknown = sorted(set(args.accept) - set(shrunk))
    if unknown:
        print(f'Nothing changed. --accept names no shrunk picture: {", ".join(unknown)}')
        return 1
    skip = set(shrunk) - set(args.accept)
    if skip and not args.keep_shrunk:
        print('Nothing changed. Check the shrunk pictures, then use --accept NAME for the good ones '
              'and --keep-shrunk to keep the published version of the others.')
        return 1

    copied = [f for f in added + changed if f not in skip]
    for name in copied:
        (docs / name).parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(build / name, docs / name)
    for name in removed:
        (docs / name).unlink()
        parent = (docs / name).parent
        while parent != docs and not any(parent.iterdir()):
            parent.rmdir()
            parent = parent.parent

    paths = copied + removed
    if paths:
        subprocess.run(['git', '-C', str(docs), '--literal-pathspecs', 'add', '-A',
                        '--pathspec-from-file=-', '--pathspec-file-nul'],
                       input='\0'.join(paths), text=True, check=True)
    print(f'Staged {len(copied)} copied and {len(removed)} removed files. Review with "git status", then commit.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
