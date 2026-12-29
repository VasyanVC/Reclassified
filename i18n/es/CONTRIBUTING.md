# Comentarios sobre la documentación

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../CONTRIBUTING.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/CONTRIBUTING.md) **[<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](CONTRIBUTING.md)** [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/CONTRIBUTING.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#primeros-pasos) › [Todas las guías](docs/README.md) › [🛠️ Cómo contribuir](docs/README.md#documentación-de-referencia-del-proyecto)</sub>

[Sinopsis](README.md) · [Historial de pruebas](CHANGELOG.md)

Problemas de uso → Nuevo problema para una explicación perdida, entrada de compatibilidad incorrecta o enlace roto. Por favor escriba en inglés. Busque primero los informes existentes.

Enlace a la sección afectada, explique el problema y sugiera una corrección. Para preguntas de compatibilidad, incluya sólo el ID del título y la versión. No subir archivos de juego, claves, firmware, perfiles, capturas de pantalla que contengan información personal o registros no editados.

Para una solicitud de extracción de documentación, utilice enlaces relativos, mantenga el resumen y hoja de ruta en sincronización y compruebe el README en un teléfono y escritorio. Mantenga los resultados observados separados del apoyo planificado.

## Confirmar un error sin escribir código

Comienza con los [bichos abiertos](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug). Si ha autorizado el acceso a una versión, compruebe el informe original para la edición exacta, versión y escena. Skip any step that risks data loss. Responder al hilo original con uno de estos resultados.

| Resultado | Qué añadir |
| --- | --- |
| Observados | Construcción, ID del título, versión del juego, intentos y primera diferencia visible |
| No se observó | Mismos detalles más cualquier diferencia en configuración o hardware |
| Incapaz de probar | Mencione un bloqueador sólo si usted puede aclarar el informe |

Un intento infructuoso no establece una solución. Para los cambios en la documentación o un parche futuro, consulte el número de problema en la solicitud de tirada. Guía de presentación de informes. · [Guía para enviar informes](docs/Reports.md)

## Clasificar informes y sugerencias

Use bug para comportamiento inesperado, mejora para nuevas capacidades y documentación para guías. Revise todos los problemas antes de fusionar duplicados. Una propuesta con muchos comentarios no está programada automáticamente. Cuando una solución aterriza, registre la versión afectada y las condiciones de prueba en la historia de la prueba. · [todas las incidencias](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) · [historial de pruebas](CHANGELOG.md)

Grupos <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub fusionaron las solicitudes de tiradas por sus propias etiquetas para las notas de liberación generadas. Aplicar la etiqueta pertinente a la solicitud de tirada, así como el problema. Si un cambio abarca categorías, utilice el impacto principal del usuario. Mantenga los resultados de prueba privados separados de las reclamaciones de liberación pública.

## Preparar los filtros de incidencias

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub sólo aplica etiquetas que ya existen. En la rama predeterminada, un encargado puede abrir Acciones → Preparar etiquetas de emisión → Ejecutar flujo de trabajo y salir Previsualmente seleccionado. El resumen enumera las etiquetas existentes y faltantes. La vista previa sólo ha leído el acceso.

Elija Crear perdido en una ejecución manual separada para añadir etiquetas perdidas. Este modo necesita permiso para escribir problemas. Nunca renombra, recolora o elimina las etiquetas existentes y no cambia los problemas antiguos. Si una carrera se detiene en parte, previsualice de nuevo antes de volver a intentarlo. No hay flujo de trabajo en una presentación de jugadores.

Si las acciones no están disponibles, cree los nombres perdidos manualmente de la [lista de etiquetas](../../.github/labels.py). Sin estas etiquetas, los jugadores todavía pueden buscar el [rastreador por título o síntoma](docs/Reports.md#buscar-un-informe-existente).

## Revisar un cambio en la documentación

| Valoración en <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub | Qué verificar |
| --- | --- |
| 📝 **Los archivos cambiaron** | Para una lista de verificación generada, revise el [generador](../../.github/setup_cards.py) junto con la salida. |
| 👁️ **Rendered Markdown** | Abra el archivo en la rama propuesta. Amplíe cada sección editada y compruebe que las tablas, listas y bloques de código terminan donde está previsto. |
| 🔗 **Navegación de lectura** | Comience en [Todas las guías](docs/README.md), siga el enlace editado, y luego vuelva a usar el pie de página. Para un formulario de incidencias, verifique la guía enlazada y los nombres exactos de las opciones. |
| 🌐 **Traducciones de lanzadores** | Coincide con el tema de la información por su sección y propósito. Revise los ocho idiomas para los mismos requisitos, advertencias, números de versión y pasos. Actualizar las ocho guías y utilizar las etiquetas de menú que se muestran en cada idioma. · [Tema de información](docs/Information.md#secciones) |

Para una solución que dependa de una vista particular, describa la página, sección y ancho de pantalla que comprobó. Evite incluir imágenes privadas.

Abra la ficha de cheques de la solicitud de tirada e inspeccione los cheques de documentación. El trabajo comprueba caminos relativos, títulos y objetivos de notificación de componentes. También comprueba los requisitos de firmware declarados, enlaces de formularios de emisión y todos los 24 kits de configuración sin conexión con sus manifiestos <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Los usuarios también pueden ejecutarlo desde Acciones en la rama predeterminada. Un cheque de paso no puede confirmar el juego, sitios web externos o términos de licencia.

## Mantener las tablas con función de búsqueda

Mantén [Compatibility.csv](docs/Compatibility.csv) en la edición README orden con la versión base primero. Actualizar la guía de edición junto con cada cambio de evidencia. Mantenga las columnas de prueba de paquete, lanzador y Gameplay independientes. Grabar un lanzamiento sólo después de comprobar el ejecutable seleccionado, la sesión de juego y el regreso al mismo perfil. Grabar una misión sólo después de observar el juego. El flujo de trabajo de documentación compara las ocho filas con los guías y comprueba los seis grupos de tiempo de ejecución. · [guía de ediciones](docs/Editions.md)

Para [Settings.csv](docs/Settings.csv), utilice una tarea por fila. Incluye los términos que un jugador puede buscar, el menú y una acción concreta. Campos de citas que contienen comas. El flujo de trabajo rechaza llaves duplicadas, filas incompletas y prefijos de fórmula de hoja de cálculo. Verifique el ajuste real en el lanzador antes de cambiar su descripción.

## Mantener sincronizadas las instrucciones de configuración

Las [ocho listas de verificación](docs/Setup.md) provienen de la tabla de compatibilidad y del [generador de lista de verificación](../../.github/setup_cards.py). Después de revisar un cambio en los registros fuente, ejecute lo siguiente desde la raíz del repositorio e incluya la guía actualizada en la misma solicitud de tirada.

```sh
python3 -I .github/setup_cards.py --write
python3 -I .github/setup_cards.py --check
```

El trabajo de documentación rechaza una guía anticuada. El [flujo de trabajo manual](../../.github/workflows/setup.yml) lleva un ID del título, versión y formato de importación. Para los archivos, un recuento de byte opcional agrega una [estimación temporal del espacio](docs/Installation.md#comprobar-el-espacio-necesario-para-el-archivo) al resumen y lista de verificación. Mantenga el límite de 8 GiB y 256 MiB reserva en sincronía con el importador. El artefacto contiene exactamente cuatro archivos y solicita siete días de retención. Sus valores <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 se aplican a los archivos no editados dentro del ZIP. Ni trabajo necesita un juego, firmware o perfil de usuario.

## Formularios de debate

La guía comunitaria vincula a tres categorías <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Discussions. Para activar los formularios, habilitar Discusiones con Q&A en el formato de preguntas y respuestas y Ideas y Show y decir como discusiones abiertas. Sus slugs URL deben coincidir con los nombres de archivo de plantilla en la rama predeterminada. Las plantillas no crean categorías. · [guía de la comunidad](docs/Community.md)

Si el nombre del repositorio o la categoría slugs cambian, actualice los enlaces y el selector de edición juntos. El cheque de documentación verifica objetivos locales. Confirme los formularios en vivo en <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub después de la publicación.

## Comunidad

[Formatos de informe](docs/Community.md) · [Metodología de las pruebas de rendimiento](docs/Performance.md)

Utilice el formulario de documentación para cambios de texto y enlace. El formulario de prueba es para las observaciones reproducibles de los testadores con acceso a la versión nombrada. Los binarios públicos no están disponibles. Mantenga todos los datos personales y de juego fuera de los informes.

## Fuentes y asistencia de IA

Acredite cualquier material que reutiliza y vincule a su fuente y términos. Si AI ayudó, nombre la herramienta, identifique los archivos afectados y describa lo que se comprobó. Incluya los pasos no comprobados. Omitir avisos privados, credenciales y datos del juego. Véase orientación para la contribución. · [orientación de la contribución](docs/AI.md#cómo-contribuir-con-ia)
