# Análisis — Crossword Puzzles (Easybrain) / APK recibido

## ✅ Actualización 2026-12-11: el APK correcto sí es el juego

Wilson subió un segundo APK, `Crossword Master.apk`
(fileId `1DbaTH-Y2pMdiXcmg4FBoKNQSRrl5oPQ6`), y esta vez
**sí es el juego correcto**: el manifest verificado dice
package `com.easybrain.crossword.puzzles`, versión `2.0.0`
(versionCode `20000074`). El detalle completo está en la
sección 8 de esta nota. El hallazgo del primer APK (la tienda
Uptodown) queda abajo como antecedente.

## Antecedente: primer APK (Uptodown, no el juego)

## Objetivo (primer APK)

- Nombre: Crossword Puzzles — el archivo recibido se llama
  `uptodown-com.easybrain.crossword.puzzles.apk`
- Origen: APK subido por Wilson a Google Drive (carpeta muse.ia),
  descargado de Drive con fileId
  `1pAyCJEYUyhHDGvUr6eF6nVLdP0TqlSfq`
- Fecha: 2026-12-11
- Herramientas usadas: conector de Google Drive, `file`, `sha256sum`,
  Python (zipfile) y un parser propio de AndroidManifest.xml con la
  librería estándar. No había `aapt`, `apktool` ni `jadx` en la VM.

## ⚠️ Hallazgo principal: el APK no es el juego

El nombre del archivo hace pensar en el juego de crucigramas de
Easybrain, pero el APK que se descargó **es la tienda Uptodown**,
no el juego. La evidencia:

- Package del manifest: `com.uptodown`
- Versión: `7.47` (versionCode `747`)
- Actividad principal: `com.uptodown.activities.MainActivity`
- En todo el manifest no aparece ni `easybrain` ni `crossword`.
- El SHA256 del archivo coincide exactamente con el que publica
  Uptodown para su App Store 7.47 (ver Evidencia).

Esto no es un error de análisis: es lo que bajó Uptodown cuando se
descargó el juego desde su web, con ese nombre de archivo. Para
analizar el juego de verdad hace falta el APK cuyo package sea
`com.easybrain.crossword.puzzles`.

## 1. Comportamiento observado (caja negra)

No se ejecutó el APK. Lo observado es solo a nivel de manifest y de
descripción pública, no hay observación en tiempo de ejecución.

Lo que hace la app descargada, según su descripción pública y su
manifest, es funcionar como tienda de aplicaciones para Android:
buscar apps y juegos, ver su ficha, descargarlos, instalarlos,
gestionar las apps instaladas, sus actualizaciones y sus versiones
anteriores. También tiene lista de deseos, reseñas, perfil de usuario
y notificaciones de descarga.

Lo que hace el juego que Wilson quería, según la descripción pública
de Easybrain en Google Play, es otra cosa: es un crucigrama por
turnos para adultos, donde el jugador y su oponente completan juntos
un crucigrama y compiten por el puntaje más alto. Las pistas están
dentro de las casillas (estilo escandinavo), algunas pistas son
imágenes, se sacan letras de un mazo y se colocan una por una para
formar palabras. Cada letra correcta suma un punto y completar una
palabra suma puntos extra. Tiene pistas de ayuda, autoguardado y no
tiene límite de tiempo.

## 2. Lógica descubierta

Del juego no se descubrió nada: el APK recibido no lo contiene.

De la tienda Uptodown, solo a nivel de nombres de pantallas: el flujo
general es buscar, ver la ficha de la app, descargar, instalar y
después gestionar actualizaciones y versiones anteriores. No se
analizó código, así que no hay reglas, fórmulas ni lógica interna
documentada acá.

## 3. Funciones / partes identificadas

Del APK descargado (Uptodown App Store 7.47), por lo que hacen sus
pantallas y servicios, sin mirar código:

- Pantalla principal y búsqueda de apps y juegos.
- Ficha de cada app: descripción, reseñas, versiones anteriores,
  permisos e información.
- Descargas e instalación de APKs, con notificaciones de progreso.
- Mis apps y actualizaciones: ver qué está instalado y qué se puede
  actualizar o revertir a una versión anterior.
