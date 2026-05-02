#!/bin/bash

WORKTREE_DIR="worktree"

show_help() {
    echo "Usage: worktree.sh [OPTIONS] [NAME]"
    echo ""
    echo "Options:"
    echo "  --help    Show this help message"
    echo "  --delete [name]  Delete the worktree (default: test)"
    echo "  --merge [name]   Merge the worktree branch into current branch (default: test)"
    echo ""
    echo "Arguments:"
    echo "  NAME      Worktree name (creates worktree/<name> and branch <current>-<name>)"
    echo ""
    echo "Examples:"
    echo "  worktree.sh test        # Create worktree/test with branch <current>-test"
    echo "  worktree.sh --delete   # Delete worktree/test"
    echo "  worktree.sh --merge    # Merge worktree/test into current branch"
}

if [ "$1" = "--help" ]; then
    show_help
    exit 0
fi

CURRENT_BRANCH=$(git rev-parse --abbrev-ref HEAD)

if [ "$1" = "--delete" ]; then
    WORKTREE_NAME="${2:-test}"
    WORKTREE_PATH="${WORKTREE_DIR}/${WORKTREE_NAME}"
    BRANCH_NAME="${CURRENT_BRANCH}-${WORKTREE_NAME}"
    if [ ! -d "$WORKTREE_PATH" ]; then
        echo "Error: Worktree at $WORKTREE_PATH does not exist"
        exit 1
    fi
    echo "Deleting worktree at $WORKTREE_PATH..."
    git worktree remove --force "$WORKTREE_PATH"
    git branch -D "$BRANCH_NAME" 2>/dev/null
    echo "Done"
    exit 0
fi

if [ "$1" = "--merge" ]; then
    WORKTREE_NAME="${2:-test}"
    WORKTREE_PATH="${WORKTREE_DIR}/${WORKTREE_NAME}"
    BRANCH_NAME="${CURRENT_BRANCH}-${WORKTREE_NAME}"
    if [ ! -d "$WORKTREE_PATH" ]; then
        echo "Error: Worktree at $WORKTREE_PATH does not exist"
        exit 1
    fi
    git merge "$BRANCH_NAME" --no-edit
    exit 0
fi

if [ -z "$1" ]; then
    show_help
    exit 1
fi

WORKTREE_PATH="${WORKTREE_DIR}/${1}"
BRANCH_NAME="${CURRENT_BRANCH}-${1}"

if [ -d "$WORKTREE_PATH" ]; then
    echo "Error: Worktree at $WORKTREE_PATH already exists"
    exit 1
fi

echo "Creating worktree at $WORKTREE_PATH with branch $BRANCH_NAME..."
git worktree add -b "$BRANCH_NAME" "$WORKTREE_PATH"
echo "Done"
