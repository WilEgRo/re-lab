# Práctica 01 — Adivina el número

Minijuego en C escrito por nosotros para este lab. Es el primer
objetivo legal: lo compilamos, lo jugamos y lo analizamos con las
herramientas básicas.

## Compilar

```bash
cd targets/practica-01
gcc -O2 -o adivina adivina.c
```

El binario `adivina` no se sube al repo (ver `.gitignore`).

## Jugar

```bash
./adivina
```

## Analizar (sin mirar el código fuente)

```bash
file adivina
strings adivina | head -60
objdump -d adivina | head -150
readelf -h adivina
```

Anotar lo observado en `../../notes/practica-01.md` siguiendo la
plantilla `../../notes/plantilla-analisis.md`: comportamiento y
lógica, nunca código descompilado pegado.

## Reglas del juego (para verificar tu análisis)

- Secreto entre 1 y 100, 7 intentos.
- Pistas "mayor" / "menor" después de cada intento.
- Puntos: 700 al primer intento, -100 por cada intento extra.
