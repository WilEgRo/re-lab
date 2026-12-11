# Registro — Prueba del CLI de REA (2026-12-11)

## Qué se probó

En la VM Linux, sin instalar nada permanente:

```bash
npx -y rea-agents@latest --help
npx -y rea-agents@latest doctor
npx -y rea-agents@latest analyze targets/practica-01/adivina --format md
```

## Resultados

- **Versión:** `rea@7.1.0`. El `--help` funciona y lista decenas de
  comandos (`analyze`, `decompile`, `analyze-javascript-application`,
  `capture-web-screenshot`, `doctor`, etc.).
- **`doctor`:** `healthy: false`. Ningún proveedor de análisis profundo
  está configurado: `ghidra`, `ida`, `jadx` y `kuna` aparecen todos
  como no disponibles.
- **`analyze` sobre nuestro binario `adivina`:** falla con
  `provider_unavailable` — "No analysis tool that can open this file
  is set up on this computer yet." Es el resultado esperado sin
  proveedor.

## Qué pide REA para análisis nativo

Según su propio mensaje de remediación, alguna de estas opciones:

- **Ghidra (libre, recomendado):** instalar JDK 64-bit 25 o más nuevo,
  extraer Ghidra 12.x (>= 12.2) y poner `GHIDRA_INSTALL_DIR`.
  Es pesado (Java + ~400 MB) y por eso queda como paso opcional.
- **Hopper:** tiene modo demo gratuito, con límites del vendedor.
  Se instala con `rea setup`.
- **Kuna:** descompilador libre en un solo ejecutable; REA no lo
  descarga, hay que aportar el ejecutable y poner `REA_KUNA_COMMAND`.
- **IDA:** pago, con licencia. No se usa acá.

## Conclusión

- El CLI de REA **funciona** en este entorno y sirve sin proveedor
  para análisis de JavaScript/Electron y web.
- Para binarios nativos (C, juegos compilados) necesita un proveedor.
  La opción libre es Ghidra, que se puede instalar en la PC de Wilson
  (Windows) o acá más adelante si Wilson lo aprueba explícitamente
  (instalar Java + Ghidra es pesado, pero viable).
- Mientras tanto, el lab sigue con las herramientas livianas
  (`file`, `strings`, `objdump`, `readelf`, `radare2`).
