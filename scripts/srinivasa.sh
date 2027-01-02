#!/usr/bin/env bash
set -e

build="$HOME/Srinivasa/scripts/build.sh"
include="$HOME/Srinivasa/library/include"
lib="$HOME/Srinivasa/.obj/libsrinivasa.a"

if [[ "$1" == "update" ]]; then
	bash "$build"
	exit
fi

if [[ ("$1" == "build" || "$1" == "run") && ! -f "$2" ]]; then
	echo "file not found : $2"
	exit 1
fi

dir=$(realpath "$(dirname "$2")")
bin="$dir/bin"

build_program() {

	mkdir -p "$bin"
	g++ -std=c++20 -I"$include" "$1" "$lib" $(pkg-config --cflags --libs sdl3 cairo) -o "$bin/$(basename "$1" .cpp)"
}

if [[ $1 == "build" ]]; then
	build_program "$2"
fi

if [[ $1 == "run" ]]; then
	build_program "$2"
	media="$dir/media"
	mkdir -p "$media"
	cd "$media"
	"$bin/$(basename "$2" .cpp)"
fi

if [[ "$1" != "update" && "$1" != "build" && "$1" != "run" ]]; then
	echo "usage : srinivasa update | build | run"
fi