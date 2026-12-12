# Niveles del original: cómo se llenan (estructura, no contenido)

Análisis REA de los paquetes de niveles pre-construidos de Crossword
Master (Easybrain), APK `com.easybrain.crossword.puzzles` 2.0.0.
Muestra: los 40 niveles en español del APK (20 es-ES + 20
es-MX-LATAM, completos), más verificación parcial en en-US (47) y
de-DE (20) y en los tutoriales en español (4).

> Clean-room: este archivo describe solo ESTRUCTURA y ESTADÍSTICAS.
> No contiene palabras de los niveles con sus pistas, ni assets, ni
> código descompilado. Los números son agregados sobre la muestra.

## 1. Formato del nivel (entendido: sí)

Cada nivel es un bundle UnityFS (`UnityFS`, Unity 2022.3.62f2) con:

- Un `MonoBehaviour` **LevelBundle**: solo trae `Size` (ancho x alto)
  y la ruta a los datos.
- Un `MonoBehaviour` **LevelBundleData**: trae la lista `Cells` (en
  orden fila por fila) y `PrefilledVariants` (una variante por nivel,
  `Difficulty` 0).
- Cada celda es una referencia a uno de 4 tipos:
  - `CellDataChar`: una letra (un entero con el código del carácter).
  - `CellDataHintText`: pista de texto, con `Dir` y el texto.
  - `CellDataHintIcon`: pista de imagen, con `Dir` y la referencia
    al sprite.
  - `CellDataHintDoubleText`: DOS pistas en una sola casilla, una
    para la palabra de la derecha (`TextR`) y otra para la de abajo
    (`TextB`).
- `Dir` es la ORIENTACIÓN de la palabra que la pista pregunta:
  `1` = horizontal, `2` = vertical. (Verificado emparejando cada
  pista con su palabra: 0 palabras sin pista en los 40 niveles.)
- `PrefilledCells` es una lista de enteros codificados como
  `(fila << 8) | (columna + 1)`. Es la lista de celdas que el juego
  prepara al arrancar el nivel (`SetupPrefilledCells` en los
  metadatos IL2CPP). Ver la pregunta abierta en §5.

## 2. Tamaños de tablero

| Tamaño (ancho x alto) | Niveles en español (40) |
|---|---|
| 7 x 7 | 4 |
| 7 x 9 | 30 |
| 8 x 10 | 6 |

En en-US aparecen además tableros de 14 x 16 (2 de 47). El tamaño
dominante en español es **7 x 9 (63 casillas)**, no 10 x 10.

- Palabras por nivel: 19 a 31, media **24,3**.
- Celdas de letra por nivel: media **43,1**. Celdas de pista: media
  **20,1**. Celdas vacías: exactamente **1 por nivel**, siempre la
  esquina inferior derecha.

## 3. Longitudes de palabra: cortas, no largas

Distribución sobre 972 palabras (40 niveles):

| Largo | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|
| Cantidad | 141 | 220 | 184 | 151 | 90 | 108 | 18 | 53 | 7 |

- Largo medio de palabra: **3,55 letras**.
- El **71,6%** de las palabras tiene 4 letras o menos.
- Palabras de 1 letra: media **3,5 por nivel** (símbolos y
  abreviaturas; el original las usa sin miedo, en cantidad parecida
  a nuestro tope de 4).

Palabras DISTINTAS por largo (riqueza del diccionario efectivo, en
solo 40 niveles):

| Largo | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|
| Distintas | 22 | 127 | 129 | 142 | 87 | 104 | 18 | 53 | 7 |

El diccionario del original es más rico justo donde el nuestro es
más pobre: 127 palabras distintas de 2 letras, 129 de 3 y 142 de 4.
Son palabras comunes del español, no nombres propios. En nuestro
vocabulario Pokémon Gen 2-9, en cambio, casi no hay palabras de 3
letras (2 nombres) y hay pocas de 4 (12): por eso nuestros huecos
de 3-4 letras no se llenaban nunca.

