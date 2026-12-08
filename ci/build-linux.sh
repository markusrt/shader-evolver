#!/bin/bash
# Builds the unchanged 2004 sources with a toolchain of that era: Debian etch (i386)
# with g++ 3.3, which is ABI compatible with the prebuilt GCC 3.2 library
# lib/linux/libcslxml.a. Run from the repository root:
#   docker run --rm --platform linux/386 --security-opt seccomp=unconfined \
#     -v "$PWD:/src" -w /src debian/eol:etch bash ci/build-linux.sh
set -euo pipefail

# etch's archive keys expired long ago, hence --force-yes. apt-get update exits
# non-zero because of the expired keys, so check for the package lists instead.
apt-get update -qq || true
ls /var/lib/apt/lists/*etch_main_binary-i386_Packages* >/dev/null
apt-get install -y -qq --force-yes g++-3.3 make freeglut3-dev libgl1-mesa-dev \
  libglu1-mesa-dev libxmu-dev libxi-dev file >/dev/null

g++-3.3 --version | head -1

# source/makefile is the original Linux makefile; only the compiler name is overridden.
# make clean also drops the Windows objects in obj/ that the repository carries.
make -C source clean
make -C source CPP=g++-3.3

file bin/evovs
(cd bin && ldd ./evovs)

# Package what the program needs at runtime. It reads ../config, ../gfx, ... and
# ../lib/linux/libCg*.so relative to bin/; libCgGL.so finds libCg.so through
# LD_LIBRARY_PATH, so run it as: cd bin && LD_LIBRARY_PATH=. ./evovs
mkdir -p dist
tar -czf dist/shader-evolver-linux-i386.tar.gz \
  bin/evovs bin/libCg.so bin/libCgGL.so lib/linux/libCg.so lib/linux/libCgGL.so \
  config gfx save generated_shaders README.TXT LICENSE.TXT
ls -l dist
