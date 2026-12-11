# Herramientas

## Estado verificado en esta VM (Linux, 2026-12-11)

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
| `ghidra` | **No instalado** | Descompilador libre (NSA). Necesita Java 21+. Pesado (~400 MB). Opcional |
| `java` | **No instalado** | Requisito de Ghidra |
| IDA / Hopper | **No se instalan** | Pagos, con licencia. No se crackean ni se usan copias sin licencia |
| REA CLI (`rea-agents`) | A probar con `npx` | Ver registro abajo |

Verificar todo en cualquier momento:

```bash
bash scripts/verificar-herramientas.sh
```

## REA CLI

Se prueba sin instalar nada permanente:

```bash
npx -y rea-agents@latest --help
```

> Registro 2026-12-11: ver `notes/registro-rea-cli.md` (se completa con
> el resultado real de la prueba).

REA puede usar como "proveedor" de análisis profundo a Hopper, Ghidra,
IDA o Kuna. Sin ninguno de ellos, sus funciones de descompilado nativo
quedan limitadas; el análisis de JavaScript/Electron y web no depende
de eso.

## Herramientas opcionales (PC de Wilson, Windows)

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
