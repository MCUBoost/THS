#!/bin/bash
set -e

if [ "$1" = "--debug-test" ]; then
    echo "--- [Local Debug Test Mode] ---"
    bpm --config Debug --project "$TARGET_PROJECT"
    bpm --build Debug
    bpm --test Debug
    exit 0
fi

if [ "$CI" = "true" ]; then
    echo "--- [CI Mode] ---"
    bpm --config Release --project "$TARGET_PROJECT"
    bpm --build Release
    bpm --test Release
else
    echo "--- [Development Mode - Bash Ready] ---"
    exec "$@"
fi