- Lista de deseos, listas públicas, perfil y estadísticas de usuario.
- Inicio de sesión, recuperación de contraseña y ajustes de idioma,
  privacidad y uso de datos.
- Variante para TV, con sus propias pantallas de inicio, búsqueda y
  descargas.
- Servicios en segundo plano para mensajería, autenticación y trabajos
  programados (descargas y sincronización).

Permisos declarados en el manifest (resumen, no lista de código):
internet y estado de red, instalar y eliminar paquetes, gestionar
almacenamiento externo, consultar todos los paquetes, cuentas y
autenticación, notificaciones, arranque del dispositivo, servicio en
primer plano, biometría y publicidad (AD_ID). Son permisos típicos
de una tienda/instalador, no de un juego de crucigramas.

Datos técnicos del APK:

- Tamaño: 15.772.969 bytes (15,04 MB)
- SHA256:
  `0ac15e95395d8259f446e7d69f1c0503aa35c04c3e10dbd2bf0049732223dcd3`
- Package: `com.uptodown`, versión `7.47`, versionCode `747`
- minSdkVersion `23` (Android 6.0), targetSdkVersion `36`,
  compileSdkVersion `37`
- 4 archivos dex (`classes.dex` a `classes4.dex`), 2.208 entradas
  en el zip, librerías nativas para arm64-v8a, armeabi-v7a, x86 y
  x86_64, y `app-metadata.properties` con Android Gradle Plugin 9.3.1

## 4. Evidencia

- Descarga con el conector de Google Drive: éxito, 15.772.969 bytes,
  `file` lo identifica como Android package (APK).
- SHA256 calculado en local y SHA256 publicado por Uptodown para su
  App Store 7.47: coinciden.
- Manifest parseado con Python (librería estándar): package
  `com.uptodown`, 65 actividades, 15 servicios, 11 receivers y
  4 providers. Sin menciones a `easybrain` ni `crossword`.
- Descripción pública del juego (Easybrain, Google Play): crucigrama
  por turnos, pistas en las casillas, letras de un mazo, pistas con
  imágenes, ayuda, autoguardado, sin límite de tiempo.
- Descripción pública de la tienda (Uptodown): app oficial para
  descargar, instalar y gestionar apps en Android.

Fuentes públicas consultadas:

