#!/usr/bin/env bash
set -euo pipefail

SGL_REPO="${SGL_REPO:-C0play/sgl}"
DEFAULT_REF="main"

usage() {
    cat <<EOF
Usage:
  init.sh <dest> [ref]         Create a new project using sgl (default ref: ${DEFAULT_REF})
  init.sh --sync <dest> [ref]  Update only <dest>/libs/sgl without touching src/ or shaders/

Examples:
  curl -fsSL https://raw.githubusercontent.com/${SGL_REPO}/${DEFAULT_REF}/scripts/init.sh | bash -s -- Z1
  curl -fsSL https://raw.githubusercontent.com/${SGL_REPO}/${DEFAULT_REF}/scripts/init.sh | bash -s -- Z2 v0.1.0
  curl -fsSL https://raw.githubusercontent.com/${SGL_REPO}/${DEFAULT_REF}/scripts/init.sh | bash -s -- --sync Z1
EOF
}

sync_only=false
if [[ $# -eq 0 ]]; then
    usage
    exit 1
fi

case "$1" in
    -h|--help)
        usage
        exit 0
        ;;
    --sync)
        sync_only=true
        shift
        ;;
esac

if [[ $# -lt 1 || $# -gt 2 ]]; then
    usage
    exit 1
fi

dest="$1"
ref="${2:-$DEFAULT_REF}"

if [[ "$sync_only" == true ]]; then
    if [[ ! -d "$dest" ]]; then
        echo "Error: destination directory '$dest' does not exist." >&2
        exit 1
    fi
else
    if [[ -e "$dest" ]]; then
        echo "Error: '$dest' already exists." >&2
        exit 1
    fi
fi

tmp_dir=""
cleanup() {
    if [[ -n "$tmp_dir" && -d "$tmp_dir" ]]; then
        rm -rf "$tmp_dir"
    fi
}
trap cleanup EXIT

if [[ -n "${SGL_SOURCE_DIR:-}" ]]; then
    if [[ ! -d "$SGL_SOURCE_DIR" ]]; then
        echo "Error: SGL_SOURCE_DIR '$SGL_SOURCE_DIR' does not exist." >&2
        exit 1
    fi
    sgl_dir="$SGL_SOURCE_DIR"
else
    for cmd in curl tar; do
        if ! command -v "$cmd" >/dev/null 2>&1; then
            echo "Error: '$cmd' is required but not installed." >&2
            exit 1
        fi
    done

    tmp_dir="$(mktemp -d)"
    archive_url="https://github.com/${SGL_REPO}/archive/${ref}.tar.gz"
    echo "Downloading sgl (${ref}) from ${archive_url}..."
    if ! curl -fsSL "$archive_url" | tar -xz -C "$tmp_dir" --strip-components=1; then
        echo "Error: failed to download or extract '${archive_url}'." >&2
        exit 1
    fi
    sgl_dir="$tmp_dir"
fi

sync_sgl() {
    rm -rf "$dest/libs/sgl"
    mkdir -p "$dest/libs/sgl"
    cp -r "$sgl_dir/src" "$sgl_dir/libs" "$dest/libs/sgl/"
    if [[ -f "$sgl_dir/LICENSE" ]]; then
        cp "$sgl_dir/LICENSE" "$dest/libs/sgl/"
    fi
}

if [[ "$sync_only" == true ]]; then
    sync_sgl
    echo "Synced sgl (${ref}) into $dest/libs/sgl"
    exit 0
fi

mkdir -p "$dest/src" "$dest/shaders"
sync_sgl

shopt -s nullglob

example_sources=("$sgl_dir"/example/*.cpp "$sgl_dir"/example/*.hpp)
if [[ ${#example_sources[@]} -gt 0 ]]; then
    cp "${example_sources[@]}" "$dest/src/"
    for file in "$dest"/src/*.cpp "$dest"/src/*.hpp; do
        sed -i 's|"example/shaders/|"shaders/|g; s|"example/|"shaders/|g' "$file"
    done
fi

if [[ -d "$sgl_dir/example/shaders" ]]; then
    cp -r "$sgl_dir/example/shaders/." "$dest/shaders/"
fi

example_shaders=(
    "$sgl_dir"/example/*.vert
    "$sgl_dir"/example/*.frag
    "$sgl_dir"/example/*.geom
    "$sgl_dir"/example/*.comp
    "$sgl_dir"/example/*.tesc
    "$sgl_dir"/example/*.tese
    "$sgl_dir"/example/*.glsl
)
if [[ ${#example_shaders[@]} -gt 0 ]]; then
    cp "${example_shaders[@]}" "$dest/shaders/"
fi

shopt -u nullglob

if [[ -f "$sgl_dir/.gitignore" ]]; then
    cp "$sgl_dir/.gitignore" "$dest/.gitignore"
fi

if [[ -f "$sgl_dir/.clang-format" ]]; then
    cp "$sgl_dir/.clang-format" "$dest/.clang-format"
fi

cat <<'EOF' > "$dest/Makefile"
CC := gcc
CXX := g++
CPPFLAGS := -Isrc -Ilibs/sgl/src -Ilibs/sgl/libs -DGLFW_INCLUDE_NONE -MMD -MP
CFLAGS :=
CXXFLAGS := -std=c++23
LDLIBS := -lGL -lglfw

TARGET := build/app

APP_SRCS_CPP := $(shell find src -type f -name '*.cpp' 2>/dev/null)
LIB_SRCS_CPP := $(shell find libs -type f -name '*.cpp' 2>/dev/null)
LIB_SRCS_C   := $(shell find libs -type f -name '*.c' 2>/dev/null)

OBJS := $(APP_SRCS_CPP:%.cpp=build/%.o) \
        $(LIB_SRCS_CPP:%.cpp=build/%.o) \
        $(LIB_SRCS_C:%.c=build/%.o)
DEPS := $(OBJS:.o=.d)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $^ -o $@ $(LDLIBS)

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) $(ARGS)

clean:
	rm -rf build

-include $(DEPS)

.PHONY: run clean
EOF

abs_dest="$(realpath "$dest")"
cat <<EOF > "$dest/.clangd"
CompileFlags:
  Add:
    - -I${abs_dest}/src
    - -I${abs_dest}/libs/sgl/src
    - -I${abs_dest}/libs/sgl/libs
    - -std=c++23
    - -DGLFW_INCLUDE_NONE
EOF

echo "Created project at $dest"
echo "Run: cd $dest && make run"
