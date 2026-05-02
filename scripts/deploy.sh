#!/bin/bash

OUT_DIR="out"
TARGET_HOST="root@coremp135"
TARGET_DIR="/tmp"
SSH_OPTS="-o StrictHostKeyChecking=no"

show_help() {
    echo "Usage: ./deploy.sh [OPTIONS]"
    echo ""
    echo "Options:"
    echo "  help    Show this help message"
    echo "  all     Deploy all executables in out/ (default)"
    echo ""
    echo "Description:"
    echo "  Automatically detects and deploys all executable files from the out/ directory"
    echo ""
    echo "Examples:"
    echo "  ./deploy.sh          # Deploy all executables found in out/"
    echo "  ./deploy.sh all     # Same as above"
}

deploy_file() {
    local file="$1"
    if [ ! -f "$file" ]; then
        echo "Error: File not found: $file"
        return 1
    fi

    local filename=$(basename "$file")
    echo "Deploying $filename to ${TARGET_HOST}:${TARGET_DIR}/ ..."

    ssh $SSH_OPTS "${TARGET_HOST}" "rm -f ${TARGET_DIR}/${filename}"
    scp $SSH_OPTS "$file" "${TARGET_HOST}:${TARGET_DIR}/${filename}"
    if [ $? -eq 0 ]; then
        echo "  -> Deployed successfully"
        return 0
    else
        echo "  -> Deploy failed"
        return 1
    fi
}

deploy_all() {
    echo "=========================================="
    echo "Deploying to $TARGET_HOST:${TARGET_DIR}/"
    echo "=========================================="

    if [ ! -d "$OUT_DIR" ]; then
        echo "Error: Output directory not found: $OUT_DIR"
        echo "Please run build.sh first"
        exit 1
    fi

    local count=0
    local success=0

    for exe in "$OUT_DIR"/*; do
        if [ -x "$exe" ] && [ -f "$exe" ]; then
            count=$((count + 1))
            if deploy_file "$exe"; then
                success=$((success + 1))
            fi
        fi
    done

    if [ $count -eq 0 ]; then
        echo "No executable files found in $OUT_DIR/"
        echo "Please run build.sh first"
        exit 1
    fi

    echo ""
    echo "Deployed $success/$count files successfully"
}

case "${1:-all}" in
    help|--help|-h)
        show_help
        ;;
    all)
        deploy_all
        ;;
    *)
        echo "Unknown option: $1"
        echo ""
        show_help
        exit 1
        ;;
esac