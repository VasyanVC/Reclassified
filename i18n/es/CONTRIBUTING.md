# Cómo contribuir a Reclassified

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Selecciona un idioma</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/CONTRIBUTING.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../CONTRIBUTING.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../de/CONTRIBUTING.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../fr/CONTRIBUTING.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CONTRIBUTING.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../it/CONTRIBUTING.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../pl/CONTRIBUTING.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../ja/CONTRIBUTING.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#primeros-pasos"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;Todas las guías</a> › <a href="docs/README.md#documentación-de-referencia-del-proyecto">🛠️ Cómo contribuir</a></sub></p>

**La versión 0.0.2 está en desarrollo. La última versión disponible para Windows x64 es la 0.0.1.**<br>
🛠️ [Código fuente y compilación](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · Archivos y pasos de compilación

Las pruebas locales con los parámetros del SDK cubrieron las cuatro regiones, las entradas no válidas, la separación de perfiles y el inicio de PCSB00232 con la actualización 1.02. La instalación desde el catálogo aún no se ha probado.

Describe el cambio, la versión afectada, los pasos para reproducir el problema y los resultados de las pruebas. Excluye del parche los archivos generados, los perfiles, las credenciales y los datos del juego.

El código fuente del lanzador, el recompilador y el entorno de ejecución está en src. La compilación completa requiere otras dependencias y archivos locales. El repositorio no incluye el juego, el firmware ni las claves.

Para compilar la versión preliminar 0.0.2 también necesitas el ZIP original de Windows de la versión 0.0.1. Contiene los recursos y los ejecutables precompilados.

En [RecompLauncher](https://recomplauncher.com/sdk), abre **Easy Setup** para Reclassified 0.0.2 y selecciona la carpeta del juego base. También puedes indicar una carpeta aparte con la actualización 1.02 de la misma región y el software oficial del sistema PS Vita 3.74, ya sea un archivo PUP original o una carpeta del sistema verificada.

Espera la confirmación de la importación. RecompLauncher importa los archivos seleccionados una sola vez durante la preparación. Pulsa **Play** para abrir Reclassified. Si omitiste el software del sistema, añádelo en Reclassified. Prepara los sombreadores e inicia el juego.

Puedes abrir Reclassified.exe directamente sin instalar RecompLauncher. Si inicias el programa directamente o eliges **Skip Easy Setup**, importa los archivos a mano en la configuración del juego. En Reclassified no tienes que seleccionar la carpeta de instalación de RecompLauncher.

Una vez confirmada la importación, el juego queda guardado en la biblioteca. Ya no necesitas la copia original para jugar. Puedes borrar los archivos de origen o la imagen del juego que estén fuera de la instalación. Guarda una copia de seguridad para reinstalar el juego.

Conserva toda la instalación de Reclassified, incluidos los datos. El inicio directo usa `Data` y el inicio desde [RecompLauncher](https://recomplauncher.com/sdk) usa `recompdata`. Los perfiles no se transfieren automáticamente entre estas carpetas.

**Solo para desarrolladores que prueben una compilación local.** En RecompLauncher, activa Developer tools en Settings → Developers. En Add a build, selecciona la carpeta de salida que contiene Reclassified.exe y recomplauncher.json.

La inclusión en el catálogo de [RecompLauncher](https://recomplauncher.com/sdk) está pendiente de confirmación.

El código original de Reclassified y las herramientas de automatización de la documentación se distribuyen bajo [GPL-3.0-only](../../LICENSE). Los componentes de terceros conservan sus licencias. No se otorgan derechos sobre el juego, el firmware, las ilustraciones ni las marcas.

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Temas relacionados del lanzador</strong></summary>

Abre la sección de información del lanzador y elige una categoría o usa los enlaces para leer los mismos temas aquí.

- 🚀 **<a href="../../docs/guide/es.md#01-resumen-y-primeros-pasos">01 Resumen y primeros pasos</a>** — <a href="../../docs/guide/es.md#diagnosticar-y-comunicar-errores">Diagnosticar y comunicar errores</a>
- ⚖️ **<a href="../../docs/guide/es.md#09-derechos-y-condiciones">09 Derechos y condiciones</a>** — <a href="../../docs/guide/es.md#cómo-colaborar">Cómo colaborar</a> · <a href="../../docs/guide/es.md#informes-vídeos-y-complementos">Informes, vídeos y complementos</a>

</details>

[Resumen](README.md) · [Historial de pruebas](CHANGELOG.md)

## Cómo colaborar

📝 [Comentarios sobre la documentación](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · 🔒 [Política de seguridad](SECURITY.md) · 🗺️ [Hoja de ruta del desarrollo](docs/ROADMAP.md)

Si falta una explicación, hay un error en la tabla de compatibilidad o un enlace no funciona, usa Issues → New issue. Escribe en inglés. Busca primero en los informes existentes.

> [!CAUTION]
> 🔒 Para informar de una vulnerabilidad, pide primero al desarrollador un canal privado. No publiques detalles confidenciales en incidencias ni debates. [Seguridad de los pagos](SECURITY.md#seguridad-de-los-pagos)

Incluye un enlace a la sección afectada, explica el problema y propón una corrección. Para consultas de compatibilidad, indica solo el ID del título y la versión. No subas archivos del juego, claves, firmware, perfiles, capturas de pantalla con información personal ni registros sin censurar.

Si propones cambios en la documentación mediante una pull request, usa enlaces relativos, mantén sincronizados el resumen y la hoja de ruta y comprueba el README en un teléfono y en un ordenador. Distingue los resultados observados de la compatibilidad prevista.

## Confirmar un error sin escribir código

**Versión portátil 0.0.1 · 31 de diciembre de 2026** · Compara el primer inicio en una carpeta nueva con el segundo inicio usando el mismo perfil. Tras el traslado, comprueba que se conserven el idioma, el avatar y el progreso.

📦 [Instalación](docs/Installation.md) · 🛟 [Ayuda con el inicio](SUPPORT.md)

Empieza por los [errores abiertos](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug). Si tienes acceso autorizado a una versión, consulta el informe original para identificar la edición, la versión y la escena exactas. Omite cualquier paso que pueda provocar una pérdida de datos. Responde en el hilo original con uno de estos resultados.

| Resultado | Qué añadir |
| --- | --- |
| Se observó | Compilación, ID del título, versión del juego, intentos y primera diferencia visible |
| No se observó | Los mismos datos y cualquier diferencia de configuración o de hardware |
| No se pudo probar | Menciona el impedimento solo si ayuda a aclarar el informe |

Que el error no se reproduzca una vez no demuestra que esté corregido. Si propones cambios en la documentación o un futuro parche, cita el número de la incidencia en la pull request. [Guía para enviar informes](docs/Reports.md).

## Clasificar informes y sugerencias

Usa bug para comportamientos inesperados, enhancement para funciones nuevas y documentation para las guías. Revisa [todas las incidencias](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) antes de agrupar duplicados. Que una propuesta reciba muchos comentarios no significa que se vaya a implementar. Cuando se incorpore una corrección, anota la versión afectada y las condiciones de prueba en el [historial de pruebas](CHANGELOG.md).

Para generar las notas de versión, <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub agrupa las pull requests integradas según sus propias etiquetas. Aplica la etiqueta pertinente tanto a la pull request como a la incidencia. Si el cambio abarca varias categorías, elige la que refleje su efecto principal en el usuario. Distingue los resultados de pruebas privadas de las afirmaciones sobre versiones públicas.

## Preparar los filtros de incidencias

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub solo aplica etiquetas existentes. En la rama predeterminada, quien mantenga el proyecto puede abrir Actions → Prepare issue labels → Run workflow y dejar seleccionada la opción Preview. El resumen enumera las etiquetas existentes y las que faltan. Preview solo tiene acceso de lectura.

Elige Create missing en otra ejecución manual para añadir las etiquetas que faltan. Este modo necesita permiso de escritura en las incidencias. No cambia el nombre ni el color de las etiquetas existentes, no las elimina ni modifica incidencias anteriores. Si la ejecución se interrumpe, vuelve a usar Preview antes de reintentar. Los envíos de los jugadores no activan ningún flujo de trabajo.

Si Actions no está disponible, crea a mano las etiquetas que falten según la [lista de etiquetas](../../.github/labels.py). Incluso sin ellas, los jugadores pueden buscar en el [registro por título o síntoma](docs/Reports.md#buscar-un-informe-existente).

## Revisar un cambio en la documentación

| Revisión en <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub | Qué verificar |
| --- | --- |
| 📝 **Files changed** | Comprueba la redacción y el alcance. Si la lista de comprobación se genera automáticamente, revisa tanto el [generador](../../.github/setup_cards.py) como el resultado. |
| 👁️ **Vista previa de Markdown** | Abre el archivo en la rama propuesta. Despliega cada sección modificada y comprueba que las tablas, las listas y los bloques de código terminen donde corresponde. |
| 🔗 **Navegación por la guía** | Empieza en [Todas las guías](docs/README.md), sigue el enlace modificado y vuelve con el enlace de la parte superior. Si se trata de un formulario de incidencias, verifica la guía enlazada y los nombres exactos de las opciones. |
| 🌐 **Traducciones del lanzador** | Identifica el [tema de Información](docs/Information.md#secciones) por su sección y su finalidad. Comprueba que los requisitos previos, las advertencias, los números de versión y los pasos coincidan en los ocho idiomas. Actualiza las ocho guías y usa los nombres de menú que aparecen en cada idioma. |

Si la corrección depende de una vista concreta, indica la página, la sección y el ancho de pantalla que comprobaste. Evita adjuntar capturas privadas.

Abre la pestaña Checks de la pull request y consulta Documentation checks. Esta tarea verifica las rutas relativas, los títulos y los destinos de los avisos sobre componentes. También comprueba los requisitos de firmware indicados, los enlaces a los formularios de incidencias y los 24 kits de instalación sin conexión con sus manifiestos <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Quienes mantienen el proyecto también pueden ejecutarla desde Actions en la rama predeterminada. Superarla no confirma el funcionamiento del juego, la disponibilidad de sitios externos ni las condiciones de las licencias.

## Mantener las tablas con función de búsqueda

En [Compatibility.csv](docs/Compatibility.csv), respeta el orden de las ediciones del README y coloca primero la versión base. Actualiza la [guía de ediciones](docs/Editions.md) cuando cambien los resultados documentados. Mantén independientes las columnas Paquete, Prueba del lanzador y Resultados de las pruebas de juego. Registra un inicio solo tras comprobar el ejecutable seleccionado, la sesión de juego y el regreso al mismo perfil. Registra una misión solo si has observado una partida. El flujo de documentación compara las ocho filas con las guías y verifica los seis grupos de entornos de ejecución.

En [Settings.csv](docs/Settings.csv), incluye una tarea por fila. Añade los términos que podría buscar un jugador, el menú y una acción concreta. Pon entre comillas los campos que contengan comas. El flujo de trabajo rechaza claves duplicadas, filas incompletas y prefijos de fórmulas de hoja de cálculo. Comprueba el ajuste en el lanzador antes de modificar su descripción.

## Mantener sincronizadas las instrucciones de configuración

Las [ocho listas de comprobación](docs/Setup.md) proceden de la tabla de compatibilidad y del [generador de listas](../../.github/setup_cards.py). Tras revisar un cambio en los registros de origen, ejecuta lo siguiente desde la raíz del repositorio e incluye la guía actualizada en la misma pull request.

```sh
python3 -I .github/setup_cards.py --write
python3 -I .github/setup_cards.py --check
```

La tarea de documentación rechaza las guías desactualizadas. El [flujo de trabajo manual](../../.github/workflows/setup.yml) recibe el ID del título, la versión y el formato de importación. Para archivos comprimidos, puedes indicar el tamaño descomprimido en bytes para añadir una [estimación del espacio temporal](docs/Installation.md#comprobar-el-espacio-necesario-para-el-archivo) al resumen y a la lista de comprobación. Mantén el límite de 8 GiB y la reserva de 256 MiB en consonancia con el importador. El paquete generado contiene exactamente cuatro archivos y se solicita conservarlo durante siete días. Los valores <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 corresponden a los archivos sin modificar del ZIP. Ninguna de las dos tareas requiere el juego, el firmware ni un perfil de usuario.

## Formularios de debate

La [guía de la comunidad](docs/Community.md) enlaza a tres categorías de <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Discussions. Para activar los formularios, habilita Discussions y configura Q&A con el formato de preguntas y respuestas e Ideas y Show and tell como debates abiertos. Los identificadores de las categorías en la URL deben coincidir con los nombres de los archivos de plantilla de la rama predeterminada. Las plantillas no crean categorías.

Si cambia el nombre del repositorio o algún identificador de categoría en la URL, actualiza a la vez los enlaces y el selector de incidencias. La comprobación de la documentación verifica los destinos locales. Tras publicar, comprueba los formularios en <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub.

## Comunidad

[Formatos de informe](docs/Community.md) · [Metodología de las pruebas de rendimiento](docs/Performance.md)

Busca primero informes similares en <a href="https://github.com/VasyanVC/Reclassified/issues"><picture><img src="../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues</a>. Indica las versiones del lanzador y del juego, el ID del título, los pasos para reproducir el problema y los resultados esperados y reales. No compartas partidas guardadas, datos personales, claves ni archivos del juego.

### Apoyo en Boosty

El apoyo es voluntario. Las [suscripciones](https://boosty.to/vasyanvc) y los [donativos puntuales](https://boosty.to/vasyanvc/donate) no afectan al acceso a las funciones, las actualizaciones ni las compilaciones. La lista es pública. Elige un alias que quieras compartir. No publiques recibos ni datos de pago. Consulta los precios actuales en <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.

🔐 **Quién actualiza la lista** · Cualquiera puede consultar y descargar la lista. Solo el titular de la cuenta del desarrollador puede editar el original. [<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Lista oficial · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Panel de colaboradores](docs/Projects.md#panel-de-colaboradores) · [<picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Suscripción mensual ↗](https://boosty.to/vasyanvc) · [₽ Donación puntual ↗](https://boosty.to/vasyanvc/donate) · [Seguridad de los pagos](SECURITY.md#seguridad-de-los-pagos)

## Fuentes y asistencia de IA

Reconoce la autoría del material reutilizado y enlaza su fuente y sus condiciones de uso. Si usaste IA, indica la herramienta y los archivos afectados y describe qué comprobaste personalmente. Incluye los pasos que no probaste. Omite instrucciones privadas, credenciales y datos del juego. Consulta las [pautas para contribuir](docs/AI.md#cómo-contribuir-con-ia).