## 4. Dónde van las pistas

- **Fila 0: el 100% de las casillas son pistas** (7 u 8, según el
  ancho). Son las pistas de las palabras verticales de cada columna.
- **Columna 0: exactamente 1 pista por nivel**, siempre la esquina
  (0,0): es la pista del primer vertical. El resto de la columna 0
  son letras.
- **Última columna: 6 a 9 pistas** (casi toda la columna). Son las
  pistas de las palabras horizontales de la FILA SIGUIENTE: la pista
  de la palabra horizontal de la fila `r` está al final de la fila
  `r-1`. La esquina superior derecha es la pista de la primera
  palabra horizontal.
- **Pistas interiores: media 6,0 por nivel**, de las cuales unas
  4,25 son celdas dobles (dos pistas en una casilla: una horizontal
  y una vertical) y el resto simples a la izquierda de su palabra.
- Tipos de pista por nivel (media): texto 10,53, icono 5,28,
  dobles 4,25.
- Cada palabra tiene exactamente UNA pista (0 palabras sin pista en
  la muestra de 40 niveles, con las reglas de ubicación de arriba).

### Discrepancia con las capturas

En los datos guardados, el borde de pistas horizontales está en la
**última columna** (derecha). En las capturas del juego en vivo que
mandó Wilson, el borde de pistas horizontales está en la **primera
columna** (izquierda). La estructura es la misma en ambos casos (un
borde de pistas verticales + un borde de pistas horizontales +
dobles interiores), pero la orientación guardada y la mostrada no
coinciden: puede ser un espejo al mostrar, o un catálogo en vivo con
otra plantilla. Para nuestro juego se mantiene lo que pidió Wilson
(fila 0 + columna 0 llenas de pistas).

## 5. El primer vertical: cómo lo resuelven ellos

El primer vertical (columna 0) es LARGO: mide `alto - 1` (6 en 7x7,
8 en 7x9, 9 en 8x10) y lo cruzan 6, 8 o 9 horizontales, una por fila.
Es exactamente la configuración que a nosotros nos mata.

Los largos de las horizontales que lo cruzan (40 niveles): 1 letra:
48, 2: 71, 3: 50, 4: 29, 5: 30, 6: 80, 7: 10. O sea, lo cruzan
palabras de todos los largos, pero el sistema se puede resolver
porque:

1. El diccionario tiene cientos de palabras cortas distintas (ver
   §3): para cada cruce hay muchos candidatos.
2. El tablero es chico (7x9): son 8 cruces, no 9 o 10.
3. Cada celda de letra pertenece a exactamente **2 palabras** (una
   horizontal y una vertical): 1724 de 1724 celdas en la muestra.
   El tablero está entrecruzado al 100%, sin letras sueltas.

### Pistas parciales

El 12% de los textos de pista (91 de 761) no son definiciones sino
**patrones con guiones bajos** que revelan algunas letras de la
respuesta y tapan el resto (el formato que se ve en las capturas:
una pista que muestra una o dos letras de la palabra y el resto en
blanco). Es el mismo truco que nuestra "palabra cortada", pero al
revés: ellos revelan algunas letras EN LA PISTA; nosotros ponemos
el trozo en el tablero y revelamos el resto en la pista.

### Pregunta abierta: `PrefilledCells`

Cada nivel trae una sola variante (`Difficulty` 0) cuya lista cubre
el **92,8% de las celdas de letra** (90-95%; en tutoriales 82,5%).
El juego tiene un método `SetupPrefilledCells`, así que la lista se
usa al arrancar el nivel, pero su significado exacto en runtime no
se pudo determinar con datos estáticos: las capturas del juego en
vivo muestran muchas menos letras dadas al inicio. Hipótesis: los
niveles incluidos en el APK son un catálogo de respaldo y el
catálogo en vivo usa otra variante, o la lista alimenta la vista
previa/patrones y no el tablero inicial. **No copiar el 93% como
"letras dadas al inicio"** hasta resolverlo con observación en vivo.

