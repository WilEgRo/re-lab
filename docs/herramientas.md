# Herramientas

## Estado verificado en Linux (VM, 2026-12-11)

| Herramienta | Estado | Uso |
|---|---|---|
| `git` 2.43.0 | Instalado | Clonar repos y versionar el lab |
| `node` v24.22.1 / `npm` 10.9.4 | Instalado | CLI de REA y herramientas JS |
| `python3` 3.12.3 | Instalado | Scripts y análisis |
| `gcc` 13.3.0 | Instalado | Compilar nuestros objetivos de práctica |
| `file` | Instalado | Identificar tipo de binario |
| `strings` | Instalado | Ver cadenas legibles de un binario |
| `objdump` | Instalado | Desensamblar y ver símbolos |
| `readelf` | Instalado | Ver cabeceras ELF |
| `radare2` / `rizin` | **Instalado: radare2 5.5.0** (2026-12-11, vía apt) | Desensamblador libre, liviano. Verificado con `r2 -AA` sobre `practica-01` |
| `rizin` | No instalado | Sucesor de radare2; opcional |
| `ghidra` | **Instalado: 12.2** (2026-12-12, `~/tools/ghidra/ghidra_12.2_PUBLIC`) | Descompilador libre (NSA). Verificado con `analyzeHeadless` sobre `practica-01` (análisis OK en 3 s) |
| `java` | **Instalado: Temurin OpenJDK 25.0.5.1 LTS** (2026-12-12, `~/tools/jdk/jdk-25.0.5.1+2`) | Requisito de Ghidra y JADX. `apt-get update` se quedó colgado en esta VM, así que se usó el tarball oficial de Adoptium, no apt |
| `jadx` | **Instalado: 1.5.7** (2026-12-12, `~/tools/jadx/`) | Descompilador libre de APKs Android (dex a Java). Verificado con `jadx --version` |
| `jadx-headless-mcp` | **Instalado: 0.8.0** (2026-12-12, `~/tools/jadx/jadx-headless-mcp-0.8.0-all.jar`, SHA-256 verificado) | Puente que REA usa para JADX |
| `kuna` | **Instalado: 1.1018** (2026-12-12, `~/tools/kuna/kuna`) | Descompilador libre en un solo ejecutable. Verificado: `kuna functions` y `kuna decompile main` sobre `practica-01` |
| IDA / Hopper | **No se instalan** | Pagos, con licencia. No se crackean ni se usan copias sin licencia |
| REA CLI (`rea-agents`) | **7.1.0, con proveedor configurado** | Ver registro abajo |

Verificar todo en cualquier momento:

```bash
bash scripts/verificar-herramientas.sh
```

## Activar los proveedores de REA

Las herramientas viven fuera del repo, en `~/tools/`. Antes de usar
REA, cargar las variables (también se cargan solas en cada shell
nueva, vía `~/.bashrc`):

```bash
source ~/tools/rea-env.sh
npx -y rea-agents@latest doctor --provider ghidra   # healthy: true
npx -y rea-agents@latest doctor --provider kuna     # healthy: true
npx -y rea-agents@latest doctor --provider jadx     # healthy: true
```

Variables que define `~/tools/rea-env.sh`: `JAVA_HOME`,
`GHIDRA_INSTALL_DIR`, `REA_KUNA_COMMAND` y `REA_JADX_MCP_JAR`.
El `doctor` general sigue diciendo `healthy: false` porque faltan
IDA (pago, no se instala) y la skill de REA (configuración del
cliente, no un proveedor): los tres proveedores instalados dan
`healthy: true` por separado, y `rea analyze` funciona con Ghidra
y con Kuna.

## REA CLI

Se prueba sin instalar nada permanente:

```bash
source ~/tools/rea-env.sh
npx -y rea-agents@latest analyze targets/practica-01/adivina --provider ghidra --format md
npx -y rea-agents@latest analyze targets/practica-01/adivina --provider kuna --format md
```

> Registro 2026-12-11 / 2026-12-12: ver `notes/registro-rea-cli.md`.

REA puede usar como "proveedor" de análisis profundo a Hopper, Ghidra,
IDA, JADX o Kuna. Con Ghidra, JADX y Kuna instalados, el análisis
nativo ya no está limitado; el análisis de JavaScript/Electron y web
no depende de eso.

## Herramientas opcionales (Windows)

- **Ghidra**: descargar de https://ghidra-sre.org, requiere Java 21+.
  Es la opción libre recomendada para descompilar.
- **x64dbg**: depurador libre para Windows.
- **radare2 / Cutter**: alternativa libre a Ghidra, más liviana.
- **Wireshark**: solo para analizar tráfico de red de programas propios.
- **Hopper / IDA**: solo con licencia legal. No son necesarios para
  empezar; Ghidra alcanza.

## Qué no se instala en este lab

- Ninguna herramienta paga sin licencia.
- Ningún crack, keygen, parche ni "activador".
- Ningún binario descargado de sitios dudosos.