- Google Play, Crossword Master - Word Puzzle, Easybrain,
  `com.easybrain.crossword.puzzles`
  (https://play.google.com/store/apps/details?id=com.easybrain.crossword.puzzles)
- Uptodown App Store 7.47, Uptodown.com
  (https://uptodown-android.en.uptodown.com/android/download)

## 5. Especificación para reimplementar

Pendiente: la define Wilson cuando confirme cuál es el objetivo.

Dos caminos posibles, sin elegir por él:

- Si el objetivo es el juego de crucigramas de Easybrain: conseguir
  el APK correcto (`com.easybrain.crossword.puzzles`) y analizarlo
  desde cero con este mismo método.
- Si el objetivo es la tienda Uptodown: el alcance cambia por
  completo, es una tienda de apps, no un juego.

No se proponen mejoras, agregados ni quitas en esta nota: eso lo
decide Wilson después de confirmar que el archivo es el correcto.

## 6. Lo que no se pudo determinar

- Nada de la lógica del juego de crucigramas: no estaba en el APK.
- Cómo se generan los crucigramas, las pistas, el puntaje ni los
  modos de juego: no se puede saber sin el APK correcto.
- Comportamiento en ejecución de la tienda: no se instaló ni se
  ejecutó el APK.
- Limitación de herramientas: no había `aapt`, `apktool` ni `jadx`
  en la VM, así que el manifest se parseó con un script propio de
  Python sobre el XML binario. Los datos de package, versión, SDK,
  actividades y permisos salen de ahí y del cruce con la página
  pública de Uptodown.

## 7. Notas legales

- El APK es software propietario (Uptodown, licencia propietaria).
  Se analizó solo a nivel de identificación y manifest, sin
  descompilar código ni extraer assets.
- El archivo queda solo en local, en
  `targets/crossword-puzzles/`. No se sube a GitHub: se agregó
  `*.apk` al `.gitignore` del lab.
- La reimplementación, cuando Wilson defina el objetivo, se hace
  con código propio, sin copiar código, assets, gráficos, música ni
  marcas del original.

## 8. APK correcto: Crossword Master 2.0.0 (Easybrain)

### Descarga y verificación

- Archivo: `Crossword Master.apk`, guardado en local como
  `targets/crossword-puzzles/Crossword-Master.apk` (nombre sin
  espacios para evitar problemas en scripts; el archivo original
  en Drive se llama `Crossword Master.apk`).
- Origen: Google Drive, carpeta muse.ia, fileId
  `1DbaTH-Y2pMdiXcmg4FBoKNQSRrl5oPQ6`.
- Fecha: 2026-12-11.
- Tamaño: 149.377.697 bytes (143 MB).
- SHA256:
  `a7fff9690e30241cf554e3af7ac1bb1fefd1e9e6ad8edfeaf3955e8beaa3d1c8`
- `file` lo identifica como Android package (APK).
- Manifest parseado con Python (librería estándar, script propio
  en `/tmp/parse_axml.py`): no había `aapt`, `apktool` ni `jadx`
  en la VM, igual que en el análisis anterior.

### Datos técnicos verificados (manifest)

- **Package: `com.easybrain.crossword.puzzles` — es el juego
  correcto.** En el manifest aparecen `easybrain` y `crossword`.
- Versión: `2.0.0`, versionCode `20000074`.
- minSdkVersion `26` (Android 8.0), targetSdkVersion `36`,
  compileSdkVersion `36` (codename `16`).
- Actividad principal: `com.easybrain.crossword.puzzles.SplashActivity`.
- Otra actividad propia: `com.easybrain.template.TemplateActivity`.
- Total: 133 actividades, 18 servicios, 20 receivers, 17 providers,
  468 elementos en el manifest, 3.290 entradas en el zip.
- 17 archivos dex (`classes.dex` a `classes15.dex`, más 2 dex de
  Audience Network en `assets/`).
- Aplicación: `com.easybrain.template.TemplateApplication`,
  `allowBackup` true, `hardwareAccelerated` true, `largeHeap` true.
- **Hecho en Unity**: meta-data `unityplayer.UnityActivity` true,
  `unity.splash-mode` 2, `unity.splash-enable` true. El juego en sí
  corre dentro de Unity, por eso casi no hay actividades Android
  propias: solo Splash y la plantilla de Easybrain. Las demás
  actividades son de SDKs de terceros (ver abajo).
- Google Play Games: meta-data `com.google.android.gms.games.APP_ID`
  presente. Firebase, mensajería (FCM) y analítica también presentes.

### Permisos declarados (resumen)

Internet y estado de red/Wi-Fi, vibrar, wake lock, lectura y
escritura de almacenamiento externo, facturación
(`com.android.vending.BILLING`, compras dentro de la app),
verificación de licencia, `AD_ID` y servicios de anuncios de
Google, notificaciones, recepción de mensajes de Firebase
(`c2dm.permission.RECEIVE`) y un permiso propio no exportado
(`com.easybrain.crossword.puzzles.DYNAMIC_RECEIVER_NOT_EXPORTED_PERMISSION`).
Son permisos típicos de un juego gratuito con anuncios, compras
y notificaciones, no de una tienda.

### Funciones / partes identificadas (solo nombres de componentes)

De Easybrain, a nivel de manifest:

- `SplashActivity`: pantalla de inicio del juego.
- `TemplateActivity`: actividad base de la plantilla Easybrain,
  donde corre el juego Unity.
- `CrossPromoActivity`: promoción cruzada de otros juegos de
  Easybrain.
- `ConsentActivity`: pantalla de consentimiento (privacidad/anuncios).
- `RateActivity`: pantalla para valorar el juego.
- `ModulesInitializer`: inicialización de módulos propios.
- `FcmMessagingService` y `SessionService`: notificaciones y sesión.
- `AppVisibilityReceiver`: visibilidad de la app.

El resto son SDKs de terceros, sobre todo publicidad y medición:
AdMob/Google Ads, AppLovin, ironSource/LevelPlay, Unity Ads,
Facebook Audience Network, Mintegral, Bigo, Chartboost, Vungle,
InMobi, Fyber, Smaato, Moloco, BidMachine y otros, además de
Zendesk (soporte/ayuda), Google Play Games y Firebase. Esto
confirma que es un juego gratuito con anuncios y compras, con
soporte integrado.

### Qué es el juego y de qué se trata

Crossword Master, de Easybrain (EASYBRAIN LTD), es un crucigrama
por turnos para adultos, para un solo jugador contra oponentes
virtuales. La descripción pública en Google Play dice:

- El jugador y su oponente completan juntos un crucigrama y
  compiten por el puntaje más alto.
- Estilo escandinavo: las pistas están dentro de las casillas
  (celdas azules), algunas pistas son imágenes.
- En cada turno se sacan letras de un mazo (un conjunto de cinco)
  y se colocan una por una en la cuadrícula para formar palabras
  según las pistas.
- Cada letra correcta suma 1 punto; completar una palabra suma
  puntos extra (tantos como letras tenga la palabra). Conviene
  colocar todas las letras del mazo en cada turno y formar
  palabras largas o varias palabras en un mismo movimiento.
- Botón de pista (Hint) que muestra posibles colocaciones cuando
  uno se atasca. Después de colocar las letras se confirma con
  el botón Submit.
- Los oponentes son virtuales, así que no hay que esperar el turno
  de nadie. El juego termina cuando se completan todas las palabras
  del tablero; gana quien tenga el puntaje más alto.
- Pistas de ayuda, autoguardado para retomar partidas sin perder
  el progreso, y sin límite de tiempo.
- Datos públicos (AppBrain/Google Play): unas 27 millones de
  instalaciones, valoración 4,79 sobre 5, tamaño publicado
  159,3 MB, última actualización 9 de noviembre de 2026.

### Lo que se descubrió y lo que no

- Descubierto: identidad, versión, motor (Unity), actividades
  propias, permisos, servicios de anuncios/soporte y la mecánica
  general del juego según su descripción pública. Todo eso coincide
  entre el manifest y Google Play.
- No se ejecutó el APK, no se descompiló código ni se extrajeron
  assets. No se determinó cómo se generan los crucigramas, cómo se
  eligen las palabras y pistas, ni la lógica interna de puntaje más
  allá de lo que dice la descripción pública (1 punto por letra,
  puntos extra por palabra completa). Eso queda para un análisis
  posterior, cuando Wilson defina qué quiere.
- Limitación: como el juego corre en Unity, el manifest no muestra
  las pantallas del juego (tablero, mazo, pistas). Esas pantallas
  están dentro de Unity, no como actividades Android.

### Especificación para reimplementar

Pendiente: la define Wilson con su idea, mejoras y quitas. No se
proponen mejoras, agregados ni quitas en esta nota: eso lo decide
él después de confirmar que este sí es el juego que quería.

### Notas legales (APK correcto)

- El APK es software propietario (Easybrain, licencia propietaria).
  Se analizó solo a nivel de identificación y manifest, sin
  descompilar código ni extraer assets.
- El archivo queda solo en local, en
  `targets/crossword-puzzles/`. No se sube a GitHub: `*.apk` está
  en el `.gitignore` del lab.
- La reimplementación, cuando Wilson defina su idea, se hace con
  código propio, sin copiar código, assets, gráficos, música ni
  marcas del original.

Fuentes públicas consultadas para esta sección:

- Google Play, Crossword Master - Word Puzzle, Easybrain,
  `com.easybrain.crossword.puzzles`
  (https://play.google.com/store/apps/details?id=com.easybrain.crossword.puzzles)
- AppBrain, Crossword Master - Word Puzzle
  (https://Www.appbrain.com/app/crossword-master-word-puzzle/com.easybrain.crossword.puzzles)

## 9. Análisis REA de la estructura del APK (2026-12-12)

Hecho por el subagente de ingeniería inversa, a pedido de Wilson:
ver cómo está estructurado el juego por dentro, sin copiar su
código ni sus assets. Herramientas: `unzip`/`zipfile` (listado del
APK), `strings` sobre `global-metadata.dat` (IL2CPP) y sobre los
bundles de nivel, y REA CLI (`npx rea-agents doctor`).

### Qué es el APK por dentro

- Unity 2022.3.62f2 con IL2CPP. El código C# no está como `.dll`
  legible: está compilado a nativo y sus nombres de clases y métodos
  quedan en `assets/bin/Data/Managed/Metadata/global-metadata.dat`
  (11,7 MB). Por eso el manifest de Android no muestra las pantallas
  del juego: tablero, mazo y pistas viven dentro de Unity.
- REA CLI (`rea@7.1.0`) funciona, pero `doctor` dice
  `healthy: false`: ningún proveedor de análisis profundo está
  configurado (sin Ghidra, IDA, JADX ni Kuna en la VM). Por eso el
  análisis se hizo por listado de archivos y por nombres de
  clases/métodos en los metadatos, no por descompilación. No se
  ejecutó el APK ni se extrajeron assets.

### Los niveles NO se generan: vienen prearmados

- El APK trae 270 archivos de nivel en
  `assets/BuiltInData/Android/Levels/<idioma>/cmcs_level_<id>_<fecha>.bytes`
  (20 por idioma: en-US, en-GB, de-DE, es-ES, es-MX-LATAM, fr-FR,
  it-IT, ja-JP, pl-PL, pt-BR, ru-RU, más 25 del tutorial y
  segmentos easy/hard y 7x7).
- Cada archivo es un bundle UnityFS (`UnityFS`, Unity 2022.3.62f2,
  con GUID `CAB-…`), no un JSON. Contiene la rejilla del nivel
  (claves de celda `e00`, `e01`, …) y los tipos `RLevel` / `Cell2`
  con `width` / `height`.
- Además hay catálogos remotos: el juego descarga niveles de
  `https://s3-ca-cmcs.easybrain.com/100495/v1/`.
- Conclusión para nuestro juego: el original no genera el tablero
  con un algoritmo en el momento; elige un nivel prearmado de un
  catálogo y lo muestra. Nosotros generamos el tablero en el
  dispositivo (más simple para el MVP), pero con las mismas reglas
  de estructura que se ven acá abajo.

### Estructura de un nivel (nombres de clases/métodos, sin código)

- Espacio de nombres `Crossword.Cmcs`: `CmcsContentLevels`,
  `CmcsCachedLevelsMeta`, `CmcsLevelsDataLoader`,
  `CmcsLevelsDataProvider`, `BuiltInLevelsConfig`,
  `LevelBundleHandle`, `EmbeddedLevelDescriptor`,
  `SequentialLevelDistribution`, `RotationLevelDistribution`.
- El nivel tiene `Level`, `LevelId`, `levelSize`, `cellData` y
  `letter`. Se accede a las palabras con `TryGetWord` y a la
  primera letra con `GetFirstLetterPosition`.
- Las pistas son un mapa palabra -> pista: `BuildClueWordMap`,
  `_wordClueMap`, `CountClues`, `TryGetClueType`,
  `GetClueTypeForWord`. El tipo de pista es un enum `ClueType`
  con valores `ClueVideo`, `ClueOdd` y `ClueConnection`.
  Cada palabra tiene UNA sola pista, de UN solo tipo.
- La vista de la rejilla usa `GridCellView` con
  `GridCellBordersPool`, `TextHintObjectsPool` e
  `ICellHintAnimator` / `DefaultCellHintAnimator`
  (`AppearAsHint`, `HideHintVisual`). O sea: las pistas se
  muestran como objetos dentro de las casillas de la rejilla,
  no en un panel aparte.
- El mazo se rellena de forma pseudoaleatoria con las letras que
  faltan: `PseudorandomRefillEasyLettersProvider` y
  `PseudorandomRefillHardLettersProvider`.
- El oponente no juega en vivo: sus jugadas vienen precalculadas
  y se reproducen con animación (`OpponentMove`,
  `ExtractOpponentMoves`, `SubmitOpponentMoveCommand`,
  `OpponentMoveAnimationCommand`, `WaitForOpponent`).

### Cómo se traduce a nuestro juego

- Una pista por palabra, con un solo tipo (en nuestro caso:
  sprite solo, sin nombre, o texto corto de tipo). La misma
  pista se muestra en la casilla del tablero y en el panel de la
  palabra seleccionada: una sola fuente de verdad.
- La casilla de pista nunca contiene la respuesta (nombre/Nº).
  El nombre solo se revela al completar la palabra.
- Cada tramo de letras del tablero es una palabra con su pista;
  las pistas no se solapan (una casilla de pista, como mucho,
  una pista horizontal y una vertical).
- El tablero dibuja casillas de letra, casillas de pista y
  casillas bloqueadas (azul, sin contenido), como en la
  referencia. Medido en 200 partidas, el llenado mediano de
  letras+pistas es 0,56: con nombres largos no se puede llenar
  el rectángulo al 100%, ni en el original (su fila superior y
  varios huecos son celdas bloqueadas vacías).
- El generador nuestro corrige además un bug del MVP anterior:
  el cruce de palabras tenía las coordenadas al revés, por eso
  salían tableros ralos con pocos cruces.

## 10. Niveles del original: cómo se llenan (2026-12-12)

Análisis profundo de los paquetes de niveles, documentado aparte en
[notes/niveles-original-llenado.md](niveles-original-llenado.md).
Resumen de lo medido en los 40 niveles en español (20 es-ES + 20
es-MX-LATAM, muestra completa):

- Formato entendido: bundle UnityFS con `LevelBundle` (tamaño) y
  `LevelBundleData` (lista de celdas en orden fila por fila, más
  `PrefilledVariants`). 4 tipos de celda: letra, pista de texto,
  pista de icono y pista doble (dos pistas en una casilla: una para
  la derecha y otra para abajo). `Dir` es la orientación de la
  palabra: 1 = horizontal, 2 = vertical.
- Tamaños: 7x7 (4), **7x9 (30)**, 8x10 (6). El dominante es 7x9, no
  10x10.
- Palabras por nivel: 19-31, media 24,3. Largo medio de palabra:
  **3,55 letras**; el 71,6% tiene 4 o menos. Palabras de 1 letra:
  media 3,5 por nivel.
- Diccionario rico en cortas: 127 palabras distintas de 2 letras,
  129 de 3 y 142 de 4 en solo 40 niveles. Ahí está la diferencia con
  nosotros: nuestro vocabulario Pokémon casi no tiene palabras de
  3-4 letras.
- Fila 0: 100% pistas. Columna 0: solo 1 pista (la esquina (0,0),
  pista del primer vertical); el resto son letras. Última columna:
  casi toda pistas, y son las pistas de las horizontales de la fila
  siguiente. Pistas interiores: media 6 por nivel (unas 4,25
  dobles). Cada palabra tiene exactamente una pista (0 sin pista en
  40 niveles).
- Cada celda de letra pertenece a exactamente 2 palabras (1724 de
  1724): tablero entrecruzado al 100%. Una sola celda vacía por
  nivel, siempre la esquina inferior derecha.
- El primer vertical mide alto-1 (6/8/9) y lo cruzan 6/8/9
  horizontales; se puede resolver porque las que lo cruzan son
  cortas y el diccionario corto es enorme.
- El 12% de las pistas de texto son patrones parciales con guiones
  bajos que revelan algunas letras.
- Pregunta abierta: `PrefilledVariants` cubre el 92,8% de las celdas
  de letra, pero las capturas del juego en vivo muestran muchas
  menos letras dadas al inicio; no copiar ese 93% sin resolverlo.
- Discrepancia: en los datos guardados el borde horizontal está en
  la última columna; en las capturas está en la primera. La
  estructura (un borde vertical + un borde horizontal + dobles) es
  la misma.

Conclusión: el original NO genera en runtime; los niveles vienen
pre-construidos y el problema de llenado se resuelve offline, con
tableros chicos (7x9), palabras cortas (media 3,55) y un diccionario
enorme de palabras comunes de 2-4 letras. Lo que debemos copiar
estructuralmente (lista completa en la nota enlazada): generar
plantillas offline y embarcar solo las que llenan 20/20, tamaño
principal 7x9, trozos en el tablero de 3-5 letras (nuestra
"cortada" es el equivalente de su diccionario corto), 3-4 palabras
de 1 letra por tablero, todo entrecruzado, y dificultad por cantidad
de pistas/ayudas, no por tamaño.
