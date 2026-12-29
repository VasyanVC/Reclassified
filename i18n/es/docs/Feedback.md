# Errores y mejoras

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Feedback.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Feedback.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Feedback.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Feedback.md) **[<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](Feedback.md)** [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Feedback.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Feedback.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Feedback.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primeros-pasos) › [Todas las guías](README.md) › [🛟 Solución de problemas](README.md#solución-de-problemas)</sub>

**¿Algo se rompió?** · [Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Comprueba los errores abiertos](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [Encontrar un formulario especializado](../SUPPORT.md#elegir-un-formulario-de-incidencias)

**¿Algo podría funcionar mejor?** · [Proponer una mejora](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) · [Propuestas abiertas](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Propuestas más debatidas](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## Límites conocidos y pruebas pendientes

[Compatibilidad con el software del sistema](Installation.md#4-configura-el-software-del-sistema) · Utilice el <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP oficial no modificado. El objetivo es 3.74 o posterior. Esta versión acepta sólo 3.74.

Esta tabla cubre las limitaciones actuales, las características planificadas y las lagunas en las pruebas. El [historial de pruebas](../CHANGELOG.md#resultados-de-las-pruebas) distingue los resultados del juego del 15 de diciembre de los cheques de lanzamiento del 29 de diciembre. Algunas entradas no tienen un problema correspondiente. Vea el rastreador de temas para los informes. · [registro de incidencias](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue)

| Zona | Lo que se sabe | ¿Qué ayudaría? |
| --- | --- | --- |
| 🖥️ Disponibilidad de plataformas | Sólo <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 está en pruebas internas. Los puertos previstos no tienen fechas de lanzamiento. <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U es tentativo. · [Adaptaciones previstas](ROADMAP.md#orden-de-desarrollo-por-plataforma) | Para sugerencias de plataforma, describa su caso de uso. · [describir su caso de uso](#proponer-una-mejora) |
| 📊 Tasa de fractura | El <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrado perdió el objetivo de 60 FPS en la prueba Misión 7 y la prueba de iluminación Misión 1. · [Retest de Misión 7](Performance.md#repetibilidad-de-los-resultados-de-la-misión-7) · [Prueba de iluminación de la misión 1](Performance.md#prueba-de-iluminación-de-la-misión-1) | Incluya su GPU, fuente de alimentación, escala de renderizado y escena en una [comparación](Comparison.md). |
| Idiomas del juego | Su edición determina qué idiomas y películas están disponibles. El lenguaje de juego que seleccionas también afecta el diálogo. El idioma de lanzamiento controla su propia interfaz, notificaciones de trofeos y el impulso de salto. | Revise su ID del título. Informar texto incorrecto si una selección soportada muestra el idioma equivocado. · [Comprobar el ID del título](Editions.md) · [Informar de un texto incorrecto](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |
| Atajo de la superposición | El toggle acepta una tecla de teclado o botón de mando. Botones de ratón y ejes de palo no pueden cambiarlo. | Informe una unión que falla o solicite otro tipo de entrada. · [Informar de una asignación que no funciona](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [solicitar otro tipo de entrada](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) |
| Estadísticas | Un timetamp perdido o un antiguo guardado sin un contador registrado puede dejar un valor en blanco. | Revisar las estadísticas que faltan. Si un valor registrado anteriormente desaparece, preservar el guardado original. · [Examen de las estadísticas desaparecidas](PLAYER.md#por-qué-faltan-estadísticas) |
| Campaña | Las ocho combinaciones pasaron [cheques de lanzamiento y retorno](Editions.md#comprobaciones-de-inicio). El registro de juego separado cubre la Operación 1 en PCSB00232 1.02. | Comparta un resultado de prueba con la edición, misión y último punto de control alcanzado. · [Compartir un resultado de prueba](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) |
| Multijugador | Hay dos posibles fases de lanzamiento. No se ha fijado ninguna fecha. | Vea la [hoja de ruta](ROADMAP.md#multijugador). La versión actual es compatible con el juego local. |
| Controles físicos | Se comprobó la detección de <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense. Las pruebas de entrada de software no establecen soporte de vibración o movimiento en un dispositivo físico. | [Describir el dispositivo](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml), la conexión y la acción que debe producir retroalimentación. |
| Entrenamiento sin conexión | Siete de ocho efectos probados tenían observaciones de apoyo. La protección de alias sigue sin confirmarse. | Grabar la escena y observar el resultado en un [informe de prueba](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml). |
| Desempeño | Los resultados de la computadora portátil publicados utilizan 16 GB de RAM. No se registra ninguna medición equivalente 8 GB. | Compare dos pruebas con la misma ruta, conductor, escala y tapa. · [Comparar dos pruebas](Comparison.md) |

### Dos comportamientos que conviene vigilar

Cada uno ocurrió una vez durante las pruebas internas y no recurrió en las comprobaciones de seguimiento. Puedes reportar uno incluso si no puedes reproducirlo.

| Lo que te das cuenta | Qué incluir |
| --- | --- |
| El esquema de enfoque desaparece a medida que pulsa Tab in Game setup → Base de datos. · [Configuración del juego → Base de datos](Profiles.md#encontrar-archivos-en-la-base-de-datos) | La prueba alemana alcanzó la edición prevista, pero el navegador no indicó el enfoque del teclado. Informe el último botón visible, lenguaje de interfaz, escala de visualización y si acaba de cambiar la ventana o las aplicaciones conmutadas. · [Reporte el último botón visible](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| La posición de reproducción de la música del menú salta o se detiene al silenciarla. · [menú musical](PLAYER.md#música-del-menú) | Un cheque de tiempo cayó fuera de la tolerancia de 160 ms antes de cualquier entrada táctil. No podíamos saber por qué. Informe los tiempos mostrados, si la ventana era visible y si la pista acababa de bucle. · [Informe de los tiempos mostrados](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |

## Mejoras recientes que conviene comprobar

¿Ya está rastreando un problema específico? [Compare su resultado con el informe original](Reports.md#verificar-una-corrección-anunciada).

| Cambios internos | Cómo comprobarlo | Si difiere |
| --- | --- | --- |
| Insinuaciones de entrada siguen una nueva unión de superposición | Asignar una llave diferente en la sobrepuesta. Reabrir el lanzador y comprobar el mismo perfil. | [Informe de la Comisión](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) |
| Nuevos perfiles comienzan en el volumen maestro completo | Con la reproducción muda, inspeccione el deslizador en un perfil fresco. Cambie y verifique el valor guardado en su perfil original. | [Informe de audio](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| El jugador del menú mantiene tiempo mientras se muda · [reproductor del menú](PLAYER.md#música-del-menú) | Comience la pista, muda durante 20 segundos, luego revise la posición antes y después de la inmutación. Los bucles de pista, así que usa un punto cerca del principio. | [Informar de un problema de reproducción](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Búsqueda táctil en el reproductor de menús · [reproductor del menú](PLAYER.md#música-del-menú) | Pausa la pista. Arrastre la forma de onda con un dedo y manténgalo quieto. Toca otro punto con un segundo dedo. La vista previa debe permanecer bajo el primer dedo. Si el gesto es cancelado, la posición anterior debe ser restaurada. | [Informar el dispositivo, el tamaño de la ventana y el tiempo mostrado](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| El lanzador libera los procesos del navegador durante el juego | Compare el lanzador visible con una sesión en marcha. Cuenta el juego y el lanzador por separado. | [Alcance y mediciones del proceso](Performance.md#mediciones-del-lanzador) |
| Selección de un archivo de juego | Seleccione una edición compatible en una carpeta, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z o <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Revise el título detectado ID y la versión antes de aplicar cualquier cosa. Cancelar y verificar que el juego instalado no ha cambiado. | [Requisitos de archivo](Installation.md#3-importa-el-juego) · [Informe de configuración](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Un perfil puede reanudar la configuración después de un reinicio | En un nuevo perfil de prueba, complete un paso, cierre el lanzador y vuelva a abrirlo. El mago debe regresar al último paso salvado. Si una selección de archivos falla, compruebe que el asistente mantiene ese paso abierto. | [Recuperación del perfil](Profiles.md#reanudar-la-configuración-del-perfil) |
| Nombres después de un cambio de idioma | En un perfil de prueba, nombre una `Display` preestablecida de color. Cambiar idiomas. La etiqueta del menú debe cambiar mientras el nombre del preset permanece igual. Revise la lista de perfil y la [base de datos](Profiles.md#encontrar-archivos-en-la-base-de-datos) también. · [Lista de perfiles](Profiles.md#reanudar-la-configuración-del-perfil) | [Interfaz o perfil bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Deshacer un cambio predefinido | Guardar un preset en un perfil de prueba. Cambia el tinte, renombra el preset y selecciona Deshacer. El nombre anterior debe volver con el nuevo tinte. Elija Cancelar cuando se vaya. Reabrir Mostrar en el mismo perfil y comprobar que el tinte original guardado ha regresado. | [Preajustes de color](PLAYER.md#preajustes-de-color) · [Informar de un problema](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Cambios de idioma al regresar a la pantalla de inicio | Deja los gráficos y cambia inmediatamente los idiomas en el menú de perfil. El menú y el mismo perfil deben usar ese lenguaje después de un reinicio. | [Informar de un problema de idioma](#informar-de-un-problema-de-idioma) |
| Encontrar una licencia en una pequeña ventana | En la información, busque `zlib`, luego `vgmstream`. Compruebe que el encabezado seleccionado se queda por debajo de la barra de búsqueda. Limpiar la consulta y comprobar que los temas previamente abiertos todavía están abiertos. | [Búsqueda de guía y atajos](PLAYER.md#buscar-en-la-guía-del-lanzador) |
| Regresar al campo de retraso de audio | En un perfil de prueba, escriba un nuevo retraso de audio en Sound. Mientras el cursor todavía está en el campo, trate de cerrar el lanzador. Presione Esc en el aviso de guardado. Usted debe ser capaz de editar el mismo valor sin hacer clic en el campo de nuevo. Cerrar el lanzador y elegir Cancelar en el próximo aviso. Reinicie y compruebe el retraso original y el volumen. | [Guardar, cancelar y restablecer](PLAYER.md#guardar-cancelar-y-restablecer) |
| Regresando durante la puesta en marcha | Al crear un perfil, presione Esc como Juego se abre. Si vuelves a aterrizar en Interface (HUD), selecciona Siguiente de nuevo. Una vez que la configuración del juego está abierta, compruebe que Back and Next son visibles y Back le devuelve al HUD. | [Reanudar la configuración](Profiles.md#reanudar-la-configuración-del-perfil) |
| Un idioma de juego confirmado se queda con el perfil | En la configuración del juego, seleccione el idioma resaltado y aplicarlo. Reinicie el lanzador con una segunda edición disponible. La [edición guardada](Installation.md#5-verifica-y-juega) debe permanecer seleccionada. | [Informe de configuración](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Un preset HUD sobrevive a un reinicio | En un perfil de prueba, guardar un diseño llamado, marcar un favorito y mover el panel flotante. Reabrir el lanzador y comprobar los tres en el mismo perfil. | [Revise un diseño guardado](PLAYER.md#editor-del-hud-favoritos-y-preajustes) |
| Controles de archivos y preparación de shaders son separados | Con el software de juego y sistema listo y los shaders todavía pendientes, compruebe el mensaje en la configuración del juego. Debe apuntar a la compilación de la sombra. Jugar se desbloquea cuando la preparación termina. | [Comprobación](Installation.md#5-verifica-y-juega) |
| La navegación de la base de datos se mantiene visible en una ventana corta | En Game setup → Base de datos, presione Tab para enfocar el último enlace de sección. Aprieta la ventana, luego muévete por las carpetas. El enlace seleccionado debe permanecer en la vista y el encabezamiento nunca debe cubrir la fila enfocada. | [Navegación de bases de datos](Profiles.md#encontrar-archivos-en-la-base-de-datos) |
| El controlador abre el elemento del menú seleccionado | En la pantalla de inicio, enfocar Ajustes con su submenú cerrado y girar sobre el perfil sin hacer clic. Presione hacia abajo para seleccionar trofeos. Confirme con el controlador, luego vuelva. Los trofeos todavía deben ser seleccionados. | [Menú principal y controles](PLAYER.md) |
| El tablero de apoyo se recupera después de un outage | Con el tablero abierto, reconecte. Si la última lista válida estaba vacía, los primeros nombres disponibles deberían aparecer sin reabrir el tablero. Una lista de caché puede permanecer visible durante una salida. | [Solución de problemas de la Junta](../SUPPORT.md#panel-de-colaboradores) |
| Los cambios de dispositivo llegan a la página de sonido | Conecte un auricular mientras que otra página está abierta. Regrese a Sonido y compruebe la lista de salida. | [Informar de un problema de audio](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Un controlador vuelve a conectarse durante una prueba | En Controles, prueba vibración de prueba una vez. Si la conexión cambia, compruebe si la prueba está disponible para el dispositivo actual. Grabar el resultado de la prueba por separado de cualquier retroalimentación en el juego. | [Comprobaciones del mando](../SUPPORT.md#comprobaciones-del-mando) |
| Los títulos nativos del selector siguen el lenguaje de la interfaz | Seleccione un idioma de interfaz diferente, abra un juego o un selector de perfil y cancele. Compruebe el título, por separado de los botones <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows estándar. | [Reportar una traducción](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |

Un cambio visible en una versión de desarrollo puede no existir en la versión que usted tiene. Si un comportamiento de trabajo anterior falla, reporte una regresión. Incluya ambos identificadores si se sabe. · [informar de una regresión](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)

## Proponer una mejora

1. Compruebe el [índice de configuración](Settings.csv), [hoja de ruta](ROADMAP.md) y [propuestas anteriores](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement). Un ajuste puede ya existir bajo otro nombre.
2. Si existe una propuesta coincidente, agregue una reacción o explique un caso de uso que el hilo no haya cubierto. Suscríbete para actualizaciones. Comentar recuento de medidas discusión, no prioridad.
3. De lo contrario, abra una solicitud de características. Describir la tarea, donde se hace difícil y una manera de verificar una solución. No se necesitan antecedentes médicos ni datos personales. · [abierta una solicitud de características](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

<details><summary>♿ Sugerir una mejora de la accesibilidad</summary>

Describir la tarea en términos de lo que el jugador necesita ver, escuchar o hacer. Usted puede dejar fuera datos personales o médicos.

| En vez de... | Dar un ejemplo testable |
| --- | --- |
| “Agregar texto más amplio.” | “Permítanme ampliar los subtítulos de diálogo sin escalar el minimap.” |
| “Mejora los avisos de botones.” | “Mostrar el botón asignado junto al indicador de retención, incluso cuando cambie los controladores.” |

Un ejemplo público de otro proyecto es opcional. Vincular directamente a la sección pertinente, explicar qué comportamiento ayuda, y decir qué debe permanecer sin cambios. No se necesitan capturas de pantalla ni activos copiados.

Seleccione Accesibilidad en el campo Área. El formulario registra esta elección en el órgano de edición. Un encargado también puede añadir la etiqueta de accesibilidad.

[Solicitudes de búsqueda por zona](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement+in%3Abody+%22Accessibility%22+sort%3Aupdated-desc) · [Explorar incidencias por etiqueta](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aaccessibility+sort%3Aupdated-desc) · [Proponer un cambio](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

</details>

Propuesta de ejemplo · Vista previa más largas etiquetas HUD antes de guardar

- **Task** — Arregla un diseño HUD que funciona a través de dos idiomas de interfaz.
- **Barrier** — Se ajusta una etiqueta corta. Revisar la versión más larga requiere cambiar idiomas y revisar el mismo diseño.
- **Verificación de éxito** — El jugador puede previsualizar la etiqueta más larga y cancelar sin cambiar el diseño guardado o el lenguaje activo.

Este ejemplo ilustra una solicitud. No es un compromiso de hoja de ruta.

## Informar de un problema de idioma

🌐 Compruebe ambas selecciones primero. Compare el lanzador y los idiomas de juego · [Comparar el lanzador y los idiomas del juego](Editions.md#qué-ajuste-de-idioma-debo-cambiar) · [Encontrar informes de idiomas anteriores](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Alanguage+sort%3Aupdated-desc)

Use Lenguaje o tema de texto para la redacción incorrecta, un retroceso inesperado o caracteres desaparecidos. Escribe el informe en inglés. Una breve descripción de la acción afectada es suficiente. Nunca pegar diálogo, subir archivos de lenguaje o adjuntar un perfil. · [Problema de idioma o de texto](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml)

- **Texto correcto pero recortado**: Use el formulario de gráficos con resolución, escala UI y la pantalla afectada. · [forma de gráficos](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml)
- **Idioma ausente de su edición de juego** — Revisar la tabla de idiomas antes de presentar un defecto. · [Cuadro de idiomas](Editions.md#buscar-un-idioma-del-juego)
- Nueva solicitud de idioma — Use Oferta y especifique el lanzamiento, la superposición o el contenido del juego. · [Solicitud de una nueva función](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

[Seguimiento de mis informes](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [Guía de presentación de informes de errores](Reports.md) · [Política de seguridad](../SECURITY.md)

---

<sub>[↑ Volver a la solución de problemas](README.md#solución-de-problemas) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
