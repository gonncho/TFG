#!/bin/bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
RESULTS_DIR="$ROOT_DIR/documentacion/resultados"
SERIAL0_LOG="$ROOT_DIR/laboratorio/optee/out/bin/serial0.log"
JSON_OUT="$RESULTS_DIR/optee_ml_dsa_qemu_latest.json"
MD_OUT="$RESULTS_DIR/optee_ml_dsa_qemu_latest.md"

mkdir -p "$RESULTS_DIR"

"$ROOT_DIR/scripts/run_qemu_command.sh" optee_example_ml_dsa
"$ROOT_DIR/scripts/parse_ml_dsa_qemu_log.py" "$SERIAL0_LOG" --markdown "$MD_OUT" >"$JSON_OUT"

echo "Resultados guardados en:"
echo "  $JSON_OUT"
echo "  $MD_OUT"
