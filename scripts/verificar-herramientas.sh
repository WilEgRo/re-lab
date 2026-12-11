#!/usr/bin/env bash
# Muestra que herramientas del lab hay instaladas y sus versiones.
for cmd in git node npm python3 gcc file strings objdump readelf rizin radare2 java ghidra; do
  if command -v "$cmd" >/dev/null 2>&1; then
    echo "OK   $cmd: $($cmd --version 2>&1 | head -n 1)"
  else
    echo "FALTA $cmd"
  fi
done
echo "---"
echo "REA CLI (npx, sin instalar): npx -y rea-agents@latest --help"
