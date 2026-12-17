#!/usr/bin/env bash
# Generates src/ExpModels.{h,cpp} and src/ExpClient.{h,cpp} from schema/exponential-$CONTRACT.openapi.json
# (scripts/generate.py, Python 3 only).
set -euo pipefail
cd "$(dirname "$0")/.."
# CONTRACT=core|extended picks the kernel document (scripts/sync-contract.sh); default core
CONTRACT=${CONTRACT:-core}
case "$CONTRACT" in core|extended) ;; *) echo "FAIL CONTRACT=$CONTRACT: use core or extended" >&2; exit 1 ;; esac
python3 scripts/generate.py schema/exponential-$CONTRACT.openapi.json src
