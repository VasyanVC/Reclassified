# Historial de pruebas

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Selecciona un idioma</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/CHANGELOG.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../CHANGELOG.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../de/CHANGELOG.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../fr/CHANGELOG.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CHANGELOG.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../it/CHANGELOG.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../pl/CHANGELOG.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../ja/CHANGELOG.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#primeros-pasos"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;Todas las guías</a> › <a href="docs/README.md#pruebas">📊 Pruebas</a></sub></p>

**La versión 0.0.2 está en desarrollo. La última versión disponible para Windows x64 es la 0.0.1.**<br>
🛠️ [Código fuente y compilación](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · Archivos y pasos de compilación

- 📂 En la versión 0.0.2, elige Carpeta en la configuración del juego y selecciona la carpeta que contiene una sola edición. El lanzador lee los archivos `sce_sys/param.sfo` de las subcarpetas para identificar el juego, la actualización, la región y las versiones. Para la versión 1.00 basta con el juego base.
- 📦 Los archivos ZIP, 7z y RAR admiten dos niveles de anidamiento. Cada importación admite hasta 16 archivos comprimidos, 50 000 entradas y 8 GiB de datos descomprimidos en total.
- 🌐 El multijugador aún no está disponible. Su lanzamiento está previsto para 2027.

Las pruebas locales con los parámetros del SDK cubrieron las cuatro regiones, las entradas no válidas, la separación de perfiles y el inicio de PCSB00232 con la actualización 1.02. La instalación desde el catálogo aún no se ha probado.

En [RecompLauncher](https://recomplauncher.com/sdk), abre **Easy Setup** para Reclassified 0.0.2 y selecciona la carpeta del juego base. También puedes indicar una carpeta aparte con la actualización 1.02 de la misma región y el software oficial del sistema PS Vita 3.74, ya sea un archivo PUP original o una carpeta del sistema verificada.

Espera la confirmación de la importación. RecompLauncher importa los archivos seleccionados una sola vez durante la preparación. Pulsa **Play** para abrir Reclassified. Si omitiste el software del sistema, añádelo en Reclassified. Prepara los sombreadores e inicia el juego.

Puedes abrir Reclassified.exe directamente sin instalar RecompLauncher. Si inicias el programa directamente o eliges **Skip Easy Setup**, importa los archivos a mano en la configuración del juego. En Reclassified no tienes que seleccionar la carpeta de instalación de RecompLauncher.

Una vez confirmada la importación, el juego queda guardado en la biblioteca. Ya no necesitas la copia original para jugar. Puedes borrar los archivos de origen o la imagen del juego que estén fuera de la instalación. Guarda una copia de seguridad para reinstalar el juego.

Conserva toda la instalación de Reclassified, incluidos los datos. El inicio directo usa `Data` y el inicio desde [RecompLauncher](https://recomplauncher.com/sdk) usa `recompdata`. Los perfiles no se transfieren automáticamente entre estas carpetas.

La inclusión en el catálogo de [RecompLauncher](https://recomplauncher.com/sdk) está pendiente de confirmación.

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

## 2026-12-31

**Novedades · 0.0.1** · [Versiones](https://github.com/VasyanVC/Reclassified/releases)

<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1, la primera versión para <a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64, se publicó el 31 de diciembre de 2026. Crea un perfil con ajustes predeterminados de pantalla, gráficos, sonido, controles e interfaz. Revísalos uno a uno o pasa directamente a la preparación del juego. Prepara los archivos y los sombreadores y juega sin conexión. El lanzador admite ocho idiomas y guarda los perfiles y las partidas en la carpeta Data de forma predeterminada.

**Versión 0.0.1** · [Novedades en PC](../../docs/guide/es.md#diferencias-entre-la-versión-para-pc-y-la-original-de-ps-vita) · [Qué ZIP descargar](../../docs/guide/es.md#versiones-publicadas-código-fuente-y-lanzadores-de-terceros) · [Verificar SHA-256](../../docs/guide/es.md#certificados-firmas-digitales-y-verificación-de-archivos)

🛠️ **Inicio rápido**

- El lanzador detecta la región y la versión de tu copia y selecciona automáticamente el ejecutable de <a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> correspondiente, ya compilado. No hace falta compilar el código del juego en tu equipo.
- Para instalar el software de <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74 automáticamente desde <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a>, elige la opción de descarga. También puedes seleccionar un archivo PUP original o una carpeta del sistema 3.74 ya preparada. El lanzador comprueba el tamaño y el hash SHA-256 del PUP o los tres archivos necesarios de la carpeta. Aún no se admiten otras versiones.
- Para importar el juego y la actualización a la vez, selecciona la carpeta que contiene <code>app0</code> y <code>patch0</code>. Ambos deben tener el mismo ID de título. Para la versión 1.00 basta con <code>app0</code>. El entrenamiento requiere la actualización 1.02.
- Espera a que termine la importación. Si el lanzador te lo pide, prepara los sombreadores para tu tarjeta gráfica y selecciona «Jugar».

<sub>Resultados de una compilación anterior. Las pruebas de inicio de esta versión se registran por separado.</sub>

En el equipo de prueba con Windows se verificaron la extracción, la integridad de los archivos, la creación de perfiles, las dos rutas de configuración y el inicio sin conexión. Falta probar un equipo con 8 GB de RAM y una instalación limpia.

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Temas relacionados del lanzador</strong></summary>

Abre la sección de información del lanzador y elige una categoría o usa los enlaces para leer los mismos temas aquí.

- 🖥️ **<a href="../../docs/guide/es.md#02-compatibilidad-y-rendimiento">02 Compatibilidad y rendimiento</a>** — <a href="../../docs/guide/es.md#rendimiento-y-tiempo-por-fotograma">Rendimiento y tiempo por fotograma</a>
- 📦 **<a href="../../docs/guide/es.md#03-configuración-e-inicio">03 Configuración e inicio</a>** — <a href="../../docs/guide/es.md#shaders-caché-y-preparación-para-el-inicio">Shaders, caché y preparación para el inicio</a>
- 🎮 **<a href="../../docs/guide/es.md#04-ajustes-del-juego-en-pc">04 Ajustes del juego en PC</a>** — <a href="../../docs/guide/es.md#supervisión-e-interpretación-de-métricas">Supervisión e interpretación de métricas</a>
- 👤 **<a href="../../docs/guide/es.md#06-perfil-y-progreso">06 Perfil y progreso</a>** — <a href="../../docs/guide/es.md#tiempo-de-juego-y-estadísticas">Tiempo de juego y estadísticas</a>

</details>

[Compatibilidad actual](README.md#compatibilidad) · [Antes de cambiar de versión](docs/Installation.md#actualizaciones) · [Qué significa cada comprobación](docs/Editions.md#cómo-leer-los-resultados)

[Regresiones abiertas](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Añadir un comentario de seguimiento a una incidencia](docs/Reports.md#copiar-un-comentario-de-seguimiento) · [Cómo verificar los cambios recientes](docs/Feedback.md#mejoras-recientes-que-conviene-comprobar) · [Qué falta por probar](docs/Feedback.md#límites-conocidos-y-pruebas-pendientes)

## Resultados de las pruebas

> **Verificado por el desarrollador** · El desarrollador completó todas las misiones y volvió a jugarlas sin encontrar errores que impidieran avanzar. La vibración funcionó en los mandos que probó el desarrollador. El juego funcionó en todas las configuraciones de PC que probó el desarrollador. Las pruebas de juego del desarrollador y las mediciones de rendimiento se realizaron por separado.

[Vibración](docs/ROADMAP.md#5-probar-la-vibración-de-un-mando-físico) · [Nuevas partidas completas por edición](docs/ROADMAP.md#6-completar-el-juego-en-cada-región)

**Resultados en la fecha de la prueba** · 29 de diciembre de 2026 · Lanzador para <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · Versión interna 0.0.1

| Área | Verificado localmente | Comprobaciones restantes |
| --- | --- | --- |
| [Inicio del juego](docs/Editions.md#comprobaciones-de-inicio) | Las 30 pruebas de inicio de las cuatro ediciones llegaron al fotograma 489 y volvieron al lanzador. En cada prueba se usaron los archivos de datos correspondientes a la versión 1.00 o 1.02. | Misiones jugables y partidas completas en cada versión |
| [Selección de archivos](docs/Installation.md#3-importa-el-juego) | Los mismos 40 ejemplos de metadatos dieron resultados coherentes en carpetas y archivos ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z y <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Las 44 pruebas de selección de archivos en <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows incluyeron rutas con caracteres cirílicos y japoneses. | Otros métodos y herramientas de compresión |
| [Actualizaciones del juego](docs/Installation.md#3-importa-el-juego) | Se instaló el juego base japonés desde archivos ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z y <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 de un solo volumen. Se aplicó la actualización 1.02 correspondiente en el mismo formato y se verificó la instalación tras cada reinicio. | Instalación de otras ediciones y de archivos PKG independientes |
| [Primer inicio después de una actualización](docs/Editions.md#comprobaciones-de-inicio) | En una prueba aparte con ZIP, el lanzador instalado preparó los shaders, ejecutó la versión 1.02 con los archivos actualizados y registró una sesión al volver. | Completar una misión tras la actualización |
| [Perfiles](docs/Profiles.md#reanudar-la-configuración-del-perfil) | Al cambiar de perfil se bloquearon las solicitudes pendientes de restablecimiento, eliminación y cambio de edición del perfil anterior. La configuración interrumpida se reanudó tras reiniciar. | Pruebas de migración más amplias con perfiles más antiguos |
| [Preajustes de color](docs/PLAYER.md#preajustes-de-color) | Se comprobaron Deshacer, Cancelar y Restablecer, además de la reutilización de espacios tras reiniciar. Se simularon respuestas perdidas y cambios en conflicto. | Más perfiles importados de versiones anteriores |
| [Interfaz](docs/PLAYER.md) | Se probaron doce pantallas en ocho idiomas y cinco tamaños de ventana. En las 120 comprobaciones de códigos QR de Información, el destino coincidió con el previsto. | Más pantallas, mandos físicos y revisión lingüística |
| [Buscar en la guía](docs/PLAYER.md#buscar-en-la-guía-del-lanzador) | Se buscaron los 113 títulos en ocho idiomas con dos tamaños de ventana. Se comprobaron el título visible, los atajos de teclado y los temas que seguían abiertos tras borrar la búsqueda. | Más métodos de entrada y lectores de pantalla |
| [Panel de colaboradores](docs/Projects.md#panel-de-colaboradores) | Se revisó la lista pública y se probaron la búsqueda, el desplazamiento y la reconexión con entradas simuladas. | Próximos cambios en la lista real de colaboradores |
| [Verificación de la versión](docs/Installation.md#actualizaciones) | Tras simular la pérdida de una respuesta, la siguiente solicitud se completó y el lanzador indicó el estado de la versión local. Las respuestas remotas se simularon. Esta versión no tiene una fuente de actualizaciones. | Comprobación completa de actualizaciones con una versión publicada |
| [Recursos](docs/Performance.md#uso-de-recursos-del-lanzador) | Se comparó el uso de CPU y memoria privada en el mismo PC y se repitió la prueba de minimizar y restaurar la ventana. | Un PC con 8 GB y sesiones más largas |

Las 30 pruebas de inicio usaron archivos locales preparados y perfiles de prueba independientes. Para las pruebas de importación se usaron otra copia de la edición japonesa y componentes del sistema ya verificados. Los archivos ZIP y <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 se crearon sin compresión y los archivos <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z, con compresión.

- **Comprobaciones del firmware** · El lanzador vuelve a comprobar el archivo seleccionado antes de instalarlo. Para [verificar el software del sistema](docs/Installation.md#4-configura-el-software-del-sistema) se necesita un archivo PUP oficial de <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony sin modificar. El objetivo es admitir la versión 3.74 o posterior. Esta compilación solo acepta la 3.74.
- Rendimiento con <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · Las [nuevas pruebas con el equipo enchufado](docs/Performance.md#nuevas-pruebas-con-el-equipo-enchufado) dieron resultados dispares. En una [prueba independiente de la misión 7](docs/Performance.md#repetibilidad-de-los-resultados-de-la-misión-7), las dos últimas ejecuciones promediaron 15,53 FPS. Ninguna mantuvo 60 FPS.

**Resultados en la fecha de la prueba** · Versión privada de desarrollo · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · Resumen de las pruebas del 15 de diciembre de 2026

| Área | Observado en la versión de prueba | Aspectos pendientes |
| --- | --- | --- |
| Campaña | Se ejecutó la Operación 1 en PCSB00232 con la actualización 1.02. En otra [prueba con <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon](docs/Performance.md#pruebas-de-campaña-con-radeon) se tomaron muestras al inicio de diez misiones. | Completar toda la campaña |
| Ediciones | Se verificaron los archivos del paquete de las ocho combinaciones de edición y versión | Partidas completas en las distintas regiones |
| Entrada | Uso del teclado y el ratón en una misión y detección de <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Vibración física, controles de movimiento y una partida completa con mando |
| Ajustes | Tras reiniciar, el juego y el lanzador conservaron el campo de visión, el volumen y el modo de pantalla | Pruebas con más pantallas y equipos |
| Superposición | Se confirmó que el lanzador reflejaba un cambio de asignación realizado en el juego | Otros mandos físicos y diseños personalizados |
| Rendimiento | Se alternó entre las cinco vistas de supervisión y la opción Desactivado | Rendimiento en distintos equipos |
| Trofeos locales | Se obtuvo un trofeo de bronce y se confirmó que se conservaba tras reiniciar | Todas las condiciones para obtener trofeos |
| Audio | Pruebas para silenciar por separado las voces, los efectos y la música del menú | Calidad del sonido a lo largo del juego |

[Comparar mediciones](docs/Comparison.md) · [Cómo interpretar las comprobaciones del paquete](docs/Editions.md#cómo-leer-la-tabla)

## 2026-12-29

- [Preparar juego](docs/Installation.md) ahora distingue cuatro estados. Puede faltar el juego o el software del sistema, estar en curso la preparación de los shaders o estar el juego listo para iniciarse. Una instalación incompleta del firmware ya no figura como lista.
- La [selección de archivos](docs/Installation.md#3-importa-el-juego) ahora comprueba cada juego base y cada actualización del archivo comprimido antes de aceptarlo. Atrás y Siguiente siguen disponibles si se interrumpe un paso del asistente de configuración.
- La [recuperación de perfiles y archivos](docs/Profiles.md) mantiene separadas las configuraciones incompletas y los perfiles terminados. Al actualizar el jugador activo se invalida cualquier confirmación previa de otro jugador. Las exportaciones existentes están protegidas contra sobrescrituras accidentales.
- La [pantalla de inicio](docs/Projects.md#panel-de-colaboradores) mantiene visibles el panel de colaboradores y el aviso del modo multijugador al abrir el menú de la cuenta. Un error de actualización de la lista tiene su propio mensaje, distinto del que indica que está vacía.
- El indicador de progreso de la [música del menú](docs/PLAYER.md#música-del-menú) se actualiza con menos frecuencia cuando está silenciada. Si la carga falla tras un periodo de silencio, al reintentar se conserva la posición en la pista. Al desplazarte por la pista con la pantalla táctil, solo el primer dedo controla la vista previa. Si cancelas el arrastre, se conserva la posición original.
- Para hacer más cambios en los [ajustes](docs/PLAYER.md#guardar-cancelar-y-restablecer), debes esperar a que termine el guardado o la cancelación en curso. Si cambias de idioma al volver al menú, ahora se guarda tu elección.
- En [Pantalla](docs/PLAYER.md#preajustes-de-color) ya puedes deshacer un cambio de nombre sin perder un ajuste de color anterior. Al cancelar al salir, se liberan los espacios que solo ocupaban los preajustes sin guardar.
- Los [nombres personalizados](docs/Profiles.md#reanudar-la-configuración-del-perfil) se mantienen tal como los escribiste al cambiar de idioma, aunque un apodo o el nombre de un preajuste coincida con un comando del menú.
- Si el lanzador no recibe la confirmación de guardado de un [diseño del HUD](docs/PLAYER.md#editor-del-hud), ahora comprueba el preajuste guardado. La prueba de vibración también bloquea los clics repetidos mientras espera una respuesta.
- [Información](docs/Projects.md#desarrollador) incluye el perfil del desarrollador, las [herramientas de IA y sus funciones](docs/AI.md#herramientas-y-responsabilidades), las opciones de apoyo y las limitaciones actuales en los ocho idiomas del lanzador. Los [resultados de búsqueda](docs/PLAYER.md#buscar-en-la-guía-del-lanzador) mantienen visible el título seleccionado mientras se carga una licencia extensa. Las notas de versión conservan su redacción original.
- Esta versión solo permitía jugar en local. Consulta el [plan actual para el modo multijugador](docs/ROADMAP.md#multijugador).

## 2026-12-15

### Comparaciones repetibles

- Se hizo una [prueba de la pantalla de título](docs/Performance.md#impacto-de-la-superposición-en-el-rendimiento) con dos intervalos de medición por estado y una [comprobación de la transición del lanzador al juego](docs/Performance.md#mediciones-del-lanzador) por separado. Consulta la [guía de comparación](docs/Comparison.md) para repetir las pruebas.

### Mediciones del lanzador y de la superposición

- El lanzador carga cuatro imágenes de ayuda cuando se necesitan. Las pruebas en modo de escritorio y compacto incluyeron el texto de las licencias, la navegación y el inicio.
- Las [mediciones antes y después del cambio](docs/Performance.md#impacto-de-la-superposición-en-el-rendimiento) abarcan el uso de CPU y memoria residente en la pantalla de título. La prueba de rendimiento de la escena que aparece más arriba en esa página usó otra versión.

### Controles de la superposición y del perfil

- El lanzador reflejó el cambio del atajo de la superposición realizado durante la partida.
- Las indicaciones del teclado y el mando reflejan el atajo guardado. El volumen general predeterminado es ahora del 100% en las configuraciones nuevas. Se conservan los valores de volumen elegidos expresamente.
- La prueba del lanzador en modo compacto cubrió la asignación y restauración del atajo, la visualización de los trofeos y la navegación. Se comprobaron por software 26 posiciones de botones y los gatillos del mando. Estas pruebas no miden la vibración física ni la detección de movimiento.
- Resultados de una compilación anterior. Las pruebas de inicio de esta versión se registran por separado. Los seis ejecutables del entorno de ejecución coincidieron con los incluidos en el paquete. Estas comprobaciones no amplían las pruebas de misiones a otras ediciones.

## 2026-12-14

- El lanzador selecciona automáticamente el ejecutable ya compilado que corresponde al ID del título y a la versión del juego.
- **Operación 1** — se probó PCSB00232 1.02 con un perfil aislado. Se comprobaron el teclado y el ratón, el atajo de la superposición y los cambios de pantalla.
- **Persistencia del perfil** — tras reiniciar, se comprobaron el campo de visión, el volumen y el modo de pantalla en el lanzador y en el juego.
- **Sonido** — se capturó la salida de audio de <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows al silenciar por separado los diálogos, los efectos y la música del menú. Aún no se ha evaluado la calidad percibida al escuchar.
- **Supervisión** — se probaron FPS, Detallado, Ritmo de fotogramas, Sistema, Compacto y Desactivado. Se comprobó que la indicación del atajo desaparecía mientras el indicador seguía visible.
- **Trofeos** — se confirmó que un trofeo de bronce obtenido sin conexión se conservaba tras reiniciar.
- **Práctica** — en 14 sesiones automatizadas se observaron siete de los ocho efectos probados. No se pudo confirmar la protección de los aliados.

El archivo del repositorio contiene el código fuente y la documentación. Descarga el lanzador listo para usar desde [Releases](https://github.com/VasyanVC/Reclassified/releases). · [Versiones](https://github.com/VasyanVC/Reclassified/releases)
