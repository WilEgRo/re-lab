# Flujo clean-room (habitación limpia)

La idea es simple: **una persona (o una sesión) observa y documenta,
otra implementa sin haber visto el código original**. Así la nueva
versión es nuestra, aunque haga lo mismo.

No es un "vacío legal": es legal cuando se hace bien, con separación
real entre observación e implementación, sin copiar código ni romper
protecciones.

## Paso 0 — Elegir el objetivo

Solo vale si cumple **al menos una** de estas condiciones:

- Lo escribimos nosotros.
- Es open source con licencia que lo permite.
- Es un crackme o reto hecho para practicar (crackmes.one, reversing.kr).
- Tenemos permiso escrito del autor.
- Es un binario del sistema (por ejemplo `/usr/bin/true`) para aprender.

Si no cumple ninguna: **no se toca**. Nada de juegos comerciales,
programas pagos ni apps sin permiso.

## Paso 1 — Observar desde fuera (caja negra)

Antes de abrir ninguna herramienta de análisis:

- Ejecutar el programa y anotar qué hace.
- Probar entradas válidas, inválidas y extremas.
- Anotar salidas, mensajes, archivos que crea, red que usa.
- Dibujar el flujo en palabras: "si el usuario hace X, pasa Y".

Todo va a `notes/<objetivo>.md`, con nuestras palabras.

## Paso 2 — Análisis estático

Con herramientas, sin ejecutar código sospechoso:

```bash
file <binario>
strings <binario> | head -100
objdump -d <binario> | head -200
readelf -h <binario>
```

Anotar **qué se descubrió** (por ejemplo: "usa la función de
aleatorio del sistema y compara con un número entre 1 y 100"),
nunca pegar bloques de código descompilado o assembly en las notas.

Si se usa Ghidra o REA, lo mismo: la nota guarda la **conclusión**,
no el código.

## Paso 3 — Análisis dinámico (solo si es seguro)

- Solo con binarios propios o de práctica.
- Nunca ejecutar malware ni binarios de origen desconocido.
- Observar con un depurador o con registros (logs) propios.

## Paso 4 — Especificación propia

Escribir en `notes/<objetivo>.md`, en español y con nuestras palabras:

- Qué hace la función, paso a paso.
- Entradas, salidas y casos borde.
- Reglas descubiertas (fórmulas, límites, estados).

Esta especificación es lo único que mira quien implementa.

## Paso 5 — Reimplementación

- En `rebuilds/<objetivo>/`, desde cero.
- Sin tener abierto el binario ni el desensamblado mientras se escribe.
- Código nuestro, con nuestros nombres, nuestra estructura y nuestros
  comentarios. Puede ser en otro lenguaje.
- Sin copiar textos, gráficos, sonidos, nombres ni marcas del original.

## Paso 6 — Verificación

- Probar nuestra versión con las mismas entradas del paso 1.
- Comparar **comportamiento**, no código.
- Anotar diferencias y corregir.

## Qué nunca va en las notas ni en los rebuilds

- Código descompilado o desensamblado copiado.
- Strings internos, claves, tokens o datos del original.
- Assets (imágenes, audio, fuentes) del original.
- Instrucciones para saltar licencias, DRM o protecciones.
- Binarios del objetivo original.
