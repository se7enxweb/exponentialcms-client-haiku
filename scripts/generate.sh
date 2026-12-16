#!/usr/bin/env bash
# Generates src/ExpModels.{h,cpp} and src/ExpClient.{h,cpp} from schema/exponential-core.openapi.json
# (scripts/generate.py, Python 3 only).
set -euo pipefail
cd "$(dirname "$0")/.."
python3 scripts/generate.py schema/exponential-core.openapi.json src
