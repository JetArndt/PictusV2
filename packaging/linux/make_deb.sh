#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
BUILD_DIR="${1:-$ROOT/build}"
VERSION="${VERSION:-1.7.0}"
ARCH="${ARCH:-$(dpkg --print-architecture 2>/dev/null || echo amd64)}"

BINARY="$BUILD_DIR/bin/pictus-v2"
if [[ ! -x "$BINARY" ]]; then
	echo "Linux binary not found at $BINARY" >&2
	echo "Build it first with: cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release && cmake --build build --target Pictus" >&2
	exit 1
fi

STAGE="$(mktemp -d)"
trap 'rm -rf "$STAGE"' EXIT

install -d "$STAGE/DEBIAN" \
	"$STAGE/usr/bin" \
	"$STAGE/usr/share/applications" \
	"$STAGE/usr/share/pixmaps" \
	"$STAGE/usr/share/doc/pictus-v2"

install -m 755 "$BINARY" "$STAGE/usr/bin/pictus-v2"
strip "$STAGE/usr/bin/pictus-v2" 2>/dev/null || true
install -m 644 "$ROOT/packaging/linux/pictus-v2.desktop" "$STAGE/usr/share/applications/pictus-v2.desktop"
install -m 644 "$ROOT/assets/logo.png" "$STAGE/usr/share/pixmaps/pictus-v2.png"

cat > "$STAGE/usr/share/doc/pictus-v2/copyright" <<'EOF'
Format: https://www.debian.org/doc/packaging-manuals/copyright-format/1.0/
Upstream-Name: Pictus V2
Source: https://github.com/JetArndt/PictusV2
Comment: Continued fork of Pictus by Pontus Mårdnäs.
EOF

if [[ -z "${DEPENDS:-}" ]] && command -v dpkg-shlibdeps >/dev/null 2>&1; then
	TMPDEB="$(mktemp -d)"
	mkdir -p "$TMPDEB/debian"
	printf 'Source: pictus-v2\n\nPackage: pictus-v2\nArchitecture: any\n' > "$TMPDEB/debian/control"
	DEPENDS="$(cd "$TMPDEB" && dpkg-shlibdeps -O "$STAGE/usr/bin/pictus-v2" 2>/dev/null | sed -n 's/^shlibs:Depends=//p')"
	rm -rf "$TMPDEB"
fi

if [[ -z "${DEPENDS:-}" ]]; then
	DEPENDS="libc6, libstdc++6, libgcc-s1, libwxgtk3.2-1t64 | libwxgtk3.2-1, libglew2.2, libgl1, libjpeg62-turbo, libpng16-16t64 | libpng16-16, libtiff6, libwebp7, libwebpdemux2, libglib2.0-0t64 | libglib2.0-0"
fi

INSTALLED_SIZE="$(du -sk "$STAGE/usr" | cut -f1)"

cat > "$STAGE/DEBIAN/control" <<EOF
Package: pictus-v2
Version: $VERSION
Section: graphics
Priority: optional
Architecture: $ARCH
Installed-Size: $INSTALLED_SIZE
Depends: $DEPENDS
Maintainer: JetArndt <JetArndt@users.noreply.github.com>
Homepage: https://github.com/JetArndt/PictusV2
Description: Fast, simple image viewer
 Pictus V2 is a continued fork of Pictus, a fast image viewer with a minimal
 interface, realtime color adjustments, rotation, and support for common image
 formats.
EOF

mkdir -p "$ROOT/releases"
OUT="$ROOT/releases/pictus-v2_${VERSION}_${ARCH}.deb"
dpkg-deb --build --root-owner-group "$STAGE" "$OUT"
echo "$OUT"
