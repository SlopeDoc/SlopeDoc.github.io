#!/usr/bin/env bash
# Build every demo and record it to docs/static/<name>.mp4 with slope's --record.
#
#   ./render.sh                         # slope from the public repo (needs --record on main)
#   ./render.sh -DSLOPE_SOURCE_DIR=/path/to/slope   # an unreleased local build
#   FORCE=1 ./render.sh                 # re-record every demo, ignoring the cache
#
#   ONLY="shadows viewports" ./render.sh   # these demos only
#   WEB=1 ./render.sh                   # also export the decks to docs/static/web/<name>.html
#
# A demo is re-recorded only when its inputs change: any file under demos/<src>/,
# the built executable (so a slope or CMake change counts), or the record args.
# Extra args are forwarded to cmake configure.
set -euo pipefail
cd "$(dirname "$0")"

DEMOS_DIR="$(pwd)"
BUILD="${BUILD:-build}"
STATIC="$DEMOS_DIR/../docs/static"
RES="${RES:-1920x1080}"
FPS="${FPS:-30}"

cmake -S . -B "$BUILD" "$@"
cmake --build "$BUILD" -j"$(nproc)"
BUILD="$(cd "$BUILD" && pwd)"
CACHE="$BUILD/.render-cache"
mkdir -p "$CACHE"

# a digest of everything a render depends on
fingerprint() {   # <src> <exe> <dwell>
    {
        find "$DEMOS_DIR/$1" -type f ! -name '*.mp4' -exec sha1sum {} + | sort
        sha1sum "$BUILD/$1/$2"
        echo "$RES $FPS $3"
    } | sha1sum | cut -d' ' -f1
}

wanted() { [ -z "${ONLY:-}" ] || [[ " $ONLY " == *" $1 "* ]]; }

# <executable> <source subdir> <output basename> <dwell seconds>
# dwell is per demo: how long each settled slide is held, clocks still running.
render() {
    local exe="$1" src="$2" out="$3" dwell="$4"
    wanted "$out" || return 0
    local fp cf; fp="$(fingerprint "$src" "$exe" "$dwell")"; cf="$CACHE/$out"

    if [ "${FORCE:-}" != 1 ] && [ -f "$STATIC/$out.mp4" ] \
       && [ -f "$cf" ] && [ "$(cat "$cf")" = "$fp" ]; then
        echo ">> $out unchanged, skipping"
        return
    fi

    echo ">> $out"
    "$BUILD/$src/$exe" --project_path "$DEMOS_DIR/$src" \
        --record --resolution "$RES" --fps "$FPS" --record_dwell "$dwell"
    mv "$DEMOS_DIR/$src/$out.mp4" "$STATIC/$out.mp4"
    # recompute: the run may have written default views/*.glsl into the source dir
    fingerprint "$src" "$exe" "$dwell" > "$cf"
    echo ">> wrote docs/static/$out.mp4"
}

# <executable> <source subdir> <output basename>
# the same deck as a web page, which needs Emscripten. PLAYER is an executable
# that only loads deck.yaml, such as the "shadows" example of a slope build
web() {
    [ "${WEB:-}" = 1 ] && wanted "$3" || return 0
    local exe="${PLAYER:-$BUILD/$2/$1}" tmp; tmp="$(mktemp -d)"
    echo ">> $3 (web)"
    (cd "$tmp" && "$exe" --project_path "$DEMOS_DIR/$2" --resolution "$RES" --export_web)
    mkdir -p "$STATIC/web"
    # the title is the name of the program
    sed "0,/<title>.*<\/title>/s//<title>$3<\/title>/" "$tmp/$(basename "$exe").html" > "$STATIC/web/$3.html"
    rm -r "$tmp"
    echo ">> wrote docs/static/web/$3.html"
}

render code_demo  code   code   0.8
render board_demo plots  board  2.0
render shadows_demo   shadows   shadows   12.0
render viewports_demo viewports viewports 2.5
render front_demo     front     front     2.0
render colors_demo          colors          colors          6.28
render mesh_demo            mesh            mesh            4.0
render point_cloud_demo     point_cloud     point_cloud     12.0
render snippet_objects_demo snippet_objects snippet_objects 6.28
render world_planes_demo    world_planes    world_planes    6.28

web viewports_demo viewports viewports
web front_demo front front
