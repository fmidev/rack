


# Server-side build 

This section explains automated build of an image on a server

Required settings:

| Dockerfile Location | Context Location | Branches/Tags                  | Pull Robot |
| ------------------- | ---------------- | ------------------------------  | ---------- |
| /src/Dockerfile     | `/src`           | `tags/v?[0-9]+(\.[0-9]+)*$` | (None)     |

The above Braches/Tags setting supports numerical version labels.
It excludes versions containing `beta` or other alphabetic strings.  
(The former setting was: `heads/main`.)

Tagging options:
- Branch/tag name
- `latest` if default branch
- `${commit_info.short_sha}`

 
# Local build

This section explains how a Docker image is build on command line.
The required commands are defined in [Makefile](Makefile) and invoked with `make` command.

## Basic build commands

An image is constructed by entering `rack/src` directory and issuing:

```
make docker-image
```

Or, specifying Ubuntu version explicitly:
 
```
make docker-image BASE_IMAGE=ubuntu20
```

Essentially, a command like this one will be run:
```
docker --config docker-conf-<hostname>  build . --build-arg CONF_DIR=docker-conf-<hostname> --file Dockerfile.ubuntu20  --tag rack_ubuntu20:7.79
```



## Proxy settings

Proxy settings are often required for a build to run. Therefore, the process creates a
separare configuration dir, `./docker-conf-${HOSTNAME}` by default.
The directory contains the following files:

* `config.json` – settings for `docker` command
```
{
  "proxies": {
    "default": {
      "httpProxy": "http://proxy.domain.org:8080",
      "httpsProxy": "http://proxy.domain.org:8080",
      "noProxy": "localhost,.something.org"
    }
  }
}
```

* `apt-proxy.conf` – settings for `apt-get` command
```
Acquire::http::Proxy  "http://proxy.domain.org:8080";
Acquire::https::Proxy "http://proxy.domain.org:8080";
```

One may create, then edit and use alternative configuration directories, issued in a `make` parameter as follows:

```
make docker-image DOCKER_CONF_DIR=docker-conf-external
```

## Testing 

After building an image, it is good to test that `rack` command is found and works, at least responses to basic commands.
```
make docker-image-test
```

One can also do this directly, issuing commands like:
```
docker run -t "rack_ubuntu20:7.79" rack --version
```

## Uploading to Quay.io 

Currently, this part is FMI specific and used only by the developers.
```
make docker-image-push
```
invoking:
```
docker tag "rack_$(BASE_IMAGE):$(VERSION)" "quay.io/fmi/rack:$(VERSION)"
docker login quay.io
docker push "quay.io/fmi/rack:$(VERSION)"`
```



