#!/usr/bin/env bash
set -e

root="$HOME/Srinivasa"
workspace="$HOME/srinivasa_workspace"

if [[ "$1" == "update" ]]; then
    exec "$root/build.sh"
	exit
fi

if [[ ( "$1" != "build" && "$1" != "run" ) || ! -f "$2" ]]; then
	echo "usage: srinivasa update | build file.cpp | run file.cpp"
	exit 1
fi

simdir=$(realpath "$(dirname "$2")")
name=$(basename "$2" .cpp)
mkdir -p "$simdir/bin"
out="$simdir/bin/$name"

g++ -std=c++20 "$2" -I"$root/include" "$workspace/.obj/libsrinivasa.a" $(pkg-config --cflags --libs sdl3 cairo) -o "$out"

if [[ "$1" == "run" ]]; then
	mkdir -p "$simdir/media"
	cd "$simdir/media"
	"$out"
fi