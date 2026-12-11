# Análisis — Práctica 01: Adivina el número

## Objetivo

- Nombre: `targets/practica-01/adivina`
- Origen: **propio**. Código escrito por nosotros para este lab.
- Fecha: 2026-12-11
- Herramientas usadas: `file`, `strings`, `objdump`, `readelf`, `nm`,
  ejecución directa y REA CLI (ver `registro-rea-cli.md`).

## 1. Comportamiento observado (caja negra)

Al ejecutar, el programa:

- Dice que hay que adivinar un número secreto entre 1 y 100.
- Da 7 intentos.
- Después de cada intento dice si el secreto es "mayor" o "menor".
- Si se acierta, felicita, dice en cuántos intentos y muestra puntos.
- Si se agotan los intentos, revela el número secreto.
- Si se escribe algo que no es un número, dice "Eso no es un numero."
  y termina.

Prueba real (entrada `50, 25, 75, 60, 70, 65, 68`): todas las respuestas
fueron "menor" y al final reveló que el secreto era **3**. Cada ejecución
elige un secreto distinto.

## 2. Lógica descubierta

- El secreto es un número entero entre 1 y 100, elegido al azar en cada
  ejecución (usa la hora actual como semilla del generador aleatorio).
- Máximo 7 intentos; no hay forma de seguir jugando después.
- Puntaje: 700 puntos si se acierta al primer intento, y baja 100 por
  cada intento extra (600, 500, ...). Nunca baja de 0.
- La comparación es simple: intento menor que el secreto → "mayor",
  intento mayor → "menor", igual → victoria.

## 3. Funciones / partes identificadas

Por lo que hacen, sin copiar código:

- Una parte genera el número secreto (aleatorio entre 1 y 100).
- La parte principal (símbolo `main`) pide intentos, compara y muestra
  las pistas, y controla el fin del juego.
- Una parte calcula los puntos según los intentos usados.
- Con la compilación usada (`gcc -O2`), las dos partes pequeñas quedaron
  integradas dentro de la principal: en la tabla de símbolos solo
  aparece `main` (dirección `0x1120`, tamaño `0x184` bytes).
- El programa usa funciones estándar del sistema para aleatorio
  (`srand` / `rand` de glibc).

## 4. Evidencia

- `file`: ejecutable ELF 64-bit, x86-64, enlazado dinámicamente,
  PIE, no despojado de símbolos (not stripped), punto de entrada
  `0x12b0`, BuildID `9d303e28d29315640b76e0115bded79e90c737ec`.
- `strings`: aparecen los mensajes del juego ("Adivina el numero
  secreto entre %d y %d.", "El secreto es mayor.", "El secreto es
  menor.", "Puntos: %d", "Se acabaron los intentos. El numero era %d.")
  y el nombre del archivo fuente `adivina.c`.
- `readelf -h`: ELF64, little endian, UNIX System V, tipo DYN
  (ejecutable independiente de posición), máquina x86-64.
- `objdump -d`: el desensamblado empieza con la inicialización
  estándar del programa; el `main` está en `0x1120`.
- `nm`: solo `main` como símbolo propio de texto; `srand` y `rand`
  son importados de glibc.
- `radare2` 5.5.0 (`r2 -AA`, `afl`): encontró `main` en `0x1120`
  (13 bloques, 400 bytes) y los importados `srand`, `rand`, `time`,
  `scanf` (`__isoc99_scanf`), `printf` (`__printf_chk`) y `puts`.
- REA CLI: el análisis profundo del binario no pudo correr porque
  no hay ningún proveedor (Ghidra/Hopper/IDA/Kuna) instalado.
  Ver `registro-rea-cli.md`.

## 5. Especificación para reimplementar

Nuestra versión (en `rebuilds/`) tiene que:

1. Elegir un secreto entero entre 1 y 100 al azar.
2. Pedir intentos al usuario, hasta 7.
3. Tras cada intento, indicar "mayor" o "menor".
4. Al acertar, mostrar intentos usados y puntos (700, -100 por intento
   extra, mínimo 0).
5. Al agotar intentos, revelar el secreto.
6. Si la entrada no es un número, avisar y terminar.

## 6. Lo que no se pudo determinar

- Nada relevante: al ser código propio y con símbolos, todo el
  comportamiento quedó verificado con las pruebas.

## 7. Notas legales

Objetivo 100% propio, escrito para este laboratorio. No hay licencias
de terceros ni código ajeno. Analizarlo es totalmente legal.
