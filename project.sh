#!/usr/bin/env bash
# Keep the original 8.2 build's relative paths inside a temporary workspace.
set -euo pipefail
cd "$(dirname "$0")"
root=$PWD
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
mkdir "$work/app"
cp -R Source Browser Guide.txt host.json "$work/app/"
cd "$work/app/Source"
case "${1:-test}" in
  test)
    sh test.sh
    node addontest.js
    node workertest.js
    node listtest.js
    ;;
  browser) python3 browser_test.py ;;
  build)
    python3 build.py
    python3 verify.py
    mkdir -p "$root/dist"
    cp ../../yougotnochance-8.2-Setup.exe ../yougotnochance.exe ../StudyLink.exe ../host.json ../Guide.txt "$root/dist/"
    cp -R ../Browser "$root/dist/"
    ;;
  *) echo 'Usage: bash project.sh [test|browser|build]' >&2; exit 2 ;;
esac
