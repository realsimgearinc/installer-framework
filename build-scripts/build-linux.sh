#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")/.."

rm -f CMakeUserPresets.json

conan install . \
    -pr:a fedora44-amd64-release \
    --build=missing

set +u
source build/Release/generators/conanbuild.sh
set -u

cmake --preset conan-release
cmake --build --preset conan-release
