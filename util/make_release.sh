#!/usr/bin/env bash
# Packages one archive per platform from the build-*/ directories (run
# util/build_all.sh first), plus a source archive.  A platform whose build
# directory is missing is skipped.  Usage: util/make_release.sh [version]
set -euo pipefail
cd "$(dirname "$0")/.."
VER="${1:-2.4.3}"
NAME="anetrace_v$VER"
REL="releases/$NAME"
if [ -e "$REL" ]; then echo "Refusing to overwrite existing release directory: $REL" >&2; exit 1; fi
mkdir -p "$REL"

package() {
    local platform="$1" dir="$2" bin="$3" strip="$4" ext="$5"
    if [ ! -f "$dir/$bin" ]; then echo "skip $platform (no $dir/$bin)"; return; fi
    local pkg="${NAME}_$platform" out="$REL/${NAME}_$platform"
    mkdir -p "$out/docs"
    cp "$dir/$bin" "$out/"
    if command -v "$strip" >/dev/null 2>&1; then "$strip" "$out/$bin"; fi
    cp docs/*.md "$out/docs/"
    cp README.md install-xtrn.ini FILE_ID.DIZ LICENSE THIRD-PARTY.txt "$out/"
    cp third_party/OpenDoors/LICENSE "$out/docs/OPENDOORS-LICENSE.txt"
    ( cd "$REL" && case "$ext" in
        tar.gz) tar -czf "$pkg.tar.gz" "$pkg" ;;
        zip)    zip -qr "$pkg.zip" "$pkg" ;;
      esac && rm -rf "$pkg" )
    echo "packaged $REL/$pkg.$ext"
}

package linux-x64-static build-static anetrace     strip                       tar.gz
package linux-arm64-pi   build-pi     anetrace     aarch64-linux-gnu-strip     tar.gz
package win64            build-win    anetrace.exe x86_64-w64-mingw32-strip    zip
package win32            build-win32  anetrace.exe i686-w64-mingw32-strip      zip

# These two are built and tested by GitHub (.github/workflows/build.yml), and
# arrive stripped (the macOS one signed): no strip here.  See docs/BUILDING.md.
package freebsd-x64      build-freebsd anetrace    -                           tar.gz
package macos            build-macos  anetrace     -                           tar.gz

# source: everything needed to build, nothing generated
BASE="$(basename "$PWD")"
( cd .. && zip -qr "$OLDPWD/$REL/${NAME}_source.zip" "$BASE" \
    -x "$BASE/build*" "$BASE/releases/*" "$BASE/data/*" "*/.git/*" "$BASE/third_party/OpenDoors/build/*" "*/__pycache__/*" )
echo "packaged $REL/${NAME}_source.zip"