## 6. La respuesta a nuestro problema de llenado

El original NO resuelve el llenado en runtime. Los niveles son
**pre-construidos y empaquetados**: el problema se resuelve una vez,
fuera de la app (curaduría o generador offline sin límite de
tiempo), y la app solo los carga. Además:

1. Tableros chicos: 7x9 dominante.
2. Palabras cortas: media 3,55 letras; 71,6% de 4 o menos.
3. Diccionario rico en cortas: 127/129/142 distintas de 2/3/4.
4. Palabras de 1 letra libres (~3,5 por nivel).
5. Todo entrecruzado; una sola celda vacía (la esquina).
6. Pistas parciales que revelan algunas letras (12%).

## 7. Qué copiar ESTRUCTURALMENTE en poke-crossword

1. **Generar las plantillas offline y embarcar solo las que llenan
   20/20.** Fácil B (7x7) ya llena 20/20 con la cortada: es la
   primera plantilla densa válida y el modelo a seguir. No generar
   en runtime con presupuesto corto.
2. **Tamaño principal 7x9, como el original**, no 10x10. El 10x10
   (Medio) sigue sin llenarse; el 7x7 (Fácil) sí. Probar Medio en
   7x9 antes que en 10x10.
3. **Largo efectivo medio ~3,5 letras.** La "palabra cortada" ya es
   nuestro equivalente del diccionario corto del original: el trozo
   que va en el tablero debe ser de 3-5 letras en la mayoría de los
   casos, aunque la palabra completa sea larga.
4. **Medir la riqueza del diccionario efectivo por largo** (palabras
   distintas que pueden ocupar cada largo, contando trozos): es la
   métrica que predice si una plantilla se llena. El original tiene
   127/129/142 en 2/3/4; nosotros debemos medir la nuestra con
   trozos incluidos.
5. **Mantener ~3-4 palabras de 1 letra por tablero** (ya es la
   regla; el original tiene 3,5 de media).
6. **Tablero 100% entrecruzado**: cada celda de letra en 2 palabras;
   tolerar 1 celda vacía en la esquina, como hace el original.
7. **Pista parcial**: la nuestra ya muestra el patrón con la mayoría
   de las letras tapadas; medir qué porcentaje de pistas son
   parciales y no regalar la respuesta.
8. **Ubicación de pistas**: mantener fila 0 + columna 0 como pidió
   Wilson. Anotar el truco del original como alternativa si vuelven
   los puntos separadores: la pista horizontal puede ir al final de
   la fila anterior (columna derecha) en vez de ocupar la columna 0,
   y así la columna 0 queda 100% letras del primer vertical.
9. **Dificultad por cantidad de pistas/ayudas, no por tamaño** (ya
   pedido por Wilson): en fácil más letras reveladas y más ayudas,
   en difícil pistas más ambiguas, pero sin hacerlo imposible.
10. **No copiar el 93% de prefilled** como letras dadas al inicio
    hasta resolver la pregunta abierta de §5.

## Método y herramientas

- Extracción de los bundles con `zipfile` (Python) y parseo
  UnityFS con UnityPy 1.25.4 (instalado solo para este análisis).
- Reconstrucción de la grilla en orden fila por fila; palabras =
  tramos máximos de celdas de letra; emparejamiento pista-palabra
  por las reglas de ubicación (§1, §4): 0 palabras sin pista en 40
  niveles, lo que valida la lectura.
- `strings` sobre `global-metadata.dat` para los nombres
  (`SetupCells`, `SetupPrefilledCells`, `PrefilledData`,
  `PrefilledCells`, `CellDataHintDoubleText` con `TextR`/`TextB`).
- No se ejecutó el APK, no se extrajeron assets para reutilizar, no
  se pegó código descompilado.
