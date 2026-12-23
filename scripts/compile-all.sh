#!/usr/bin/env bash
# Verifica que todos los sketches compilen con arduino-cli.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
FQBN_UNO="arduino:avr:uno"
FQBN_MEGA="arduino:avr:mega"
CONFIG="${ROOT}/arduino-cli.yaml"

if ! command -v arduino-cli >/dev/null; then
  echo "Instala arduino-cli: brew install arduino-cli" >&2
  exit 1
fi

arduino-cli core install arduino:avr >/dev/null 2>&1 || true

compile_sketch() {
  local sketch="$1" fqbn="$2"
  local name
  name="$(basename "$(dirname "$sketch")")"
  echo "Compiling $name ($fqbn) ..."
  arduino-cli compile --config-file "$CONFIG" -b "$fqbn" "$sketch"
}

MEGA=(
  codigodadoporelprofesor CODIGOHERIDEL pruebattatch pruebattatch2
  arduinotrafficklight_withpedestrian sketch_apr13a sketch_apr14a
  sketch_apr11a sketch_mar31a sketch_mar30a lab5
)

for s in "${MEGA[@]}"; do
  compile_sketch "${ROOT}/${s}/${s}.ino" "$FQBN_MEGA"
done

for dir in "${ROOT}"/*/; do
  base="$(basename "$dir")"
  [[ "$base" == "libraries" || "$base" == "scripts" ]] && continue
  ino="${dir}${base}.ino"
  [[ -f "$ino" ]] || continue
  skip=0
  for m in "${MEGA[@]}"; do [[ "$base" == "$m" ]] && skip=1; done
  [[ "$skip" -eq 1 ]] && continue
  compile_sketch "$ino" "$FQBN_UNO"
done

echo "All sketches compiled successfully."