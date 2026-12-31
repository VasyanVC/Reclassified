# Guía del jugador

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Selecciona un idioma</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/PLAYER.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/PLAYER.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/PLAYER.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/PLAYER.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="PLAYER.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/PLAYER.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/PLAYER.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/PLAYER.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primeros-pasos"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Todas las guías</a> › <a href="README.md#ajustes-del-jugador">🎛️ Ajustes del jugador</a></sub></p>

**La versión 0.0.2 está en desarrollo. La última versión disponible para Windows x64 es la 0.0.1.**<br>
🛠️ [Código fuente y compilación](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Temas relacionados del lanzador</strong></summary>

Abre la sección de información del lanzador y elige una categoría o usa los enlaces para leer los mismos temas aquí.

- 🎮 **<a href="../../../docs/guide/es.md#04-ajustes-del-juego-en-pc">04 Ajustes del juego en PC</a>** — <a href="../../../docs/guide/es.md#ajustes-del-juego-en-pc">Ajustes del juego en PC</a> · <a href="../../../docs/guide/es.md#teclado-ratón-e-indicaciones-en-pantalla">Teclado, ratón e indicaciones en pantalla</a> · <a href="../../../docs/guide/es.md#mando-palancas-movimiento-y-vibración">Mando, palancas, movimiento y vibración</a> · <a href="../../../docs/guide/es.md#editor-del-hud-favoritos-y-preajustes">Editor del HUD, favoritos y preajustes</a>
- 🎛️ **<a href="../../../docs/guide/es.md#05-interfaz-y-ajustes-en-el-juego">05 Interfaz y ajustes en el juego</a>** — <a href="../../../docs/guide/es.md#abrir-la-superposición-y-cambiar-su-tamaño">Abrir la superposición y cambiar su tamaño</a>

</details>

<sub>Estos ajustes corresponden a la versión para <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. [Consulta las plataformas disponibles](Installation.md#plataformas) o [busca un ajuste por palabra clave](Settings.csv).</sub>

[Superposición](#superposición-durante-la-partida) · [Gráficos](#gráficos-y-rendimiento) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](#amd-fsr) · [HUD](#editor-del-hud) · [Sonido](#sonido-y-sincronización) · [Música del menú](#música-del-menú) · [Controles](#controles) · [Perfiles y trofeos](Profiles.md)

| Objetivo | ¿Dónde ir? |
| --- | --- |
| 🎛️ Ajustes iniciales | El juego se inicia a pantalla completa con sincronización vertical, un límite de 60 FPS, un campo de visión de 90° y una escala de renderizado de 2×. Los cuatro niveles de volumen están al 100 %. El dispositivo de entrada se selecciona automáticamente. La escala de los subtítulos del HUD es del 65 %.<br>[Inicio y personalización](Installation.md#inicio-y-personalización) |
| 🎛️ Cambiar el atajo de la superposición | **Controles → Botón para mostrar u ocultar la superposición → Abrir / cerrar** · [Comprobar la asignación](#si-el-atajo-deja-de-funcionar) |
| 📈 Mostrar los tiempos por fotograma | **Gráficos → Supervisión** en el lanzador o Pantalla → Supervisión en la superposición · Selecciona Ritmo de fotogramas. |
| 🖥️ Comparar dos preajustes de imagen | **Gráficos** · Elige una escena y arrastra el separador. Amplía la imagen para comparar el mismo detalle a ambos lados. |
| 🧩 Mover un elemento del HUD | [Editor del HUD](#editor-del-hud) · Elige el modo y la escena antes de cambiar el diseño. |
| ⌨️ Navegar por el menú de inicio | Usa Arriba o Abajo para elegir una opción del menú. Al pasar el puntero sobre tu perfil se abre el panel de la cuenta. El botón de confirmación del mando sigue abriendo la opción seleccionada. Para navegar por el panel, mueve el foco a su interior. |
| 🌐 Cambiar el idioma del lanzador | Abre el menú del perfil en la pantalla de inicio. Elige un idioma o pulsa la flecha para ver los ocho. La elección se guarda en el perfil activo. [Cambia el idioma del juego por separado](Editions.md#qué-ajuste-de-idioma-debo-cambiar). |

## Buscar en la guía del lanzador

Abre Información en la pantalla de inicio. La guía contiene 88 temas de ayuda y 25 avisos sobre componentes. [Consúltalos en el orden del lanzador](Information.md). Puedes buscar en ellos sin conexión. Para abrir un enlace a un sitio web necesitas internet.

🔎 [Pantalla](#pantalla-frecuencia-de-fotogramas-y-campo-de-visión) · [Sonido](#audio-muestras-y-sincronización) · [Controles](#controles) · [¿No puedes jugar?](../SUPPORT.md#por-qué-está-bloqueado-el-botón-jugar)

| Para… | En el cuadro de búsqueda |
| --- | --- |
| Buscar un ajuste | Escribe unas palabras del título o la descripción. Los resultados incluyen todas las palabras en cualquier orden. En la interfaz en inglés, prueba con `audio delay`. |
| Revisar varias coincidencias | Pulsa <kbd>Enter</kbd> para ir al siguiente resultado o <kbd>Shift</kbd> + <kbd>Enter</kbd> para volver al anterior. También puedes usar las flechas de la pantalla. Al llegar a un extremo de la lista, pasas al otro. |
| Volver a los temas que abriste | Borra la búsqueda o elige Índice. La guía vuelve a abrir las secciones que tenías abiertas antes de buscar. |

La búsqueda usa el idioma seleccionado en el lanzador. Los [textos de las licencias](Notices.md) conservan sus idiomas originales. Si un término traducido no da resultados en un aviso, prueba con el nombre del componente, por ejemplo, `zlib`.

## Ajustes del juego

### Superposición durante la partida

**La superposición no pausa el juego.** Si es necesario, pausa la partida antes de abrirla. Arrastra el borde derecho para ajustar el ancho del panel entre el 70% y el 140%. Haz doble clic en ese borde para volver al 100%. El HUD conserva su propia escala.

**Controles → Botón para mostrar u ocultar la superposición → Abrir / cerrar**

Elige una tecla o un botón del mando para abrir y cerrar la superposición. Cada perfil guarda por separado las asignaciones del teclado, del mando estándar y del mando personalizado.

Los botones del ratón, la rueda y los ejes de las palancas no permiten abrirla ni cerrarla. Los cambios de la superposición se guardan al instante en el perfil activo. En el lanzador, pulsa Guardar para conservar los ajustes normales o Cancelar para revertir los cambios pendientes.

| Controles de la superposición | Juego 1.00 | Juego 1.02 |
| --- | :---: | :---: |
| Pantalla y salida de audio, color, volumen general y retardo de audio | ✓ | ✓ |
| Campo de visión y niveles de audio individuales | — | ✓ |

Elige la GPU de renderizado en el lanzador antes de iniciar el juego.

| Vista de supervisión | Cuándo utilizarlo |
| --- | --- |
| FPS | Mantén visible un contador pequeño durante la partida. |
| Compacto | Comprueba la fluidez sin tapar gran parte del HUD. |
| Ritmo de fotogramas | Busca picos cuando notes que el movimiento es irregular. |
| Sistema | Compara el uso de recursos al cambiar los ajustes gráficos. |
| Detallado | Examina a la vez los tiempos y el rendimiento en una escena que puedas repetir. |

Selecciona Desactivado para ocultar el indicador. La posición y la escala del panel se guardan en el perfil.

### Gráficos y rendimiento

| Si cambias… | Mantén fijo | Observa… |
| --- | --- | --- |
| 🖥️ Tamaño de la ventana | Escala de renderizado | Menús recortados o cambios de posición del HUD respecto a los bordes |
| 🔍 Resolución de renderizado | Tamaño de ventana y posición de cámara | Detalle de la escena 3D y variación del tiempo por fotograma |
| 🎛️ Ancho de la superposición | Tamaño de ventana y escala de renderizado | Saltos de línea en el texto de la superposición |

En un [informe de gráficos](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml), indica tanto el tamaño de salida en píxeles como la escala de renderizado. Las dimensiones de una captura por sí solas no revelan la resolución interna de renderizado.

[Comprobar una escena borrosa o un HUD recortado](../SUPPORT.md#comprobaciones-visuales) · [Comparar dos pruebas](Comparison.md#comparar-dos-pruebas)

Ajusta los [preajustes de color](#preajustes-de-color) en Pantalla. Usa Gráficos para comparar la calidad de renderizado y supervisar los tiempos por fotograma.

Ajusta el tamaño del indicador de rendimiento al 75–150%. Este ajuste es independiente del ancho de la superposición. Para comparar los tiempos por fotograma, repite dos veces un recorrido tras preparar los shaders, con el mismo modo de energía y el mismo ajuste de VSync. Baja un nivel la resolución de renderizado y repite la prueba antes de modificar el suavizado de bordes.

Toma una escena como referencia. Fija primero la frecuencia de fotogramas objetivo y el modo de ventana. Cambia de uno en uno la resolución, el filtrado y el suavizado de bordes. A 30 FPS hay unos 33,3 ms para cada fotograma. A 60 FPS hay unos 16,7 ms. El lanzador muestra cifras de ejemplo para que puedas colocar el indicador. Mide el rendimiento real en una misión.

**Gráficos** ofrece cinco preajustes de calidad y la opción Personalizado. El contorno y el título indican el preajuste activo. Elige una escena y dos opciones sobre la imagen. Amplía la vista a 2× o 4× y arrastra el separador sobre el mismo detalle. La vista previa no modifica los ajustes activos. Guarda los que quieras usar en la partida.

| Ajuste | Qué buscar |
| --- | --- |
| Dispositivo de renderizado | El modo automático da prioridad a la GPU de mayor rendimiento. También puedes elegir la GPU integrada o dedicada. Si <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SwiftShader está disponible, úsalo para diagnosticar el renderizado por CPU. El monitor se elige por separado en «Pantalla». |
| Sombras | **Mínimo** y Bajo usan mapas de sombras de 1024 × 1024. Bajo suaviza los bordes. Medio usa 2048 × 2048 y Máximo, 3072 × 3072. |
| Texturas y modelos | La versión 1.02 añade cinco niveles de detalle para cada uno. Estos ajustes no están disponibles en la versión 1.00. |
| Filtrado anisotrópico | Compara zonas lejanas del suelo con el mismo ángulo de cámara. El filtrado llega hasta 16× y se puede ajustar independientemente de <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA y <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS | Con <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR desactivado, compara los niveles 1–4 de <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA en los bordes finos. Si aparecen contornos brillantes, reduce la nitidez <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. Ponla a cero para desactivarla. |

**Una comparación práctica.** Elige una escena guardada con rincones oscuros y un cielo luminoso. Mueve el separador mientras ajustas la gamma, las sombras y las luces. Después, examina los bordes finos con <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA y aumenta la nitidez solo si hace falta. Comprueba el movimiento en una misión con VSync y la vista de tiempos por fotograma. La vista previa sirve para evaluar el color y la composición. El panel de la partida muestra los tiempos reales.

### Preajustes de color

En Pantalla, usa Original como referencia. Cada perfil puede guardar hasta cinco preajustes con nombre. Los nombres se conservan tal como los escribiste al cambiar el idioma del lanzador. Cada nombre puede ocupar hasta 64 bytes en UTF-8. Las letras con tilde y otros caracteres ocupan más de un byte.

| Para… | Elige… |
| --- | --- |
| Conservar un preajuste nuevo o los cambios en uno existente | **Guardar** en la barra de herramientas o en el [cuadro de salida](#guardar-cancelar-y-restablecer). |
| Deshacer un cambio de nombre sin perder el ajuste de tono anterior | Pulsa **Deshacer** una vez. Si vuelves a pulsar Deshacer, también se revierte el ajuste de tono. |
| Salir sin guardar un preajuste nuevo | **Cancelar** en el cuadro de salida. El espacio que ocupaba únicamente el preajuste descartado vuelve a estar disponible. |
| Restaurar los ajustes de pantalla predeterminados | **Restablecer** en la barra de herramientas. Los preajustes guardados siguen disponibles. |

Si el lanzador no puede deshacer un cambio, comprueba el perfil activo y vuelve a abrir Pantalla antes de editar de nuevo. Compara el nombre y los colores guardados con los esperados. Una modificación posterior podría haber cambiado el mismo preajuste.

### AMD FSR

**Gráficos → <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR** está desactivado inicialmente. Al activarlo se selecciona Native AA. Elige [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6](https://gpuopen.com/fidelityfx-super-resolution-3/) o [FSR 2.3.4](https://gpuopen.com/fidelityfx-superresolution-2/). Ambos usan fotogramas anteriores para reconstruir la imagen. Esta versión no genera fotogramas intermedios.

| Modo | Proporción aproximada de píxeles de la escena que se renderizan antes de la reconstrucción |
| --- | ---: |
| Native AA | 100% |
| Calidad | 44% |
| Equilibrado | 35% |
| Rendimiento | 25% |

El tamaño de salida no cambia. Estos porcentajes se refieren al número de píxeles. Los tiempos por fotograma dependen de la escena, la CPU y la GPU. Si los objetos en movimiento dejan estelas, prueba Calidad o Native AA, o desactiva <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.

- Para ajustar <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA y <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS por separado, desactiva <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR. El filtrado anisotrópico está disponible en ambos casos. Cambiar de preajuste gráfico conserva los ajustes de <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.
- Si el lanzador pide una versión de <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR, elige una aunque el efecto esté desactivado. Guarda y comprueba que los shaders estén listos.
- Tras cambiar el monitor o el dispositivo de renderizado, comprueba el estado de los shaders y repite la preparación solo si se solicita. Cambiar únicamente la salida de audio no requiere preparar los shaders.

[Comprobar un problema gráfico](../SUPPORT.md#comprobaciones-visuales) · [Avisos sobre los componentes](Notices.md#interfaz-audio-entrada-y-renderizado)

### Editor del HUD

Elige Operaciones, Contrarreloj o Enemigos y selecciona una escena. Arrastra un elemento en la vista previa y usa la cuadrícula para ajustar su posición. Compara ambos diseños antes de guardar un preajuste. Cambiar la vista previa no desbloquea ninguna misión.

La estrella añade un favorito. El ojo controla la visibilidad. Aunque una indicación esté activada, solo aparece cuando ocurre el evento correspondiente en la partida. Deja espacio para textos más largos e iconos de controles al cambiar de idioma o dispositivo. El lanzador traduce los nombres de los preajustes integrados y conserva los de tus preajustes del HUD tal como los escribiste.

### Sonido y sincronización

Usa el volumen general para toda la mezcla. Ajusta por separado los diálogos, los efectos y la música. En los perfiles nuevos, el volumen general empieza al 100%. En los existentes se conserva el valor guardado. Si solo una escena suena distinta, comprueba si es un vídeo con una pista de audio premezclada.

El lanzador reproduce una muestra de voz en ruso si la interfaz está en ruso y en inglés para los otros siete idiomas. El juego usa los diálogos disponibles para tu edición y el idioma seleccionado.

#### Música del menú

La pantalla de inicio tiene un reproductor independiente para Black Standard, de <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC. Su volumen no depende del ajuste de música del juego. Si el reproductor desaparece, vuelve a la pantalla de inicio, cierra el menú del perfil y amplía la ventana. La reproducción puede continuar aunque los controles estén ocultos.

| Control | Acción |
| --- | --- |
| Disco | Pausa o reanuda la reproducción. Si falla la carga, vuelve a pulsar el disco para reintentar desde la última posición. |
| Forma de onda | Haz clic o arrastra para desplazarte por la pista. En una pantalla táctil, arrastra con un dedo y levántalo para terminar. Un segundo toque no debería mover la vista previa. |
| Teclado o mando | Desde el botón del disco, pulsa <kbd>Tab</kbd> para enfocar la forma de onda. Usa ← o → para retroceder o avanzar un segundo por pulsación. Con un mando, enfoca la forma de onda y pulsa Confirmar. Usa la izquierda o la derecha de la cruceta para desplazarte y pulsa Confirmar o Atrás para terminar. |
| Altavoz | Silencia o reactiva el sonido. La pista sigue avanzando aunque el sonido esté desactivado. |
| Volumen | Arrastra el deslizador o gira la rueda del ratón sobre el control. |

La música del menú se atenúa hasta apagarse al abrir Sonido, minimizar el lanzador o iniciar el juego. Si el lanzador no se oye pero la misión sí, comprueba primero el reproductor y el mezclador de volumen de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Si hay problemas con los diálogos o los vídeos, consulta [Sonido y vídeos](../SUPPORT.md#sonido-y-vídeos).

#### Corrección del retardo de audio

Usa Sonido → Corrección del retardo de audio para un desfase constante. El lanzador permite ajustar de −100 a +100 ms en pasos de 1 ms. Con 0 ms el juego sigue ajustando la sincronización de forma automática.

| Qué observas | Qué probar |
| --- | --- |
| Oyes el sonido antes de ver el movimiento correspondiente | Aumenta el valor para retrasar el sonido. |
| Ves el movimiento antes de oír el sonido | Reduce el valor para acortar el retardo añadido. |
| El desfase aumenta o el sonido se entrecorta | Mantén el valor y [comprueba si el desfase aumenta o hay cortes](../SUPPORT.md#sonido-y-vídeos). |

Anota el valor original. Haz un pequeño cambio, pulsa Guardar en el lanzador y repite el mismo momento con la misma salida. Si no mejora, restaura el valor original. Vuelve a comprobarlo al alternar entre altavoces y auriculares.

[Comprobar el sonido y la sincronización](../SUPPORT.md#sonido-y-vídeos) · [Informar de un problema de reproducción](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

## Controles

[Comprobar la detección, las asignaciones y las indicaciones](../SUPPORT.md#comprobaciones-de-los-dispositivos-de-entrada) · [Entradas duplicadas o cambios en las indicaciones](../SUPPORT.md#entradas-duplicadas-y-cambios-en-las-indicaciones-en-pantalla) · [Qué se probó](#controles-en-la-versión-001)

| Entrada | Comportamiento |
| --- | --- |
| Teclado y ratón | Asigna acciones a teclas, botones del ratón o al giro de la rueda. Ambos sentidos de giro comparten una asignación. El clic central es una entrada independiente. |
| Mando | Elige los símbolos de <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box o <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console. Comprueba qué dispositivo se ha detectado antes de ajustar las palancas o la vibración. |
| Auto | Las indicaciones se adaptan al dispositivo activo. Los movimientos del teclado y del mando no se suman. |

Los nombres de las distribuciones describen las indicaciones en pantalla. No añaden sensores ni vibración a un dispositivo. Para omitir una secuencia, mantén pulsado el botón indicado hasta que se llene el anillo. Si lo sueltas antes, se cancela la cuenta atrás.

## Controles en la versión 0.0.1

| Entrada | Comportamiento observado |
| --- | --- |
| Teclado y ratón | Se usaron durante la sesión de la Operación 1 |
| <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Detectado en una prueba en <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. [Comprobar un problema con los controles](../SUPPORT.md#comprobaciones-del-mando) |

> ✅ **Verificado por el desarrollador** · La vibración funcionó en los mandos que probó el desarrollador. La vibración puede variar según el fabricante, el modelo y la revisión del mando, el controlador y el tipo de conexión.

<details><summary>¿Qué funciones de <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense se probaron?</summary>

En una prueba en modo de ventana el 12 de diciembre de 2026, <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL indicó que el mando <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense conectado admitía panel táctil, giroscopio y vibración. El juego usó eventos programados en modo de mando.

| Señal | Pruebas | Qué quedó sin verificar en esta prueba |
| --- | --- | --- |
| Conexión | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows identificó un <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense Wireless Controller | El nombre por sí solo no permite distinguir entre USB y <picture><img src="../../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth |
| Vibración | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL aceptó diez comandos de salida | Qué sintió el jugador, con qué intensidad y en qué momento |
| Sensores | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL detectó un giroscopio y un panel táctil | Precisión del movimiento y gestos táctiles durante la partida |

Para facilitar el seguimiento, indica la conexión que usaste y la respuesta que observaste. [Revisa los informes existentes](../SUPPORT.md#comprobaciones-del-mando).

</details>

Estos controles corresponden a la versión y pueden cambiar. El resultado de la prueba del mando no demuestra que todas las funciones sean equivalentes.

## Perfiles y audio

Se usó un perfil local independiente. Se modificaron el campo de visión, el volumen y los ajustes de pantalla en el juego y se verificaron en el lanzador. Después se comprobaron los nuevos valores del lanzador tras reiniciar. Se usaron grabaciones para comprobar por separado la música del menú, los efectos y los diálogos.

## Si el atajo deja de funcionar

1. Comprueba el avatar y el nombre del perfil activo en el lanzador.
2. En Controles, elige la tecla o el botón del mando que abre y cierra la superposición.
3. Inicia el juego y comprueba la indicación del atajo. Desaparece automáticamente. Si el contador de FPS está visible, puede seguir en pantalla después.
4. Si la indicación parece incorrecta, compara la distribución de botones seleccionada con el dispositivo detectado. La distribución cambia los símbolos y la asignación cambia el control utilizado.

## Guía de consulta del lanzador

<details open><summary><strong>🎛️ Uso de la superposición en una misión</strong></summary>

#### Abrir la superposición y cambiar su tamaño

<p>Al iniciar el juego, busca la indicación de la superposición. Muestra la tecla o el botón asignado al dispositivo activo. Púlsalo para abrirla y vuelve a pulsarlo para cerrarla. Las cinco pestañas son Trofeos, Pantalla, Audio, Controles y Trucos.</p>

<p>La partida continúa mientras el panel está abierto. Si lo necesitas, pausa el juego primero. En la cabecera verás tu avatar, apodo, idioma y dispositivo de entrada activo.</p>

<p>Arrastra el borde derecho para ajustar la escala del panel entre el 70 % y el 140 %. Haz doble clic en ese borde para volver al 100 %. El tamaño del HUD no cambia.</p>

<p>En ventana y Pantalla completa cambian el modo de pantalla. Salir del juego pide confirmación. Puedes perder el progreso sin guardar. Usa la rueda del ratón sobre el contenido de una pestaña para desplazarte. Pulsa un título con flecha para desplegarlo o contraerlo. Prueba Pantalla → Supervisión.</p>

#### Pantalla, audio y supervisión durante la partida

<p>Los cambios de la superposición se aplican al instante y se guardan en el perfil activo. Al salir, abre ese perfil en el lanzador. No hace falta guardarlos por separado.</p>

<p>Usa Pantalla en la superposición para la calibración y la supervisión. En la versión 1.02 también puedes ajustar ahí el campo de visión. En el lanzador, Supervisión está en Gráficos. Elige la GPU de renderizado en el lanzador antes de iniciar el juego.</p>

<p>En la superposición, Audio controla la salida, el volumen general y el retardo. La versión 1.02 añade niveles para cada canal. En el lanzador, abre Sonido y pulsa el altavoz para probar un canal. Restablecer solo afecta a ese ajuste. El volumen general predeterminado es del 100%. Si no se oyen bien las voces, baja primero la música o los efectos.</p>

<p><strong>¿Has conectado un monitor o unos auriculares durante la partida?</strong> Abre Pantalla o Audio y pulsa las flechas circulares junto a la lista de dispositivos. Pasa el puntero sobre una fila para ver el nombre completo y luego selecciona el dispositivo. La elección se guarda en el perfil con el que iniciaste el juego.</p>

#### Comprobar los cambios durante la partida

<p>Busca un lugar seguro. El juego continúa mientras el panel está abierto. Cambia un solo valor, cierra el panel con el control asignado y compara el resultado en la misma escena.</p>

<p>Para probar el sonido, elige una escena con diálogos y música. Comprueba el volumen general antes de ajustar cada canal. Compara los detalles en las sombras y las zonas iluminadas sin cambiar el campo de visión.</p>

<p>Vuelve al mismo perfil del lanzador. Si los valores no coinciden, comprueba si guardaste los cambios en el menú y si al restaurar una copia de seguridad recuperaste los ajustes anteriores.</p>

#### Guardar, cancelar y restablecer

<p>En la barra de herramientas del lanzador, «Deshacer» revierte el último cambio y «Restablecer» recupera los valores predeterminados de la sección. Para restablecer un solo valor, usa el icono que aparece a su lado, si lo hay.</p>

<p>El cuadro «¿Guardar cambios?» no tiene límite de tiempo. Elige Guardar para conservar los cambios o Cancelar para recuperar los ajustes anteriores y salir de la página. Pulsa <kbd>Esc</kbd> o usa Atrás en el mando para quedarte en la página. Si estabas escribiendo en un campo numérico, el foco vuelve a ese campo para que puedas seguir editándolo.</p>

<p>En Trucos, distingue entre activar efectos y modificar el progreso. Antes de cambiar un registro, comprueba el perfil activo y espera a que se habilite el botón de confirmación. Exporta el perfil antes de experimentar.</p>
</details>

<details open><summary><strong>🖥️ Pantalla, gráficos y tiempos por fotograma</strong></summary>

#### Pantalla, frecuencia de fotogramas y campo de visión

<p><strong>Ventana del juego.</strong> Pantalla completa cambia el modo de presentación. Auto sigue la pantalla principal de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows durante la partida. Elige una pantalla por su nombre para seguir usándola. La lista muestra la relación de aspecto, la resolución y la frecuencia de actualización. Los Hz indican cuántas veces se actualiza el monitor por segundo y los fps cuántos fotogramas genera el juego por segundo. Un monitor de 144 Hz no aumenta automáticamente un límite de 60 fps.</p>

<p><strong>Frecuencia de fotogramas y sincronización.</strong> El objetivo original era de 30 fps. A 60 fps, el sistema debe preparar los fotogramas con más frecuencia. La sincronización vertical coordina la presentación de los fotogramas con la frecuencia de actualización de la pantalla y puede afectar a la latencia de entrada.</p>

<p><strong>Campo de visión.</strong> Compara el ángulo de visión original y el elegido en la misma escena. Al ampliar el campo de visión verás más elementos del entorno y el objeto central parecerá más pequeño. Comprueba el resultado en interiores y exteriores.</p>

<p><strong>Calibración.</strong> Elige un fotograma con sombras y luces. Mueve la línea divisoria para ver dónde se pierden detalles. La vista previa te ayuda a ajustar la imagen, pero no mide las características de tu pantalla.</p>

#### Gráficos, filtrado y nitidez

<p>Elige el <a href="#gráficos-y-rendimiento">dispositivo de renderizado y el preajuste de calidad</a> por separado de la pantalla. Empieza con Auto. La versión 1.02 añade cinco niveles de detalle para texturas y otros cinco para modelos. Para la reconstrucción temporal, consulta <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR</a>.</p>

<p><strong>Resolución interna.</strong> El juego renderiza la escena a la resolución seleccionada y muestra el resultado en la ventana. Aumentar la resolución puede mejorar los detalles finos y aumentar la carga de la GPU. Si cambias la escala, quizá debas volver a preparar los shaders.</p>

<p><strong>Filtrado y suavizado de bordes.</strong> Para evaluar el filtrado anisotrópico, fíjate en las texturas del suelo a lo lejos. El nivel de <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> determina cómo se suavizan los bordes de alto contraste en la imagen renderizada. Observa las líneas finas y las diagonales. El nivel de <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA no multiplica la resolución.</p>

<p><a href="https://gpuopen.com/fidelityfx-cas/"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX</a> (Nitidez). El filtro usa el algoritmo de nitidez adaptativa al contraste (<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS). Compara las dos mitades de un mismo fotograma. Si aparecen halos brillantes o ruido, reduce el valor. Aumentar la nitidez acentúa los bordes existentes, pero no recupera detalles que falten en las texturas.</p>

<p>Puedes desactivar el filtrado o ajustarlo a 2×, 4×, 8× o 16×. Con <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> desactivado, elige un nivel de <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA entre 1 y 4 o desactívalo. Una nitidez del 0% desactiva <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. La calidad de las sombras se ajusta por separado.</p>

#### Elegir la configuración de la imagen

<p><strong>Orden sugerido.</strong> Comprueba primero los ajustes de la ventana y el objetivo de FPS. Mide el tiempo por fotograma en una misma escena. Ajusta por separado la resolución interna, el filtrado y <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a>. Deja la nitidez para el final. Así distinguirás los cambios en el nivel de detalle de los cambios en el contraste de los bordes.</p>

<p><strong>Cómo funciona <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA.</strong> El algoritmo detecta los bordes por las diferencias de luminancia y usa los bordes cercanos y tablas de consulta para calcular los pesos de mezcla. La última pasada combina los píxeles vecinos según esos pesos. Aplicar después demasiada nitidez puede volver a resaltar los bordes.</p>

<p><strong>Límites de comparación.</strong> La vista previa te permite examinar una imagen fija. Inicia un nivel para evaluar el movimiento, la latencia y las caídas de rendimiento ocasionales. Las cifras de la vista previa son ejemplos, no mediciones de tu PC.</p>

#### Supervisión e interpretación de métricas

<p><strong>Elegir una vista.</strong> Usa «Solo FPS» para mantener el contador visible. La vista compacta también muestra la regularidad de los fotogramas. Las vistas del sistema y de detalle permiten comparar la carga y los tiempos de procesamiento. El gráfico «Ritmo de fotogramas» muestra cómo varía el tiempo por fotograma.</p>

<p><strong>Interpretación de los valores.</strong> A 60 FPS estables, cada fotograma dura unos 16,7 ms. A 30 FPS, unos 33,3 ms. Los picos indican que algunos fotogramas tardan más en procesarse. El indicador 1% low ayuda a detectar caídas ocasionales que la media puede ocultar.</p>

<p><strong>Vista previa y medición.</strong> El lanzador muestra valores de ejemplo para que puedas ajustar la posición y el tamaño. Las mediciones reales aparecen durante la partida. Compara la misma escena en condiciones similares y cambia un solo ajuste cada vez.</p>

<p>Si el contador tapa el minimapa, abre «Pantalla» en la superposición. En «Supervisión», ajusta la posición horizontal y vertical o cambia el tamaño entre el 75 % y el 150 %. Elige «Desactivado» para ocultarlo.</p>
</details>

<details open><summary><strong>🔊 Canales de audio y ajustes por perfil</strong></summary>

#### Audio, muestras y sincronización

<p><strong>Salida.</strong> Auto sigue la salida predeterminada de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows durante la partida. Si al conectar auriculares cambia la salida predeterminada, el sonido cambia sin reiniciar. El icono indica el tipo de dispositivo. Para mantener una salida fija, elígela por su nombre. Usa las flechas para actualizar la lista.</p>

<p><strong>Niveles de volumen.</strong> El volumen general regula toda la mezcla. Los efectos, las voces y la música tienen controles independientes. Si el volumen general está a cero, subir una categoría no devuelve el sonido. Tras desconectar los auriculares, comprueba la salida del juego y si está silenciado en el Mezclador de volumen. Cada salida puede estar silenciada por separado.</p>

<p><strong>Vista previa.</strong> Usa los botones de altavoz para comparar las categorías. La interfaz en ruso usa una muestra de voz en ruso y las demás, una en inglés. La vista previa del audio no cambia el idioma del juego. En un vídeo, las voces, la música y los efectos pueden estar ya mezclados.</p>

<p><strong>Sincronización.</strong> El ajuste desplaza el audio respecto al vídeo en milisegundos. Haz cambios pequeños y compara el mismo evento. Repite la comprobación al cambiar de dispositivo de salida. La <a href="#música-del-menú">música del menú</a> tiene su propio volumen. Al silenciar el reproductor, la pista sigue avanzando.</p>

#### Ajustes del juego en PC

<p><strong>Pantalla</strong> permite elegir el monitor para la ventana. El dispositivo de renderizado genera los fotogramas. La resolución de renderizado determina el tamaño de la imagen antes de enviarla al monitor.</p>

<p><strong>Pantalla y gráficos.</strong> En Pantalla, configura el modo de ventana, la frecuencia de fotogramas, el campo de visión y el color. En Gráficos, ajusta la resolución de renderizado, el filtrado de texturas, el suavizado de bordes y la nitidez.</p>

<p><strong>Controles.</strong> Asigna acciones a las teclas, a los botones del ratón y a la rueda. Elige la distribución del mando y ajusta las palancas y la vibración. Las indicaciones en pantalla reflejan el dispositivo seleccionado y las asignaciones actuales. La vibración depende del hardware y del tipo de conexión.</p>

<p><strong>Editor del HUD.</strong> Elige un modo y una escena. Arrastra los elementos en la vista previa, cambia su tamaño o ajusta su visibilidad. Marca con una estrella los que uses a menudo y compara tu distribución con la original.</p>

<p><strong>Audio y supervisión.</strong> Ajusta el volumen general y el de cada categoría de audio. Elige entre un contador de FPS y una vista detallada de los tiempos por fotograma. En la vista previa puedes mover el panel y cambiar su tamaño.</p>

<p><strong>Perfiles.</strong> Cada jugador tiene sus propios ajustes, partidas guardadas, trofeos locales y estadísticas. Para trasladar tu perfil, expórtalo. Los modificadores del juego pueden afectar al progreso, así que haz antes una copia de seguridad del perfil.</p>
</details>

<details open><summary><strong>🎮 Asignaciones e indicaciones de los dispositivos</strong></summary>

#### Atajo de la superposición y dispositivo de entrada

<p>En «Controles», elige el dispositivo. Despliega «Botón para mostrar u ocultar la superposición» y elige «Abrir / cerrar». Pulsa la nueva tecla o el botón del mando.</p>

<p>Los ejes de las palancas, la rueda y los botones del ratón no permiten abrir ni cerrar la superposición. Elige un botón libre para evitar abrirla por accidente durante la partida.</p>

<p>Si el atajo no funciona, comprueba el dispositivo de entrada. El teclado, el mando y el dispositivo personalizado tienen asignaciones independientes. El icono de restablecimiento situado al lado recupera la asignación predeterminada.</p>

#### Acciones, asignaciones e iconos

<p>Busca la acción por su nombre en «Controles». El teclado y el ratón, el mando y el dispositivo personalizado pueden tener asignaciones distintas. Para seguir una guía, fíjate en el nombre de la acción.</p>

<p>Para «Pausa», mira el icono que aparece junto a la acción para el dispositivo seleccionado. Cambiar la familia de iconos modifica las indicaciones en pantalla. Selecciona la acción para cambiar la asignación.</p>

<p>Si una indicación no coincide, comprueba el perfil y el último dispositivo utilizado en modo «Auto». Compara «Controles» con el HUD. La superposición tiene su propia acción «Abrir / cerrar».</p>
</details>

<details open><summary><strong>🧩 Dispositivos de entrada, HUD e indicaciones de los botones</strong></summary>

#### Teclado, ratón e indicaciones en pantalla

<p>Reasignación. Elige un dispositivo de entrada y una acción. Pulsa la tecla o el botón que quieras asignar. Para asignar el desplazamiento, gira la rueda del ratón. Ambos sentidos comparten una asignación. El clic central es una entrada independiente. Comprueba que las acciones relacionadas sigan disponibles después de los cambios.</p>

<p><strong>Contexto de la acción.</strong> Una pulsación breve y una prolongada pueden activar acciones distintas, como recargar o interactuar. En el teclado puedes asignar una tecla específica para tumbarte.</p>

<p><strong>Etiquetas.</strong> Las indicaciones en pantalla usan la distribución activa. Si ves un símbolo inesperado, comprueba el perfil, el dispositivo de entrada y los cambios guardados. El tamaño de los iconos del HUD se ajusta por separado y no cambia la asignación de acciones.</p>

<p>«Auto» cambia al dispositivo que estés usando. Pulsa una tecla o mueve el ratón y luego pulsa un botón del mando o mueve una palanca. Observa cómo cambian las indicaciones. Los movimientos de distintos dispositivos no se suman. Para un dispositivo no estándar, elige «Dispositivo personalizado» y asigna los botones y ambos sentidos de cada eje.</p>

<p>En la superposición, amplía la vista frontal o trasera de la consola y haz clic en una zona resaltada para ir a su grupo de acciones. Para restablecer una sola asignación, haz clic derecho en la fila modificada y elige Restablecer asignación.</p>

#### Mando, palancas, movimiento y vibración

<p><strong>Distribución.</strong> <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box y <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console cambian los símbolos de los botones. Los indicadores de conexión y de funciones disponibles usan el color de la distribución elegida. Al pulsar un botón se resaltan las acciones asignadas. El diagrama muestra el movimiento de las palancas.</p>

| Conjunto de símbolos | Ejemplos |
| --- | --- |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station | <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualShock 3, DualShock 4, DualSense |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box | <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360, Xbox One, Xbox Series |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console | <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Switch Pro, Joy-Con (L/R), <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller |

<p><strong>Información del dispositivo.</strong> Para seleccionar el mando activo, el lanzador usa <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL</a> para leer su ID, familia y tipo de conexión y comprobar si admite vibración y giroscopio. Los diagnósticos usan los valores de los ejes y el estado de los botones. La prueba del giroscopio mide la velocidad angular en tres ejes. Estos datos se procesan en el PC del jugador.</p>

<p><strong>Pruebas de entrada.</strong> En Controles, selecciona el mando conectado. Usa Probar palancas con las palancas en reposo y después muévelas por todo su recorrido. Si está disponible Probar giroscopio, comprueba las lecturas con el mando quieto y luego inclínalo. Cambiar la distribución de botones no añade un sensor que falte.</p>

<p><strong>Vibración.</strong> Mantén activa la ventana del lanzador. Activa la vibración, elige una intensidad baja pero superior a cero y pulsa Probar vibración una vez. Espera a que se habilite de nuevo el botón. Si desaparece al cambiar de conexión, comprueba si la nueva conexión indica que admite vibración. Compara la prueba con un evento concreto del juego e <a href="../SUPPORT.md#comprobaciones-del-mando">informa de los dos resultados por separado</a>. La intensidad se aplica a los eventos locales del juego. Los motores y efectos disponibles dependen del mando y de la conexión.</p>

<p>Los nombres identifican familias de distribuciones de botones. Los ejes, los botones y los sensores disponibles dependen de lo que detecten <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows y <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL. Para usar el <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller necesitas un controlador o un adaptador compatible. Un solo <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> carece de una segunda palanca. Usa un par que el sistema reconozca como un único mando.</p>

#### Editor del HUD, favoritos y preajustes

<p><strong>Selección de escenas.</strong> Selecciona Operaciones, Contrarreloj o Enemigos. Elige una miniatura o usa las flechas. La comparación muestra el fotograma original junto a tu diseño. Cambiar la vista previa no inicia ni desbloquea la misión en tu perfil.</p>

<p><strong>Catálogo.</strong> Busca un elemento por su nombre. Usa la estrella para añadirlo a favoritos o quitarlo de la lista, y el ojo para cambiar su visibilidad en el juego. Al quitarlo de favoritos, permanece en el catálogo completo y su visibilidad no cambia.</p>

<p>Puedes activar o desactivar el marcador de eliminación por separado. Mueve el marcador de impacto para colocar ambos marcadores. La posición y el tamaño del indicador de postura se ajustan de forma independiente.</p>

<p><strong>Edición sobre el fotograma.</strong> Selecciona un elemento, muévelo y ajusta su tamaño. Usa la cuadrícula y la vista de pantalla completa para colocarlo con precisión. Si el panel flotante tapa la zona que estás editando, contráelo o arrástralo por el encabezado.</p>

<p><strong>Indicaciones y botones.</strong> Revisa el tamaño y la opacidad de los botones, los mensajes de interacción y la indicación para omitir escenas. Compara las etiquetas cortas con las largas. Aunque esté activada su visibilidad, algunos avisos solo aparecen cuando se produce el evento correspondiente.</p>

<p><strong>Guardar un diseño.</strong> Ponle un nombre y vuelve a abrir el editor HUD en el mismo perfil. Comprueba el nombre del preajuste, los favoritos y la posición del panel flotante. Si el lanzador no puede confirmar el guardado, comprueba el perfil seleccionado antes de reintentar. Conserva el preajuste anterior hasta que sepas qué diseño está activo. Antes de restablecerlo, confirma qué preajuste está seleccionado.</p>

#### Eventos del HUD y cómo omitir vídeos

<p><strong>Indicaciones.</strong> El icono de cada acción refleja la asignación actual. Para colocarlo, selecciona el grupo correspondiente del HUD. Al cambiar la escala, deja espacio para nombres largos, números y símbolos de teclas. Prueba la distribución en distintos modos de juego.</p>

<p><strong>Elementos transitorios.</strong> Los cambios de equipamiento, los avisos y las interacciones dependen de lo que ocurra en el juego. Al activar un elemento, este podrá aparecer cuando se produzca el evento correspondiente. El editor puede mantener una muestra visible para que la coloques.</p>

<p>En la versión 1.02, la retícula o el marcador de impacto se iluminan brevemente en rojo cuando el juego te atribuye una baja enemiga. Un impacto normal no produce este destello.</p>

<p>Al cambiar de postura, aparecen una silueta y el icono del botón asignado durante un segundo aproximadamente. La silueta muestra tu nueva postura y puede variar según el personaje.</p>

<p>Al cambiar de arma, se muestran las dos ranuras de armas durante unos dos segundos. El arma activa aparece resaltada.</p>

<p><strong>Vídeos.</strong> Para omitir la secuencia actual, mantén pulsado el botón indicado hasta que se llene el anillo. Si lo sueltas antes, se cancela la cuenta atrás. Si la indicación se ha ocultado, vuelve a mantenerlo pulsado para verla.</p>
</details>

## Por qué faltan estadísticas

Un guion puede indicar que no se registró ningún valor. Una partida antigua puede ser anterior a la incorporación de un contador. Si falta una marca de tiempo, no se sustituye por la fecha de importación. No sumes el desglose al total que describe.

[Consultar información sobre datos y redes](TECHNOLOGY.md#datos-locales-y-acceso-a-la-red) · [Avisar de un error en la documentación](../CONTRIBUTING.md)

---

[Primeros pasos](../README.md#primeros-pasos) · [Gestionar perfiles](Profiles.md) · [Seguir el progreso de los trofeos](Profiles.md#trofeos-locales)

[Informe sobre controles y dispositivos](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

---

<sub>[↑ Volver a los ajustes del jugador](README.md#ajustes-del-jugador) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
