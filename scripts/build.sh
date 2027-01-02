#!/usr/bin/env bash
set -e
shopt -s nullglob
    
root="$HOME/Srinivasa"
library="$root/library"
src="$library/src"
include="$library/include"
internal="$src/internal"

obj_dir="$root/.obj"
lib="$obj_dir/libsrinivasa.a"

mkdir -p "$obj_dir"

rm -f "$obj_dir"/*

for file in "$src"/*.cpp; do
    name=$(basename "$file" .cpp)
    g++ -std=c++20 -I"$include" $(pkg-config --cflags sdl3 cairo) -c "$file" -o "$obj_dir/$name.o"
    echo "compiled $name.cpp"
done

for file in "$internal"/*.cpp; do
    name=$(basename "$file" .cpp)
    g++ -std=c++20 -I"$include" $(pkg-config --cflags sdl3 cairo) -c "$file" -o "$obj_dir/$name.o"
    echo "compiled $name.cpp"
done

ar rcs "$lib" "$obj_dir"/*.o
echo "library is ready"