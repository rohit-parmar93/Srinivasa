#!/usr/bin/env bash
set -e
shopt -s nullglob

src="$HOME/Srinivasa/src"
include="$HOME/Srinivasa/include"
internal="$src/internal"
workspace="$HOME/srinivasa_workspace"
obj_dir="$workspace/.obj"
lib="$obj_dir/libsrinivasa.a"

mkdir -p "$obj_dir"

cmd="$workspace/.bin/srinivasa"

if [[ "$HOME/Srinivasa/srinivasa.sh" -nt "$cmd" ]]; then
	mkdir -p "$workspace/.bin"
	cp "$HOME/Srinivasa/srinivasa.sh" "$cmd"
	chmod +x "$cmd"
	echo "Command updated"
fi

if [[ ! -f "$workspace/.vscode/c_cpp_properties.json" ]]; then
	mkdir -p "$workspace/.vscode"
	cat > "$workspace/.vscode/c_cpp_properties.json" <<'EOF'
{
  "version": 4,
  "configurations": [
    {
      "name": "Linux",
      "includePath": ["${workspaceFolder}/**", "${env:HOME}/Srinivasa/include"],
      "compilerPath": "/usr/bin/g++",
      "cppStandard": "c++20"
    }
  ]
}
EOF
fi

if [[ ! -f "$lib" || -n $(find "$src" "$include" -newer "$lib") ]]; then
	rm -f "$lib" "$obj_dir"/*.o

	for file in "$src"/*.cpp; do
		name=$(basename "$file" .cpp)
		echo "Compiling $name.cpp"
		g++ -std=c++20 -I"$include" -c "$file" $(pkg-config --cflags sdl3 cairo) -o "$obj_dir/$name.o"
	done

	for file in "$internal"/*.cpp; do
		name=$(basename "$file" .cpp)
		echo "Compiling $name.cpp"
		g++ -std=c++20 -I"$include" -c "$file" $(pkg-config --cflags sdl3 cairo) -o "$obj_dir/$name.o"
	done

	ar rcs "$lib" "$obj_dir"/*.o
	echo "Library ready: $lib"
else
	echo "Library is up to date"
fi