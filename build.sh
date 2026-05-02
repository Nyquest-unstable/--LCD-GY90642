#!/bin/bash

BUILD_DIR="build"
OUT_DIR="out"
PROJECT_NAME="CoreMP135_App"

show_help() {
    echo "Usage: ./build.sh [option]"
    echo ""
    echo "Options:"
    echo "  help    Show this help message"
    echo "  clean   Clean build and output directories"
    echo "  native  Build natively (for x86/x64)"
    echo "  (none)  Build with cross-compilation toolchain (ARM) [DEFAULT]"
}

clean_build() {
    if [ -d "$BUILD_DIR" ]; then
        echo "Cleaning build directory..."
        rm -rf "$BUILD_DIR"
    fi
    if [ -d "$OUT_DIR" ]; then
        echo "Cleaning output directory..."
        rm -rf "$OUT_DIR"
    fi
    echo "Build and output directories cleaned."
}

build_project_cross() {
    SCRIPT_DIR="$(dirname "$0")"
    cd "$SCRIPT_DIR"

    if [ ! -d "$BUILD_DIR" ]; then
        echo "Creating build directory..."
        mkdir -p "$BUILD_DIR"
    fi

    if [ ! -d "$OUT_DIR" ]; then
        echo "Creating output directory..."
        mkdir -p "$OUT_DIR"
    fi

    echo "Configuring project (cross-compilation for ARM)..."
    cd "$BUILD_DIR"
    cmake -DCMAKE_TOOLCHAIN_FILE="../toolchain.cmake" .. > /dev/null 2>&1

    if [ $? -ne 0 ]; then
        echo "CMake configuration failed!"
        exit 1
    fi

    echo "Building project for ARM..."
    make

    if [ $? -eq 0 ]; then
        cd "$SCRIPT_DIR"
        echo "Build successful (ARM): $OUT_DIR/$PROJECT_NAME"
        file "$OUT_DIR/$PROJECT_NAME"
    else
        echo "Build failed!"
        exit 1
    fi
}

build_project_native() {
    SCRIPT_DIR="$(dirname "$0")"
    cd "$SCRIPT_DIR"

    if [ ! -d "$BUILD_DIR" ]; then
        echo "Creating build directory..."
        mkdir -p "$BUILD_DIR"
    fi

    if [ ! -d "$OUT_DIR" ]; then
        echo "Creating output directory..."
        mkdir -p "$OUT_DIR"
    fi

    echo "Configuring project (native build)..."
    cd "$BUILD_DIR"
    cmake .. > /dev/null 2>&1

    if [ $? -ne 0 ]; then
        echo "CMake configuration failed!"
        exit 1
    fi

    echo "Building project..."
    make

    if [ $? -eq 0 ]; then
        cd "$SCRIPT_DIR"
        echo "Build successful (native): $OUT_DIR/$PROJECT_NAME"
    else
        echo "Build failed!"
        exit 1
    fi
}

case "${1:-}" in
    help)
        show_help
        ;;
    clean)
        clean_build
        ;;
    native)
        build_project_native
        ;;
    "")
        build_project_cross
        ;;
    *)
        echo "Unknown option: $1"
        echo ""
        show_help
        exit 1
        ;;
esac