# Historial de pruebas

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../CHANGELOG.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/CHANGELOG.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/CHANGELOG.md) [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/CHANGELOG.md) **[<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](CHANGELOG.md)** [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/CHANGELOG.md) [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/CHANGELOG.md) [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/CHANGELOG.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#primeros-pasos) › [Todas las guías](docs/README.md) › [📊 Pruebas](docs/README.md#pruebas)</sub>

[Compatibilidad actual](README.md#compatibilidad) · [Antes de cambiar de versión](docs/Installation.md#actualizaciones) · [Qué significa cada comprobación](docs/Editions.md#cómo-leer-los-resultados)

[Regresiones abiertas](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Añadir un comentario de seguimiento a una incidencia](docs/Reports.md#copiar-un-comentario-de-seguimiento) · [Cómo verificar los cambios recientes](docs/Feedback.md#mejoras-recientes-que-conviene-comprobar) · [Qué falta por probar](docs/Feedback.md#límites-conocidos-y-pruebas-pendientes)

## Resultados de las pruebas

29 de diciembre de 2026 · Lanzador para <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · Versión interna 0.0.1

| Zona | Verificado localmente | Comprobaciones restantes |
| --- | --- | --- |
| [Inicio del juego](docs/Editions.md#comprobaciones-de-inicio) | Los 30 lanzamientos en cuatro ediciones alcanzaron el fotograma 489 y regresaron al lanzador. Cada ejecución utilizó los archivos de datos correspondientes a 1.00 o 1.02. | Misiones jugables y completos para cada versión |
| [Selección de archivos](docs/Installation.md#3-importa-el-juego) | Los mismos 40 ejemplos de metadatos dieron resultados consistentes en carpetas, ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z y <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Las selecciones de archivo 44 <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows incluyeron caminos cirílicos y japoneses. | Otros métodos de compresión y herramientas de archivo |
| [Actualizaciones del juego](docs/Installation.md#3-importa-el-juego) | Instalado el juego base japonés de ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z y <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 de un solo volumen. Aplica la actualización 1.02 en el mismo formato. Verificado la instalación después de cada reinicio. | Instalación desde otras ediciones y archivos independientes PKG |
| [Primer inicio después de una actualización](docs/Editions.md#comprobaciones-de-inicio) | En una prueba ZIP separada, el lanzador instalado preparó shaders, corrió 1.02 de los archivos actualizados y grabó una sesión a su regreso. | Una misión completa después de haber mejorado |
| [Perfiles](docs/Profiles.md#reanudar-la-configuración-del-perfil) | Un interruptor de perfil bloqueó el reseteo, la eliminación y los cambios de edición. La configuración interrumpida reanudó después de un reinicio. | Pruebas de migración más amplias con perfiles más antiguos |
| [Preajustes de color](docs/PLAYER.md#preajustes-de-color) | Revisado Deshacer, Cancelar, Reiniciar y reutilizar la tragaperras después de reiniciar. Simulado respuestas perdidas y ediciones en conflicto. | Más perfiles importados de versiones anteriores |
| [Interfaz](docs/PLAYER.md) | Doce pantallas a través de ocho idiomas y cinco tamaños de ventana. Todos los 120 QR cheques en Información coinciden con sus destinos. | Pantallas adicionales, controladores físicos y revisión de idiomas |
| [Buscar en la guía](docs/PLAYER.md#buscar-en-la-guía-del-lanzador) | Buscado por los 113 títulos en ocho idiomas en dos tamaños de ventana. Comprobó el título visible, los atajos del teclado y los temas abiertos después de limpiar la búsqueda. | Más métodos de entrada y lectores de pantalla |
| [Panel de colaboradores](docs/Projects.md#panel-de-colaboradores) | Comprobó la lista pública y probó búsqueda, desplazamiento y reconexiones con entradas simuladas. | Cambios en vivo futuros en la lista de partidarios |
| [Verificación de la versión](docs/Installation.md#actualizaciones) | Después de una respuesta perdida simulada, se completó la siguiente solicitud y el lanzador informó el estado de la versión local. simulamos respuestas remotas. Esta versión no tiene fuente de actualización. | Comprobación de actualización de extremo a extremo contra una versión real |
| [Recursos](docs/Performance.md#uso-de-recursos-del-lanzador) | Comparada CPU y memoria privada en el mismo PC y repetida la prueba de minimización y restauración. | Un 8 GB PC y sesiones más largas |

Los 30 cheques de inicio utilizaron archivos locales preparados y perfiles de prueba separados. Los cheques de importación utilizaron una copia separada de la edición japonesa y componentes del sistema verificados previamente. ZIP y <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 guardaron los archivos sin compresión. Los archivos <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z utilizaban compresión. El repositorio sólo contiene documentación y recursos del proyecto.

- **Controles de firmware** · El lanzador vuelve a comprobar un archivo seleccionado antes de la instalación. La [verificación del software del sistema](docs/Installation.md#4-configura-el-software-del-sistema) requiere un <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP oficial no modificado. El objetivo es 3.74 o más tarde. Esta versión acepta sólo 3.74.
- Rendimiento <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · Las pruebas enchufadas mostraron resultados mixtos. Una prueba separada Misión 7 promedió 15.53 FPS a través de las dos pruebas finales. Ni sostenido 60 FPS. · [Nuevas pruebas con el equipo enchufado](docs/Performance.md#nuevas-pruebas-con-el-equipo-enchufado) · [prueba independiente de la misión 7](docs/Performance.md#repetibilidad-de-los-resultados-de-la-misión-7)

Versión para el desarrollo privado · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · Prueba instantánea del 15 de diciembre de 2026

| Zona | Observado en la versión de prueba | Lo que queda abierto |
| --- | --- | --- |
| Campaña | La operación 1 funcionó en PCSB00232 con la actualización 1.02. Una [prueba <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon](docs/Performance.md#pruebas-de-campaña-con-radeon) separada muestra diez entradas de la misión. | Finalización de la campaña completa |
| Ediciones | Verificado los archivos de paquete utilizados por las ocho combinaciones de edición y versión | Full playthroughs across regions |
| Input | Teclado y ratón en una misión, detección <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Vibración física, entrada de movimiento y un juego completo del controlador |
| Ajustes | Volumen, campo de vista y modo de visualización persistió entre el juego y el lanzador después de reiniciar | Cobertura en más pantallas y PCs |
| Superposición | Confirmado que un cambio de unión en el juego apareció en el programa del lanzador | Otros controladores físicos y diseños personalizados |
| Desempeño | Interruptor entre cinco vistas de monitor y apagado | Desempeño en diferentes PCs |
| Trofeos locales | Ganó un trofeo de bronce y lo confirmó después de reiniciar | Cada condición de trofeo |
| Audio | Controles mudos independientes para voces, efectos y música de menú | Escuchar la calidad a lo largo del juego |

[Comparar mediciones](docs/Comparison.md) · [Cómo interpretar las comprobaciones del paquete](docs/Editions.md#cómo-leer-la-tabla)

## 2026-12-29

- La [configuración del juego](docs/Installation.md) ahora distingue un juego perdido, el software del sistema perdido, preparación de la sombra y un juego listo para empezar. Una instalación de firmware incompleta ya no cuenta como lista.
- La [selección de archivos](docs/Installation.md#3-importa-el-juego) ahora revisa cada juego base y actualiza en un archivo antes de aceptar la selección. Volver y Siguiente permanecer disponible después de un paso interrumpido en el asistente de configuración.
- La [recuperación de perfiles y archivos](docs/Profiles.md) mantiene la configuración inacabada separada de los perfiles completados. Refrescar al jugador activo invalida una confirmación previa para otro jugador. Las exportaciones existentes están protegidas contra el reemplazo accidental.
- La [pantalla de inicio](docs/Projects.md#panel-de-colaboradores) mantiene el tablero de soporte y el aviso multijugador visible cuando se abre el menú de la cuenta. Un refresco fallido tiene su propio mensaje, separado de una lista vacía.
- La música de menú actualiza el indicador de progreso menos a menudo con el sonido desactivado. Si la carga falla después de un período de silencio, volver a entrar ahora conserva su lugar en la pista. Cuando buscas con tacto, solo el dedo primero controla la vista previa. Cancelar un arrastre mantiene su posición original. · [Música del menú](docs/PLAYER.md#música-del-menú)
- Los [ajustes](docs/PLAYER.md#guardar-cancelar-y-restablecer) esperan un guardado pendiente o cancelación antes de que usted pueda hacer más cambios. Cambiar idiomas a medida que vuelvas al menú ahora ahorra tu elección.
- Mostrar ahora te permite deshacer un renombre sin perder un ajuste de color anterior. Cancelación en las ranuras libres de salida utilizado sólo por presets sin salveda. · [Pantalla](docs/PLAYER.md#preajustes-de-color)
- Los [nombres personalizados](docs/Profiles.md#reanudar-la-configuración-del-perfil) permanecen cuando usted los ingresó cuando cambia idiomas, incluso si un nombre de apodo o nombre predeterminado coincide con un comando de menú.
- Los diseños HUD ahora comprueban el preset guardado si el lanzador pierde la confirmación de guardado. La prueba de vibración también bloquea los clics duplicados mientras espera una respuesta. · [Diseños del HUD](docs/PLAYER.md#editor-hud)
- La [información](docs/Projects.md#desarrollador) incluye el perfil del desarrollador, las herramientas AI y sus funciones, las opciones de soporte y las limitaciones de características actuales en los ocho idiomas del lanzador. Los resultados de la búsqueda ahora mantienen el título seleccionado visible cuando una licencia larga carga. Las notas de la versión conservan su redacción original. · [Herramientas AI y sus roles](docs/AI.md#herramientas-y-responsabilidades) · [resultados de búsqueda](docs/PLAYER.md#buscar-en-la-guía-del-lanzador)
- Esta versión solo soportaba el juego local. Vea el plan multijugador actual. · [actual plan multijugador](docs/ROADMAP.md#multijugador)

## 2026-12-15

### Comparaciones repetibles

- Prueba de la pantalla del título con dos ventanas por estado y un control de la entrega del lanzador separado. Vea la [guía de comparación](docs/Comparison.md) para repetir los cheques. · [Prueba de la pantalla de título](docs/Performance.md#impacto-de-la-superposición-en-el-rendimiento) · [comprobación de la transición del lanzador al juego](docs/Performance.md#mediciones-del-lanzador)

### Mediciones del lanzador y de la superposición

- El lanzador carga cuatro imágenes de ayuda a la demanda. Los controles de escritorio y compactos incluyeron texto de licencia, navegación y puesta en marcha.
- [Antes y después de las mediciones](docs/Performance.md#impacto-de-la-superposición-en-el-rendimiento) cubren CPU y la memoria residente en la pantalla del título. El parámetro de referencia de escena más allá de esa página utilizó una versión diferente.

### Controles de la superposición y del perfil

- El lanzador reflejó un cambio a la unión de superposición hecha en el juego.
- Límites de teclado y controlador reflejan el atajo guardado. El volumen maestro predeterminado es ahora 100% para nuevas configuraciones. Se conservan opciones de volumen explícitas existentes.
- La prueba de lanzamiento compacta cubrió la captura y restauración de atajos, la visualización de trofeos y la navegación. Pruebas de entrada de software comprobadas 26 botones de controlador ranuras y disparadores. No miden la vibración física ni la sensibilidad del movimiento.
- Las seis versiones en tiempo de ejecución coincidieron con sus contrapartes empaquetadas. Estos cheques no expanden la cobertura de la misión a otras ediciones.

## 2026-12-14

- **Integridad del paquete** — seis ejecutables <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows coincidieron con s<picture><img src="../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;us correspondientes salidas de la versión. Cuatro ejecutables dedicados cubren 1.00. Dos ejecutables cubren 1.02 para las cuatro ediciones, una para el US y otra compartida por los tres restantes.
- **Operación 1** — probada PCSB00232 1.02 con un perfil aislado. Teclado y ratón, el acceso directo y los cambios de visualización.
- Permanencia del perfil: campo de visión, volumen y modo de visualización verificados a través del lanzador y juego después de un reinicio.
- **Sonido** — capturada salida de audio <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows mientras se muting diálogo, efectos y música de menú por separado. La calidad de escucha subjetiva sigue sin evaluarse.
- Monitoreo — comprobada FPS, detallada, estimulación del fotograma, sistema, compacto y apagado. Verificado que el atajo insinuó mientras el monitor se mantuvo visible.
- **Trofeos** — confirmó que un trofeo de bronce ganado durante el juego fuera de línea permaneció después de reiniciar.
- **Práctica** — 14 sesiones escritas produjeron evidencia para siete de ocho efectos probados. El efecto de protección aliada no fue confirmado.

Este registro de registros cambia a versiones internas. Todavía no hay versión pública.
