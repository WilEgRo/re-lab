# re-lab — Laboratorio de ingeniería inversa (legal, clean-room)

Laboratorio personal para aprender ingeniería inversa de forma legal:
observar cómo funciona un programa o un juego, entender su lógica y
construir **nuestra propia versión con código nuestro**.

> **Regla de oro:** acá no se copia código, no se saltan licencias,
> no se rompe DRM y no se usan assets, marcas ni código de otros.
> Inspiración sí, copia no. Ver `docs/flujo-clean-room.md`.

## Qué hay en este repo

| Carpeta / archivo | Qué es |
|---|---|
| `docs/flujo-clean-room.md` | El flujo de trabajo paso a paso |
| `docs/herramientas.md` | Herramientas, qué hay instalado y qué es opcional |
| `targets/` | Objetivos de práctica **legales**: crackmes, open source o binarios propios |
| `targets/practica-01/` | Primer objetivo: un minijuego hecho por nosotros |
| `notes/` | Notas de análisis (comportamiento y lógica, nunca código descompilado pegado) |
| `notes/plantilla-analisis.md` | Plantilla para cada análisis nuevo |
| `rebuilds/` | Nuestras reimplementaciones propias, desde cero |
| `scripts/` | Scripts de ayuda (verificar herramientas, clonar referencias) |
| `vendor/` | **No se sube a GitHub.** Clones locales de referencia, ignorados por `.gitignore` |

## Las dos referencias

### REA — `morluto/rea`
Herramienta (MCP/CLI) para agentes de IA que analiza binarios nativos,
apps JavaScript/Electron, ensamblados .NET, apps Android y sitios web,
apoyándose en desensambladores como Ghidra, Hopper o IDA.
Licencia MIT. No se incluye su código en este repo: se clona aparte
con `scripts/clonar-referencias.sh` o se usa su CLI de npm.

### awesome-reversing — `HACKE-RC/awesome-reversing`
No es una herramienta: es una **lista curada de recursos para aprender**
ingeniería inversa desde cero (Assembly, internos del SO, crackmes,
deobfuscation, anti-debug, reversing de C++, ejecución simbólica, etc.).
Tampoco se incluye su contenido en este repo: se clona aparte.

## Flujo de trabajo (resumen)

1. **Elegir objetivo legal** (propio, open source, crackme o con permiso).
2. **Observar** el comportamiento desde fuera: qué hace, qué entradas
   acepta, qué salidas produce.
3. **Analizar** con herramientas (`file`, `strings`, `objdump`, Ghidra...)
   y anotar la **lógica** en `notes/`, sin pegar código descompilado.
4. **Especificar** la funcionalidad con nuestras palabras.
5. **Implementar** en `rebuilds/` desde cero, sin mirar el código original
   mientras se escribe.
6. **Verificar** que nuestra versión se comporta igual, con pruebas propias.

Detalle completo: `docs/flujo-clean-room.md`.

## Empezar en esta VM (Linux)

```bash
git clone https://github.com/WilEgRo/re-lab.git
cd re-lab
bash scripts/verificar-herramientas.sh
bash scripts/clonar-referencias.sh   # opcional, solo referencias locales
```

## Empezar en la PC de Wilson (Windows)

```bash
git clone https://github.com/WilEgRo/re-lab.git
cd re-lab
# Instalar Git, Python 3 y un compilador (Visual Studio Build Tools o MinGW)
# Ghidra es opcional: necesita Java 21+ (ver docs/herramientas.md)
```

## Primer práctica

`targets/practica-01/` — minijuego "adivina el número", hecho por nosotros.
Compilar, ejecutar, analizarlo con las herramientas básicas y completar
la nota en `notes/practica-01.md`.

## Lo que nunca se hace acá

- Analizar juegos o programas comerciales sin permiso.
- Copiar código descompilado, assets, gráficos, música o marcas.
- Saltar licencias, activaciones, DRM o protecciones.
- Subir binarios pesados, `node_modules/`, herramientas pagas o claves.

## Estado del lab

Montado el 2026-12-11 en una VM Linux. Ver `docs/herramientas.md` para
el detalle de qué se probó y qué quedó pendiente.
