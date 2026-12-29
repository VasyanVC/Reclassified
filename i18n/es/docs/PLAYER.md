# Guía del jugador

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/PLAYER.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/PLAYER.md) **[<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](PLAYER.md)** [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/PLAYER.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primeros-pasos) › [Todas las guías](README.md) › [🎛️ Ajustes del jugador](README.md#ajustes-del-jugador)</sub>

<sub>Estos ajustes se aplican a la versión interna <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Compruebe la disponibilidad de la plataforma o encuentre un ajuste por palabra clave. · [Consultar disponibilidad de plataforma](Installation.md#plataformas) · [encontrar un ajuste por palabra clave](Settings.csv)</sub>

[Superposición](#superposición-durante-la-partida) · [Gráficos](#gráficos-y-rendimiento) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](#amd-fsr) · [HUD](#editor-hud) · [Sonido](#sonido-y-sincronización) · [Música del menú](#música-del-menú) · [Controles](#controles) · [Perfiles y trofeos](Profiles.md)

| Objetivo | ¿Dónde ir? |
| --- | --- |
| 🎛️ Cambiar el atajo superpuesto | **Controles → Botón de superposición → Abrir / cerrar** · [Revise la unión](#si-el-atajo-deja-de-funcionar) |
| 📈 Mostrar tiempos de fotograma | **Gráficos → Monitoreo** en el lanzador o Mostrar → Monitoreo en la superposición · Select *Frame pacing*. |
| 🖥️ Compare dos presets de imagen | **Gráficos** · Escoja una escena y arrastre el divider. Aplique para inspeccionar el mismo detalle en ambos lados. |
| 🧩 Mover un elemento HUD | [Editor HUD](#editor-hud) · Seleccione el modo y la escena antes de cambiar el diseño. |
| ⌨️ Navegue el menú de inicio | Use Up o Down para seleccionar un elemento de menú. Sobre tu perfil abre el panel de la cuenta. El botón de confirmación del controlador aún abre el elemento seleccionado. Para navegar por el panel, diríjase hacia él. |
| 🌐 Cambiar el idioma de la interfaz | Abra el menú de perfil en la pantalla de inicio. Elija un idioma o utilice la flecha para ver los ocho. La elección pertenece al perfil activo. [Cambiar el idioma del juego por separado](Editions.md#qué-ajuste-de-idioma-debo-cambiar). |

## Buscar en la guía del lanzador

Información abierta en la pantalla de inicio. La guía contiene 88 temas de ayuda y 25 avisos de componentes. Examinarlos en orden de lanzamiento. Puedes buscarlos fuera de línea. Seguir un enlace a un sitio web requiere una conexión a Internet. · [Navega en orden de lanzamiento](Information.md)

| Para... | En el cuadro de búsqueda |
| --- | --- |
| Buscar un ajuste | Escribe unas palabras del título o la descripción. Los resultados incluyen todas las palabras en cualquier orden. En la interfaz en inglés, prueba con `audio delay`. |
| Revisar varios partidos | Pulse <kbd>Enter</kbd> para el siguiente resultado o <kbd>Shift</kbd> + <kbd>Enter</kbd> para el anterior. También puede utilizar las flechas en la pantalla. La lista envuelve en ambas direcciones. |
| Volver a los temas que abriste | Borrar el cuadro de búsqueda o elegir Contenidos. La guía restaura las secciones que estaban abiertas antes de buscar. |

La búsqueda utiliza el idioma de lanzamiento seleccionado. Los textos de licencia permanecen en sus idiomas originales. Si un término traducido no encuentra nada en un aviso, pruebe el nombre del componente, como `zlib`. · [Textos de la licencia](Notices.md)

## Ajustes del juego

### Superposición durante la partida

**La superposición no pausa el juego.** Pausa primero si es necesario. Arrastre el borde derecho para redimensionar el panel del 70% al 140%. Haga doble clic en el borde para restaurar el 100%. El HUD mantiene su propia escala.

**Controles → Botón de superposición → Abrir / cerrar**

Elija una tecla o el botón del controlador para abrir y cerrar el overlay. El teclado, el controlador estándar y los controladores personalizados se guardan por separado para cada perfil.

Botones de ratón, la rueda de desplazamiento y los ejes de palo no pueden cambiarlo. Cambios de superposición guardan inmediatamente al perfil activo. En el lanzador, utilice Guardar para mantener la configuración ordinaria o Cancelar para revertir ediciones pendientes.

| Controles de superposición | Juego 1.00 | Juego 1.02 |
| --- | :---: | :---: |
| Visualización y salida de audio, color, volumen maestro y retraso de audio | ✓ | ✓ |
| Campo de visión y niveles de audio individuales | — | ✓ |

Elija el renderizado GPU en el lanzador antes de comenzar el juego.

| Vista de monitores | Cuándo utilizarlo |
| --- | --- |
| FPS | Mantenga un pequeño contador visible durante el juego. |
| Compacto | Comprobando pacing sin cubrir una gran parte de la HUD. |
| Frame pacing | Busque picos cuando el movimiento se siente desigual. |
| Sistema | Compare el uso de recursos al cambiar la configuración de gráficos. |
| Detalle | Inspeccione el tiempo y el rendimiento juntos en una escena repetible. |

Seleccione para ocultar el monitor. La posición del panel y la escala pertenecen al perfil.

### Gráficos y rendimiento

| Si cambias... | Mantenga esto fijo. | Cuidado con... |
| --- | --- | --- |
| 🖥️ Tamaño de la ventana | Escala de referencia | Menús tapados o un HUD que se mueve en relación con los bordes |
| 🔍 Render resolution | Tamaño de ventana y posición de cámara | Detalle en la escena 3D y cambios en el tiempo del fotograma |
| 🎛️ Ancho de sobremesa | Tamaño de ventana y escala de renderizado | Texto envolviendo dentro de la capa |

Para un [informe gráfico](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml), da el tamaño de salida en píxeles y la escala de renderizado. Las dimensiones de una captura de pantalla por sí solas no pueden decirnos la resolución de renderización interna.

[Revise una escena borrosa o recortado HUD](../SUPPORT.md#comprobaciones-visuales) · [Comparar dos pruebas](Comparison.md#comparar-dos-pruebas)

Ajuste los [presets de color](#preajustes-de-color) bajo pantalla. Utilice gráficos para comparar la calidad de renderizado y monitorear tiempos de fotograma.

Establece el tamaño de la lectura de rendimiento a 75–150%. Este ajuste es independiente de la anchura de sobremesa. Para comparar los tiempos por fotograma, repita una ruta dos veces después de la preparación del sombreador con el mismo modo de potencia y VSync. Bajar la resolución un paso y repetir antes de cambiar el anti-aliasing.

Use una escena como referencia. Establece el objetivo del fotograma y el modo de ventana primero. Cambiar resolución, filtración y anti-aliasing uno a la vez. A 30 FPS un fotograma tiene alrededor de 33.3 ms. A las 60 FPS el presupuesto es sobre 16.7 ms. El lanzador muestra números de muestra para organizar el monitor. Medir el desempeño real en una misión.

**Graphics** ofrece cinco presets de calidad y Custom. El esbozo y el encabezamiento identifican el preset activo. Elija una escena y dos opciones por encima de la imagen, luego arrastre el separador sobre el mismo detalle en el zoom 2× o 4×. La vista previa deja la configuración activa sin cambios. Guarda los ajustes que quieras usar en el juego.

| Configuración | Qué buscar |
| --- | --- |
| Rendering device | Empieza con Auto. Si es necesario, elija un GPU integrado o discreto. <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SwiftShader rinde en el CPU para el diagnóstico. Elija el monitor por separado debajo de la pantalla. |
| Sombras | Uso **mínimo** 1024 × 1024 mapas de sombra. Baja suaviza los bordes. Mediana utiliza 2048 × 2048 y Máximo utiliza 3072 × 3072. |
| Texturas y modelos | Versión 1.02 añade cinco niveles de detalle para cada uno. Estos controles no están disponibles en 1.00. |
| Filtro anisotrópico | Comparar pisos distantes en el mismo ángulo de cámara. Filtrar subió a 16× y se puede ajustar independientemente de <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA y <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS | Con <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR apagado, compare los niveles de <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA 1-4 en los bordes finos. Reduzca el afilado <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS si aparecen esbozos brillantes. Ponlo a cero para desactivar el afilado. |

**Una comparación práctica.** Escoge una escena salva con rincones oscuros y un cielo brillante. Mueva el divider de comparación mientras se ajusta gamma, sombras y aspectos destacados. A continuación, inspeccionar los bordes finos con <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA y afilar sólo según sea necesario. Compruebe el movimiento en una misión con VSync y la vista del fotograma-tiempo. La vista previa ayuda con el color y la composición, mientras que el panel en vivo muestra el tiempo real.

### Preajustes de color

En pantalla, use Original como referencia. Cada perfil puede almacenar hasta cinco presets. Los nombres permanecen como se escriben cuando cambia el idioma de la interfaz. Un nombre puede usar hasta 64 bytes en UTF-8. Cartas centradas y otros personajes usan más de un byte.

| Para... | Elige... |
| --- | --- |
| Mantener un nuevo preset o un cambio a uno existente | **Guardar** en la barra de herramientas o en el [diálogo de salida](#guardar-cancelar-y-restablecer). |
| Deshacer un renombrado mientras mantiene el ajuste de inclinación anterior | Otro Deshacer revierte el ajuste de inclinación. |
| Deja sin tener un nuevo preset | **Cancelar** en el cuadro de diálogo de salida. Una ranura utilizada sólo por el preset descartado se pone disponible de nuevo. |
| Devuelve la configuración de la pantalla a sus predeterminados | Reiniciar en la barra de herramientas. P**reset**s guardados previamente permanecen disponibles. |

Si el lanzador no puede deshacer un cambio, compruebe el perfil activo y vuelva a abrir la pantalla antes de editar de nuevo. Compare el nombre y los colores almacenados con lo que esperaba. Una edición más reciente puede haber cambiado el mismo preset.

### AMD FSR

**Gráficos → <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR** comienza. Permitirlo selecciona Native AA. Elija [FSR 3.1.6](https://gpuopen.com/fidelityfx-super-resolution-3/) o [FSR 2.3.4](https://gpuopen.com/fidelityfx-superresolution-2/). Ambos usan fotogramas anteriores para reconstruir la imagen. Esta versión no genera fotogramas intermedios.

| Modo | Proporción aproximada de píxeles de escena que se entregan antes de la reconstrucción |
| --- | ---: |
| Native AA | 100% |
| Calidad | 44% |
| Saldo | 35% |
| Desempeño | 25% |

El tamaño de la salida se mantiene igual. Estos porcentajes describen los conteos de píxel. Los tiempos por fotograma dependen de la escena, CPU y GPU. Si los objetos móviles salen de senderos, prueba Calidad, Nativo AA o apaga <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.

- <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR debe estar apagado para ajustar los controles <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA y <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS separados. El filtrado anisotrópico permanece disponible de cualquier manera. Los presets de gráficos de conmutación mantienen la configuración de <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.
- Si el lanzador le pide que elija una versión <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR, seleccione una incluso si el efecto está apagado. Ahorre, luego compruebe la preparación de la pantalla.
- Después de cambiar el monitor o dispositivo de renderización, compruebe la preparación del sombreador y repita sólo si se solicita. El cambio de la salida de audio por sí solo no requiere preparación de tono.

[Comprobar un problema gráfico](../SUPPORT.md#comprobaciones-visuales) · [Avisos sobre los componentes](Notices.md#interfaz-audio-entrada-y-renderización)

### Editor HUD

Elija Operaciones, Pruebas de Tiempo o Hostiles, y luego seleccione una escena. Arrastre un elemento en la vista previa y utilice la cuadrícula para refinar la colocación. Compare ambos diseños antes de guardar un preset. Cambiar una vista previa no desbloquea una misión.

La estrella añade un favorito. El ojo controla la visibilidad. Un impulso habilitado todavía necesita un evento de juego que coincida. Deja espacio para etiquetas más largas e iconos de entrada al cambiar idiomas o dispositivos. El lanzador traduce nombres de preset incorporados. Tus propios nombres predefinidos de HUD se quedan cuando entraste en ellos.

### Sonido y sincronización

Use el nivel maestro para toda la mezcla. Ajuste el diálogo, los efectos y la música de forma independiente. Los nuevos perfiles comienzan con un volumen maestro del 100%. El lanzador conserva el valor ahorrado de un perfil existente. Si sólo una escena suena diferente, compruebe si es una película con una banda sonora premixed.

El lanzador reproduce una muestra de voz rusa en la interfaz rusa y una muestra de inglés en los otros siete idiomas. El juego utiliza el diálogo disponible para su edición y el idioma de juego seleccionado.

#### Música del menú

La pantalla de inicio tiene un reproductor separado para Black Standard por <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC. Su volumen es independiente del escenario musical del juego. Si el jugador desaparece, vuelva a la pantalla de inicio, cierre el menú de perfil y agrande la ventana. Playback puede continuar mientras los controles están ocultos.

| Control | Medida |
| --- | --- |
| Grabación | Pausa o reanudar la reproducción. Si la carga falla, seleccione el registro de nuevo para volver a entrar desde la última posición. |
| Waveform | Haga clic o arrastre para buscar. En una pantalla táctil, arrastre con un dedo y aléjelo para terminar. Un segundo toque debe dejar la vista previa en su lugar. |
| Teclado o controlador | Desde el botón de registro, presione <kbd>Tab</kbd> para enfocar la forma de onda. Use ← o → para mover un segundo a la vez. En un controlador, concéntrese en el formato de onda y pulse Confirm. Presione a la izquierda o a la derecha en el D-pad para buscar, luego presione Confirmar o Regresar para terminar. |
| Presidente | Silencia o reactiva el sonido. La pista sigue avanzando aunque el sonido esté desactivado. |
| Volumen | Arrastre el deslizador o pergamino sobre el control. |

La música de menú se desvanece cuando se abre Sound, minimiza el lanzador o comienza el juego. Si el lanzador es tranquilo pero escucha audio en una misión, primero comprueba el reproductor y el mezclador de volumen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Para problemas de diálogo o película, vea Sonido y películas. · [Sonido y vídeos](../SUPPORT.md#sonido-y-vídeos)

#### Corrección del retardo de audio

Use Sound → Corrección de retraso de audio para una brecha de tiempo consistente. El lanzador ofrece −100 a +100 ms en pasos de 1 ms. A 0 ms el juego sigue ajustando el tiempo automáticamente.

| Lo que te das cuenta | Qué intentar |
| --- | --- |
| Escuchas el sonido antes del movimiento que coincide | Aumentar el valor para retrasar el sonido. |
| Usted ve el movimiento antes de escuchar el sonido | Disminuir el valor para reducir el retraso añadido. |
| La brecha crece, o el sonido se rompe | Deje el valor sin cambios y compruebe por deriva o abandonos. · [check for drift or dropouts](../SUPPORT.md#sonido-y-vídeos) |

Tenga en cuenta el valor original. Pruebe un pequeño cambio, seleccione Guardar en el lanzador y repetir el mismo momento en la misma salida. Restaurar el valor original si no ayuda. Revise de nuevo después de cambiar entre altavoces y auriculares.

[Compruebe el sonido y el tiempo](../SUPPORT.md#sonido-y-vídeos) · [Informar de un problema de reproducción](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

## Controles

[Comprobación de detección, encuadernaciones y avisos](../SUPPORT.md#comprobaciones-de-los-dispositivos-de-entrada) · [Entradas duplicadas o cambios en las indicaciones](../SUPPORT.md#entradas-duplicadas-y-cambios-en-las-indicaciones-en-pantalla) · [Lo que fue probado](#controles-en-la-versión-de-prueba)

| Input | Comportamiento |
| --- | --- |
| Teclado y ratón | Asignar acciones a teclas, botones de ratón o rotación de rueda. El hundimiento en cualquier dirección utiliza la misma unión. El clic medio es una entrada separada. |
| Controlador | Elija <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box o símbolos de Consola portátil. Compruebe el dispositivo detectado antes de ajustar palos o vibración. |
| Auto | Los impulsos siguen la entrada activa. El movimiento de teclado y controlador no se unen. |

Los nombres de diseño describen los avisos. No pueden añadir sensores o vibraciones a un dispositivo. Para el aviso de salto, mantén el botón hasta que el anillo se llene. Liberarlo pronto cancela la cuenta regresiva.

## Controles en la versión de prueba

| Input | Comportamiento observado |
| --- | --- |
| Teclado y ratón | Utilizado durante la operación 1 sesión |
| <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Detectado en una prueba <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Compruebe un problema de entrada · [Comprobar un problema de entrada](../SUPPORT.md#comprobaciones-del-mando) |

<details><summary>¿Qué características de <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense fueron probadas?</summary>

Durante una prueba en modo ventana el 12 de diciembre de 2026, <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL informó soporte para el touchpad, giroscopio y vibración en un controlador <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense conectado. El juego utilizó eventos scripted en modo controlador.

| Signal | Pruebas | Aún no verificado por esta carrera |
| --- | --- | --- |
| Conexión | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows informó un controlador inalámbrico <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | El nombre solo no puede identificar USB o <picture><img src="../../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth |
| Vibración | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL aceptó diez comandos de salida | Lo que el jugador sintió, intensidad y tiempo |
| Sensores | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL informó un giro y touchpad | Precisión de movimiento y gestos táctiles durante el juego |

Para un seguimiento útil, incluya la conexión que utilizó y la respuesta que observó. Compruebe los informes existentes. · [Revisar los informes existentes](../SUPPORT.md#comprobaciones-del-mando)

</details>

Estos controles describen la versión interna y pueden cambiar. El resultado del controlador no establece la paridad de características.

## Perfiles y audio

Las pruebas utilizaron un perfil local separado. Campo de visión, volumen y configuración de visualización se cambiaron en el juego y se comprobó en el lanzador. Los nuevos valores de lanzamiento fueron revisados después de reiniciar. Las grabaciones de audio probaron música de menú, efectos y diálogo independientemente.

## Si el atajo deja de funcionar

1. Compruebe el avatar y el nombre del perfil activo en el lanzador.
2. En Controles, elija la tecla o el botón del controlador que abre y cierra el overlay.
3. Comience el juego y compruebe la pista. La pista desaparece automáticamente. Un contador FPS visible puede permanecer en pantalla después de que se vaya.
4. Si el aviso se ve mal, compare el diseño de botón seleccionado con el dispositivo detectado. Un diseño cambia los símbolos, mientras que la unión cambia la entrada.

## Guía de consulta del lanzador

<details open><summary><strong>🎛️ Usando la superposición en una misión</strong></summary>

#### Abrir la superposición y cambiar su tamaño

<p>Cuando comience el juego, busque la pista de sobrelección. Muestra la llave o el botón asignado a tu dispositivo de entrada actual. Usa ese control para abrir la superposición y presionarlo de nuevo para cerrarla. Las cinco pestañas son Trofeos, Pantalla, Audio, Controles y Cheats.</p>

<p>La partida continúa mientras el panel está abierto. Si lo necesitas, pausa el juego primero. En la cabecera verás tu avatar, apodo, idioma y dispositivo de entrada activo.</p>

<p>Arrastra el borde derecho para ajustar la escala del panel entre el 70 % y el 140 %. Haz doble clic en ese borde para volver al 100 %. El tamaño del HUD no cambia.</p>

<p>Modos de pantalla de conmutación ventana y completa. El juego de salida pide confirmación. Es posible que se pierda el progreso sin salvar. Desplazar con la rueda sobre el contenido de la pestaña. Haga clic en una partida con una flecha para expandirla o colapsarla. Pruebe Mostrar → Monitoreo.</p>

#### Pantalla, audio y supervisión durante la partida

<p>Los cambios de superposición se aplican inmediatamente y se guardan en el perfil activo. Después de salir, abra ese perfil en el lanzador. No se necesita salvamento separado.</p>

<p>Visualización de uso en la superposición para calibración y monitoreo. La versión 1.02 también le permite ajustar el campo de visión aquí. En el lanzador, Monitoring está bajo Graphics. Elija el renderizado GPU en el lanzador antes de comenzar el juego.</p>

<p>En la superposición, Audio controla la salida, volumen maestro y retraso. La versión 1.02 añade niveles de canales individuales. En el lanzador, abra Sound y seleccione el altavoz para probar un canal. Reiniciar afecta sólo a ese ajuste. El nivel maestro predeterminado es 100%. Si el discurso es difícil de escuchar, la música inferior o los efectos primero.</p>

<p><strong>¿Conectó un monitor o auriculares durante el juego?</strong> Pantalla abierta o audio y seleccione las flechas circulares al lado de la lista de dispositivos. Revise una fila para ver el nombre completo, y luego seleccione el dispositivo. La elección se guarda en el perfil con el que se lanzó.</p>

#### Comprobar los cambios durante la partida

<p>Busca un lugar seguro. El juego continúa mientras el panel está abierto. Cambia un solo valor, cierra el panel con el control asignado y compara el resultado en la misma escena.</p>

<p>Para probar el sonido, elige una escena con diálogos y música. Comprueba el volumen general antes de ajustar cada canal. Compara los detalles en las sombras y las zonas iluminadas sin cambiar el campo de visión.</p>

<p>Vuelve al mismo perfil del lanzador. Si los valores no coinciden, comprueba si guardaste los cambios en el menú y si al restaurar una copia de seguridad recuperaste los ajustes anteriores.</p>

#### Guardar, cancelar y restablecer

<p>En la barra de herramientas del lanzador, «Deshacer» revierte el último cambio y «Restablecer» recupera los valores predeterminados de la sección. Para restablecer un solo valor, usa el icono que aparece a su lado, si lo hay.</p>

<p>El diálogo Guardar cambios no tiene límite de tiempo. Elija Guardar para guardar sus ediciones o Cancelar para restaurar la configuración anterior y dejar la página. Presione <kbd>Esc</kbd> o utilice la acción Volver del controlador para permanecer en la página. Si estabas escribiendo en un campo número, el enfoque vuelve a ese campo para que puedas continuar editando.</p>

<p>En Cheats, el efecto distintivo cambia de los cambios de progreso. Antes de cambiar un registro, compruebe el perfil activo y espere a que el botón de confirmación esté disponible. Exporte su perfil antes de experimentar.</p>
</details>

<details open><summary><strong>🖥️ Visualización, gráficos y cronograma</strong></summary>

#### Pantalla, frecuencia de fotogramas y campo de visión

<p><strong>Ventana del juego.</strong> La pantalla completa cambia cómo se presenta el juego. Auto sigue la pantalla principal <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows durante el juego. Seleccione una pantalla por nombre para seguir usándola. La lista muestra la relación de aspecto, resolución y tasa de actualización. Monitor refrescante en Hz describe las actualizaciones de pantalla, mientras que fps mide los fotogramas producidos por el juego. Una pantalla de 144 Hz no eleva automáticamente un límite de 60 fps.</p>

<p><strong>Frecuencia de fotogramas y sincronización.</strong> El objetivo original era de 30 fps. A 60 fps, el sistema debe preparar los fotogramas con más frecuencia. La sincronización vertical coordina la presentación de los fotogramas con la frecuencia de actualización de la pantalla y puede afectar a la latencia de entrada.</p>

<p><strong>Campo de visión.</strong> Compara el ángulo de visión original y el elegido en la misma escena. Al ampliar el campo de visión verás más elementos del entorno y el objeto central parecerá más pequeño. Comprueba el resultado en interiores y exteriores.</p>

<p><strong>Calibración.</strong> Elige un fotograma con sombras y luces. Mueve la línea divisoria para ver dónde se pierden detalles. La vista previa te ayuda a ajustar la imagen, pero no mide las características de tu pantalla.</p>

#### Gráficos, filtrado y nitidez

<p>Elija el <a href="#gráficos-y-rendimiento">dispositivo de renderización y preset de calidad</a> separadamente de la pantalla. Empieza con Auto. Versión 1.02 añade cinco niveles de detalle cada uno para texturas y modelos. Para la reconstrucción temporal, vea <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR</a>.</p>

<p><strong>Resolución interna.</strong> El juego renderiza la escena a la resolución seleccionada y muestra el resultado en la ventana. Aumentar la resolución puede mejorar los detalles finos y aumentar la carga de la GPU. Si cambias la escala, quizá debas volver a preparar los shaders.</p>

<p><strong>Filtrado y suavizado de bordes.</strong> Para evaluar el filtrado anisotrópico, fíjate en las texturas del suelo a lo lejos. El nivel de <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> determina cómo se suavizan los bordes de alto contraste en la imagen renderizada. Observa las líneas finas y las diagonales. El nivel de SMAA no multiplica la resolución.</p>

<p><a href="https://gpuopen.com/fidelityfx-cas/"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX</a> <strong>(Sharpness).</strong> El filtro utiliza el algoritmo de afilado en contraste ( <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS). Compare ambas mitades de un solo fotograma. Si aparecen halos brillantes o ruido, reduzca el valor. El afilado enfatiza los bordes existentes y no puede recuperar el detalle de textura perdido.</p>

<p>Filtrar puede ser apagado o fijado a 2×, 4×, 8× o 16×. Con <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> apagado, elija un nivel <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA de 1 a 4 o apagarlo. Un nivel de agudización del 0% deshabilita <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. La calidad de las sombras se puede establecer de forma independiente.</p>

#### Elegir la configuración de la imagen

<p><strong>Orden sugerido.</strong> Comprueba primero los ajustes de la ventana y el objetivo de FPS. Mide el tiempo por fotograma en una misma escena. Ajusta por separado la resolución interna, el filtrado y <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a>. Deja la nitidez para el final. Así distinguirás los cambios en el nivel de detalle de los cambios en el contraste de los bordes.</p>

<p><strong>Cómo funciona <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA.</strong> El algoritmo detecta bordes de diferencias de luminancia, luego utiliza bordes cercanos y mesas de búsqueda para calcular pesos de mezcla. El pase final mezcla píxeles vecinos con esos pesos. Aplicar afilado fuerte después puede enfatizar los bordes de nuevo.</p>

<p><strong>Límites de comparación.</strong> La vista previa te permite examinar una imagen fija. Inicia un nivel para evaluar el movimiento, la latencia y las caídas de rendimiento ocasionales. Las cifras de la vista previa son ejemplos, no mediciones de tu PC.</p>

#### Supervisión e interpretación de métricas

<p><strong>Elegir una vista.</strong> Usa «Solo FPS» para mantener el contador visible. La vista compacta también muestra la regularidad de los fotogramas. Las vistas del sistema y de detalle permiten comparar la carga y los tiempos de procesamiento. El gráfico «Ritmo de fotogramas» muestra cómo varía el tiempo por fotograma.</p>

<p><strong>Interpretación de los valores.</strong> A 60 FPS estables, cada fotograma dura unos 16,7 ms. A 30 FPS, unos 33,3 ms. Los picos indican que algunos fotogramas tardan más en procesarse. El indicador 1% low ayuda a detectar caídas ocasionales que la media puede ocultar.</p>

<p><strong>Vista previa y medición.</strong> El lanzador muestra valores de ejemplo para que puedas ajustar la posición y el tamaño. Las mediciones reales aparecen durante la partida. Compara la misma escena en condiciones similares y cambia un solo ajuste cada vez.</p>

<p>Si el contador tapa el minimapa, abre «Pantalla» en la superposición. En «Supervisión», ajusta la posición horizontal y vertical o cambia el tamaño entre el 75 % y el 150 %. Elige «Desactivado» para ocultarlo.</p>
</details>

<details open><summary><strong>🔊 Canales de audio y ajustes por perfil</strong></summary>

#### Audio, muestras y sincronización

<p><strong>Producto.</strong> Auto sigue la salida <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows predeterminada durante el juego. Si la conexión de auriculares cambia de forma predeterminada, el sonido cambia sin reiniciar. El icono muestra el tipo de dispositivo. Para seguir utilizando una salida, escogela por nombre. Utilice las flechas para refrescar la lista.</p>

<p><strong>Niveles de volumen.</strong> El volumen maestro controla el nivel general. Efectos, voces y música tienen controles separados. El aumento de una categoría no puede restaurar el sonido mientras que el nivel maestro es cero. Después de desconectar los auriculares, compruebe la salida del juego y el ajuste mudo en el mezclador de volumen. Cada salida puede tener un estado mudo diferente.</p>

<p><strong>Vista previa.</strong> Utilice los botones de altavoz para comparar categorías. La interfaz rusa utiliza una muestra de voz rusa. Todos los demás idiomas de interfaz usan la muestra de inglés. Vista previa de audio deja el idioma del juego sin cambios. Una banda sonora de películas puede mezclar el discurso, la música y los efectos juntos.</p>

<p><strong>Sincronización.</strong> El offset cambia el audio en relación con el vídeo en milisegundos. Haga pequeños ajustes y compare el mismo evento. Revise de nuevo después de cambiar el dispositivo de salida. La música de menú tiene su propio volumen. Muting el jugador mantiene la pista funcionando. · <a href="#música-del-menú">Música del menú</a></p>

#### Ajustes del juego en PC

<p>La <strong>pantalla</strong> selecciona la pantalla para la ventana. El dispositivo de renderización dibuja los fotogramas. Render resolución establece el tamaño de la imagen antes de que llegue a la pantalla.</p>

<p><strong>Pantalla y gráficos.</strong> En Pantalla, configura el modo de ventana, la frecuencia de fotogramas, el campo de visión y el color. En Gráficos, ajusta la resolución de renderizado, el filtrado de texturas, el suavizado de bordes y la nitidez.</p>

<p><strong>Controles.</strong> Asigna acciones a las teclas, a los botones del ratón y a la rueda. Elige la distribución del mando y ajusta las palancas y la vibración. Las indicaciones en pantalla reflejan el dispositivo seleccionado y las asignaciones actuales. La vibración depende del hardware y del tipo de conexión.</p>

<p><strong>Editor del HUD.</strong> Elige un modo y una escena. Arrastra los elementos en la vista previa, cambia su tamaño o ajusta su visibilidad. Marca con una estrella los que uses a menudo y compara tu distribución con la original.</p>

<p><strong>Audio y supervisión.</strong> Ajusta el volumen general y el de cada categoría de audio. Elige entre un contador de FPS y una vista detallada de los tiempos por fotograma. En la vista previa puedes mover el panel y cambiar su tamaño.</p>

<p><strong>Perfiles.</strong> Cada jugador tiene sus propios ajustes, partidas guardadas, trofeos locales y estadísticas. Para trasladar tu perfil, expórtalo. Los modificadores del juego pueden afectar al progreso, así que haz antes una copia de seguridad del perfil.</p>
</details>

<details open><summary><strong>🎮 Inserciones y avisos de dispositivo</strong></summary>

#### Atajo de la superposición y dispositivo de entrada

<p>En «Controles», elige el dispositivo. Despliega «Botón para mostrar u ocultar la superposición» y elige «Abrir / cerrar». Pulsa la nueva tecla o el botón del mando.</p>

<p>Los ejes de las palancas, la rueda y los botones del ratón no permiten abrir ni cerrar la superposición. Elige un botón libre para evitar abrirla por accidente durante la partida.</p>

<p>Si el atajo no funciona, comprueba el dispositivo de entrada. El teclado, el mando y el dispositivo personalizado tienen asignaciones independientes. El icono de restablecimiento situado al lado recupera la asignación predeterminada.</p>

#### Acciones, asignaciones e iconos

<p>Busca la acción por su nombre en «Controles». El teclado y el ratón, el mando y el dispositivo personalizado pueden tener asignaciones distintas. Para seguir una guía, fíjate en el nombre de la acción.</p>

<p>Para «Pausa», mira el icono que aparece junto a la acción para el dispositivo seleccionado. Cambiar la familia de iconos modifica las indicaciones en pantalla. Selecciona la acción para cambiar la asignación.</p>

<p>Si una indicación no coincide, comprueba el perfil y el último dispositivo utilizado en modo «Auto». Compara «Controles» con el HUD. La superposición tiene su propia acción «Abrir / cerrar».</p>
</details>

<details open><summary><strong>🧩 Input devices, HUD and button prompts</strong></summary>

#### Teclado, ratón e indicaciones en pantalla

<p><strong>Reasignación de controles.</strong> Elija un dispositivo de entrada y acción, luego presione la tecla o botón deseado. Gire la rueda para atar el desplazamiento. Ambas direcciones comparten una unión. El clic medio es una entrada separada. Compruebe que las acciones relacionadas siguen siendo accesibles después de los cambios.</p>

<p><strong>Contexto de la acción.</strong> Una pulsación breve y una prolongada pueden activar acciones distintas, como recargar o interactuar. En el teclado puedes asignar una tecla específica para tumbarte.</p>

<p><strong>Etiquetas.</strong> Las indicaciones en pantalla usan la distribución activa. Si ves un símbolo inesperado, comprueba el perfil, el dispositivo de entrada y los cambios guardados. El tamaño de los iconos del HUD se ajusta por separado y no cambia la asignación de acciones.</p>

<p>«Auto» cambia al dispositivo que estés usando. Pulsa una tecla o mueve el ratón y luego pulsa un botón del mando o mueve una palanca. Observa cómo cambian las indicaciones. Los movimientos de distintos dispositivos no se suman. Para un dispositivo no estándar, elige «Dispositivo personalizado» y asigna los botones y ambos sentidos de cada eje.</p>

<p>En la superposición, expanda la vista frontal o trasera de la consola y haz clic en un área resaltada para saltar a su grupo de acción. Para restaurar sólo una unión, haga clic con el botón derecho en la fila modificada y seleccione Reiniciar la unión.</p>

#### Mando, palancas, movimiento y vibración

<p><strong>Distribución.</strong> <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box y <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console cambian los símbolos de los botones. El color seleccionado indica la conexión y las funciones disponibles. Al pulsar un botón se resaltan las acciones asignadas. El diagrama muestra el movimiento de las palancas.</p>

| Símbolo familia | Ejemplos |
| --- | --- |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station | <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualShock 3, DualShock 4, DualSense |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box | <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360, Xbox One, Xbox Series |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consola portátil | <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Switch Pro, Joy-Con (L/R), <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller |

<p><strong>Información del dispositivo.</strong> Para seleccionar el mando activo, el lanzador usa <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL</a> para leer su ID, familia y tipo de conexión y comprobar si admite vibración y giroscopio. Los diagnósticos usan los valores de los ejes y el estado de los botones. La prueba del giroscopio mide la velocidad angular en tres ejes. Estos datos se procesan en el PC del jugador.</p>

<p><strong>Pruebas de entrada.</strong> En Controles, seleccione el controlador conectado. Usar palos de prueba con los palos en reposo, luego moverlos a través de su rango completo. Si el giroscopio de prueba está disponible, compruebe las lecturas mientras el controlador está todavía, y luego la inclina. Cambiar el diseño de botones no puede permitir un sensor perdido.</p>

<p><strong>Vibración.</strong> Mantenga el lanzador en foco. Habilitar vibración, elegir una baja fuerza sobre cero y seleccionar la vibración de prueba una vez. Espera que el botón vuelva a estar disponible. Si desaparece cuando cambias de conexión, compruebe si la nueva conexión reporta soporte de vibración. Compare la prueba con un evento específico en el juego y reporte los dos resultados por separado. La fuerza se aplica a los eventos locales del juego. El soporte de motor y efecto depende del controlador y la conexión. · <a href="../SUPPORT.md#comprobaciones-del-mando">reportar los dos resultados por separado</a></p>

<p>Los nombres identifican familias de distribuciones de botones. Los ejes, los botones y los sensores disponibles dependen de lo que detecten <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows y <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL. <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U requiere un controlador o adaptador compatible. Un solo <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> carece de una segunda palanca. Usa un par que el sistema reconozca como un único mando.</p>

#### Editor del HUD, favoritos y preajustes

<p><strong>Selección de escenas.</strong> Selecciona Operaciones, Contrarreloj o Enemigos. Elige una miniatura o usa las flechas. La comparación muestra el fotograma original junto a tu diseño. Cambiar la vista previa no inicia ni desbloquea la misión en tu perfil.</p>

<p><strong>Catálogo.</strong> Busca un elemento por su nombre. Usa la estrella para añadirlo a favoritos o quitarlo de la lista, y el ojo para cambiar su visibilidad en el juego. Al quitarlo de favoritos, permanece en el catálogo completo y su visibilidad no cambia.</p>

<p><strong>Edición sobre el fotograma.</strong> Selecciona un elemento, muévelo y ajusta su tamaño. Usa la cuadrícula y la vista de pantalla completa para colocarlo con precisión. Si el panel flotante tapa la zona que estás editando, contráelo o arrástralo por el encabezado.</p>

<p><strong>Indicaciones y botones.</strong> Revisa el tamaño y la opacidad de los botones, los mensajes de interacción y la indicación para omitir escenas. Compara las etiquetas cortas con las largas. Aunque esté activada su visibilidad, algunos avisos solo aparecen cuando se produce el evento correspondiente.</p>

<p><strong>Ahorrando un diseño.</strong> Dar el diseño un nombre, luego volver a abrir el editor HUD en el mismo perfil. Compruebe el nombre del preset, los favoritos y la posición del panel flotante. Si el lanzador no puede confirmar un guardado, compruebe el perfil seleccionado antes de intentarlo de nuevo. Mantenga el preset anterior hasta que sepa cuál es el diseño activo. Antes de reiniciar, confirme cuál preset es seleccionado.</p>

#### Eventos del HUD y cómo omitir vídeos

<p><strong>Indicaciones.</strong> El icono de cada acción refleja la asignación actual. Para colocarlo, selecciona el grupo correspondiente del HUD. Al cambiar la escala, deja espacio para nombres largos, números y símbolos de teclas. Prueba la distribución en distintos modos de juego.</p>

<p><strong>Elementos transitorios.</strong> Los cambios de equipo, los avisos y las interacciones dependen de lo que ocurra en el juego. Al activar un elemento, este podrá aparecer cuando se produzca el evento correspondiente. El editor puede mantener una muestra visible para que la coloques.</p>

<p><strong>Vídeos.</strong> Sostenga el botón indicado hasta que el anillo se llena para saltar la secuencia actual. Liberarlo pronto cancela la cuenta regresiva. Mantenerlo de nuevo trae un impulso oculto de vuelta a la vista.</p>
</details>

## Por qué faltan estadísticas

Un dash puede significar que no hay valor registrado. Un antiguo guardado puede prefender un contador. Un timetamp perdido no es reemplazado por la fecha de importación. No agregue un desglose al total que describe.

[Lea acerca de datos y redes](TECHNOLOGY.md#datos-locales-y-acceso-a-la-red) · [Avisar de un error en la documentación](../CONTRIBUTING.md)

---

[Primeros pasos](../README.md#primeros-pasos) · [Gestionar perfiles](Profiles.md) · [Trofeos de seguimiento](Profiles.md#trofeos-locales)

[Controles e informe de dispositivos](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

---

<sub>[↑ Volver a los ajustes del jugador](README.md#ajustes-del-jugador) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
