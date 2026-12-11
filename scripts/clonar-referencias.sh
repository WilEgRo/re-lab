#!/usr/bin/env bash
# Clona las referencias del lab en vendor/ (solo copia local).
# vendor/ NO se sube a GitHub (ver .gitignore): estos repos son grandes
# y tienen su propio historial. Aca solo se consultan.
set -euo pipefail
cd "$(dirname "$0")/.."

if [ -d vendor/rea ]; then
  echo "vendor/rea ya existe, lo salto."
else
  echo "Clonando REA (morluto/rea)..."
  git clone --depth 1 https://github.com/morluto/rea.git vendor/rea
fi

if [ -d vendor/awesome-reversing ]; then
  echo "vendor/awesome-reversing ya existe, lo salto."
else
  echo "Clonando awesome-reversing (HACKE-RC/awesome-reversing)..."
  git clone --depth 1 https://github.com/HACKE-RC/awesome-reversing.git vendor/awesome-reversing
fi

echo "Listo. Referencias en vendor/ (no se versionan)."
