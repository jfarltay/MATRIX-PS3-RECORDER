# Build dependencies and validation

The CI runner uses Ubuntu 24.04 because the current PS3DEV toolchain requires a newer host glibc than Ubuntu 22.04 provides.

## Host packages

The workflow installs the Linux dependencies listed by the official [ps3dev/ps3dev](https://github.com/ps3dev/ps3dev) setup, plus ImageMagick for XMB artwork conversion:

- autoconf, automake, bash, bison, flex
- gcc, g++, clang, make, patch, texinfo
- git, subversion, curl, wget, ca-certificates, tar, xz-utils, bzip2
- libelf-dev, libgmp3-dev, libncurses-dev, libssl-dev, zlib1g-dev
- libtool, libtool-bin, pkg-config
- python-is-python3, python3, python3-dev
- imagemagick

## PS3 toolchain

The workflow builds PS3DEV and PSL1GHT from the official upstream repository. It validates the PPU/SPU compilers, SELF/NPDRM tools, SFO/PKG utilities, and PSL1GHT make rules before compiling the project.

Run the same validation locally with:

```bash
export PS3DEV=/usr/local/ps3dev
export PSL1GHT="$PS3DEV"
bash tools/check_ps3_toolchain.sh
```

## CI output

A PKG artifact is uploaded only if:
1. all required toolchain components are present;
2. XMB assets and the signature WAV are generated;
3. `make pkg` succeeds;
4. the resulting `matrix-recorder.pkg` exists and is non-empty.

The current executable is still a diagnostic bootstrap. Successful packaging does not mean gameplay recording is implemented or tested on a physical PS3.
