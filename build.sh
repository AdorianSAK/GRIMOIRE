#!/bin/bash

set -e

echo "=== GRIMOIRE BUILD ==="

cmake -S . -B build
cmake --build build

echo "=== BUILD COMPLETE ==="
