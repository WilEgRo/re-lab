# Registro — Prueba del CLI de REA (2026-12-11)

## Qué se probó

En Linux (VM), sin instalar nada permanente:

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

## Conclusión (2026-12-11)

- El CLI de REA **funciona** en este entorno y sirve sin proveedor
  para análisis de JavaScript/Electron y web.
- Para binarios nativos (C, juegos compilados) necesita un proveedor.
  La opción libre es Ghidra, que se puede instalar en Windows o en
  Linux (VM). Instalar Java + Ghidra es pesado, pero viable.
- Mientras tanto, el lab sigue con las herramientas livianas
  (`file`, `strings`, `objdump`, `readelf`, `radare2`).

## Instalación de proveedores (2026-12-12)

Wilson aprobó instalar Ghidra + JADX + Kuna. Quedaron instalados
en `~/tools/` (fuera del repo), con las variables en
`~/tools/rea-env.sh` (cargadas también desde `~/.bashrc`):

- **Ghidra 12.2** (`~/tools/ghidra/ghidra_12.2_PUBLIC`, release
  oficial `Ghidra_12.2_build`, 879 MB) + **Temurin OpenJDK 25.0.5.1
  LTS** (`~/tools/jdk/jdk-25.0.5.1+2`, 304 MB). El `apt-get update`
  se quedó colgado en esta VM, así que el JDK se bajó como tarball
  oficial de Adoptium, no por apt.
- **JADX 1.5.7** (`~/tools/jadx/`, 118 MB) + puente
  **jadx-headless-mcp 0.8.0** (`jadx-headless-mcp-0.8.0-all.jar`,
  SHA-256 `4b9a01c2…a2372` verificado, coincide con el que pide REA).
- **Kuna 1.1018** (`~/tools/kuna/kuna`, 81 MB, SHA-256
  `6187ce1e…af2468`). REA verificó la 1.1000, así que la 1.1018
  figura como "unverified" en el doctor, pero sus checks dan
  healthy y funciona.

Pruebas hechas, todas sobre el binario propio
`targets/practica-01/adivina` (nunca sobre APKs comerciales):

- `java -version`: OpenJDK 25.0.5.1, 64-bit.
- `jadx --version`: 1.5.7. No se descompiló ningún APK comercial;
  solo versión y arranque.
- `kuna functions adivina`: encuentra `main` en `0x1120` y los
  importados. `kuna decompile adivina main`: descompila `main`
  correctamente (srand/rand, 7 intentos, puntos).
- `analyzeHeadless` de Ghidra sobre `adivina`: "Analysis
  succeeded", total 3 s. (El primer intento falló solo por usar
  un nombre de post-script inexistente, "Decompile"; sin
  post-script funciona.)
- `rea doctor --provider ghidra`: **healthy: true** (Ghidra 12.2,
  JDK 25, headless y descompilador nativo OK).
- `rea doctor --provider kuna`: **healthy: true** (Kuna 1.1018).
- `rea doctor --provider jadx`: **healthy: true**.
- `rea doctor` general: sigue en `healthy: false` solo por IDA
  (pago, no se instala) y por la skill de REA sin instalar
  (`skill:identity` missing, configuración del cliente). No es
  un fallo de los proveedores.
- `rea analyze adivina --provider kuna --format md`: evidencia
  generada, SHA-256 `ebe2274e…`, provider kuna 1.1018.
- `rea analyze adivina --provider ghidra --format md`: evidencia
  generada, mismo SHA, provider ghidra 12.2.

Pendiente: la skill de REA (`rea setup`) no se instaló porque es
configuración del cliente de agente, no del lab; IDA y Hopper no
se instalan (pago/licencia). Para Windows, Ghidra y JADX se
descargan de sus releases oficiales con Java 21+ (Ghidra) y JDK
completo (JADX); Kuna no tiene soporte para Windows todavía.
