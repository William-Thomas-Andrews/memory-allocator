#!/usr/bin/env bash
# Configure and build the project, then run the test binary if the build succeeds.
# Any arguments are passed through to the binary.
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")"

cmake -S . -B build -DCMAKE_BUILD_TYPE="${BUILD_TYPE:-Debug}"
cmake --build build --parallel

exec ./build/bin/tests "$@"
