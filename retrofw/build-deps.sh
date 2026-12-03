#!/bin/sh
# Builds the static libraries uae4all2 links against for RetroFW, using zig as
# a mipsel cross compiler (pip install ziglang). The result is a fully static
# binary (musl), so it does not depend on the libraries of the firmware.
# SDL 1.2.15 gets the same patches as the RetroFW buildroot (fbcon, vsync...).
#
#   sh retrofw/build-deps.sh /path/to/workdir /path/to/retrofw-buildroot
set -e
W=${1:-$PWD/retrofw-deps}; BR=${2:?path to a clone of github.com/retrofw/buildroot}
TC=$W/tc/bin; P=$W/prefix; mkdir -p $TC $P $W/src
T="-target mipsel-linux-musleabihf -mcpu=mips32"
printf '#!/bin/sh\nexec python3 -m ziglang cc %s "$@"\n' "$T"  > $TC/mipsel-cc
printf '#!/bin/sh\nexec python3 -m ziglang c++ %s "$@"\n' "$T" > $TC/mipsel-c++
printf '#!/bin/sh\nexec python3 -m ziglang ar "$@"\n'          > $TC/mipsel-ar
printf '#!/bin/sh\nexec python3 -m ziglang ranlib "$@"\n'      > $TC/mipsel-ranlib
chmod +x $TC/*
cd $W/src
[ -d sdl ]  || git clone -q --depth 1 -b release-1.2.15 https://github.com/libsdl-org/SDL-1.2 sdl
[ -d zlib ] || git clone -q --depth 1 -b v1.3.1  https://github.com/madler/zlib zlib
[ -d png ]  || git clone -q --depth 1 -b v1.6.43 https://github.com/pnggroup/libpng png
[ -d ft ]   || git clone -q --depth 1 -b VER-2-13-2 https://github.com/freetype/freetype ft
[ -d img ]  || git clone -q --depth 1 -b SDL-1.2 https://github.com/libsdl-org/SDL_image img
[ -d ttf ]  || git clone -q --depth 1 -b SDL-1.2 https://github.com/libsdl-org/SDL_ttf ttf
export CC=$TC/mipsel-cc AR=$TC/mipsel-ar RANLIB=$TC/mipsel-ranlib CFLAGS=-O2 \
  CPPFLAGS=-I$P/include LDFLAGS=-L$P/lib PKG_CONFIG_PATH=$P/lib/pkgconfig \
  PKG_CONFIG_LIBDIR=$P/lib/pkgconfig SDL_CONFIG=$P/bin/sdl-config FREETYPE_CONFIG=$P/bin/freetype-config
H=--host=mipsel-linux
(cd sdl && for p in $(ls $BR/package/sdl/*.patch | sort); do patch -p1 -N -s < $p || true; done
 ./autogen.sh && ./configure $H --prefix=$P --enable-static --disable-shared --enable-video-fbcon \
  --disable-video-x11 --disable-video-directfb --disable-video-qtopia --disable-pulseaudio --disable-arts \
  --disable-esd --disable-nasm --disable-video-ps3 --disable-alsa --enable-oss --disable-input-tslib \
  --disable-video-opengl --disable-video-dga --disable-video-svga --disable-video-vgl --disable-video-wscons \
  --disable-video-ggi --disable-video-aalib --disable-video-caca --disable-cdrom --disable-loadso \
  && make -j8 && make install)
(cd zlib && ./configure --static --prefix=$P && make -j8 libz.a && make install)
(cd png && ./configure $H --prefix=$P --disable-shared --disable-tests --disable-tools && make -j8 && make install)
(cd ft && ./autogen.sh && ./configure $H --prefix=$P --disable-shared --without-harfbuzz --without-brotli \
  --without-bzip2 --without-png --with-zlib=no && make -j8 && make install)
(cd img && ./autogen.sh; ./configure $H --prefix=$P --disable-shared --with-sdl-prefix=$P --disable-sdltest \
  --enable-png --disable-png-shared --disable-jpg --disable-tif --disable-webp && make -j8 && make install)
(cd ttf && ./autogen.sh; ./configure $H --prefix=$P --disable-shared --with-sdl-prefix=$P --disable-sdltest \
  --with-freetype-prefix=$P --without-x && make -j8 libSDL_ttf.la \
  && make install-libLTLIBRARIES install-libSDL_ttfincludeHEADERS)
echo "Done. Build with: make -f Makefile.retrofw TC=$TC DEPS=$P && make -f Makefile.retrofw TC=$TC DEPS=$P ipk"
