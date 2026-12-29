# Informar de un problema

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Reports.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Reports.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Reports.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Reports.md) **[<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](Reports.md)** [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Reports.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Reports.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Reports.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primeros-pasos) › [Todas las guías](README.md) › [🛟 Solución de problemas](README.md#solución-de-problemas)</sub>

**Un error puede valer la pena reportar incluso si sucedió sólo una vez.** Si el progreso parece faltar, deténgase antes de sobrescribir un guardado, importar una copia de seguridad o restablecer un perfil. Preserve una copia privada separada si es posible. No se arriesgue a perder datos para reproducir un error.

[Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Elija un formulario de informe](../SUPPORT.md#elegir-un-formulario-de-incidencias) · [Orientación sobre seguridad privada](../SECURITY.md)

[Compruebe los límites conocidos](Feedback.md#límites-conocidos-y-pruebas-pendientes) · [Informar de un texto incorrecto](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) · [Proponer un cambio](Feedback.md#proponer-una-mejora)

[Proteger un guardado existente](Profiles.md#progreso-perdido) · [Haga una pregunta](Community.md#elegir-un-canal)

[Verificar una corrección anunciada](#verificar-una-corrección-anunciada) · [Copiar un comentario de seguimiento](#copiar-un-comentario-de-seguimiento)

## Buscar un informe existente

Busque un síntoma distintivo o el nombre del menú afectado. En las [listas de verificación de edición](Setup.md#elige-tu-copia), Esta versión busca su ID del título y parche juntos. Elija Todas las versiones para buscar por ID del título solo. Ambas búsquedas incluyen temas cerrados y trabajo sin etiquetas.

<details><summary>Examine los informes por área</summary>

Elige una zona para ver primero los problemas más recientes actualizados. Estos filtros usan etiquetas. Para informes antiguos o un repositorio sin etiquetas, busque todos los problemas por síntoma en su lugar.

| Zona | Abierto | Cerrado |
| --- | --- | --- |
| Configuración e inicio | [Abierto](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Asetup+sort%3Aupdated-desc) | [Cerrado](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Asetup+sort%3Aupdated-desc) |
| Gráficos y HUD | [Abierto](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Agraphics+sort%3Aupdated-desc) | [Cerrado](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Agraphics+sort%3Aupdated-desc) |
| Controles | [Abierto](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Ainput+sort%3Aupdated-desc) | [Cerrado](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Ainput+sort%3Aupdated-desc) |
| Partidas guardadas y perfiles | [Abierto](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) | [Cerrado](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aprogress+sort%3Aupdated-desc) |
| Sonido y vídeos | [Abierto](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aaudio-video+sort%3Aupdated-desc) | [Cerrado](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aaudio-video+sort%3Aupdated-desc) |
| Idioma y texto | [Abierto](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Alanguage+sort%3Aupdated-desc) | [Cerrado](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Alanguage+sort%3Aupdated-desc) |
| Regresiones | [Abierto](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) | [Cerrado](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aregression+sort%3Aupdated-desc) |
| Comparaciones de rendimiento | [Abierto](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aperformance+sort%3Aupdated-desc) | [Cerrado](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aperformance+sort%3Aupdated-desc) |
| Pruebas de compatibilidad | [Abierto](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Acompatibility+sort%3Aupdated-desc) | [Cerrado](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Acompatibility+sort%3Aupdated-desc) |

</details>

| Qué encontrar | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues |
| --- | --- |
| Todos los informes, incluidos los cerrados | [Buscar en todas las incidencias](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) |
| Informes marcados como errores | [Abrir errores](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [Insectos cerrados](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Abug) |
| Por edición | [PCSB00232](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSB00232) · [PCSE00097](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSE00097) · [PCSB00213](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSB00213) · [PCSG00135](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSG00135) |
| Regresos por título | [Abierto](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+regression+in%3Atitle+sort%3Aupdated-desc) · [Cerrado](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+regression+in%3Atitle+sort%3Aupdated-desc) · [Cómo comparar versiones](Comparison.md#cuando-una-versión-presenta-una-regresión) |
| Problemas que has abierto | [Mis informes](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) cuando se firmaron |

- **El mismo problema, aún abierto.** Añada un comentario con la versión, edición y un detalle de la falta de hilo. Use Suscribirse para seguir las actualizaciones.
- **Informe cerrado.** Lea el comentario de cierre. Un cierre puede significar un duplicado, una decisión o una solución. Si una versión posterior lo trae de vuelta, reporte una regresión y haga referencia al tema anterior. · [informar de una regresión](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)
- **No hay coincidencia.** Usar un problema por problema. Un accidente y una falla de audio separada pertenecen a diferentes informes.

<sub>¿Prueba una versión sin reportar un defecto? Encuentre los resultados por etapa de prueba o comparta sus observaciones. · [Encontrar resultados por etapa de prueba](Community.md#qué-etapa-de-prueba-debería-elegir) · [compartir sus observaciones](Community.md#compartir-un-resultado-de-compatibilidad)</sub>

## ¿Funcionaba antes?

- **Sólo una versión probada** — Reportar un error. Una sola ocurrencia es suficiente. · [Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)
- **Una versión anterior funcionó** — Informe una regresión. Dar las últimas versiones de trabajo y fallas más tempranas que usaste. No se requiere ningún parámetro de referencia. · [Informar de una regresión](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)
- **Sólo un entorno cambió** — Compare las mediciones si tiene pruebas comparables. Para una discusión sobre las preferencias, utilice Mostrar y contar. · [Comparar mediciones](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) · [Show and tell](Community.md#elegir-un-canal)

Mantenga un problema por síntoma. Si una actualización coincidió con un controlador o cambio de configuración, mencione ambas cosas. Nunca se corre el riesgo de guardar o reinstalar una versión anterior únicamente para completar un informe.

<details><summary>📆 Ejemplo de una regresión con una brecha en las pruebas</summary>

| Compilación | Observación |
| --- | --- |
| A | El preset HUD cargado correctamente. |
| B | No está probado. |
| C | El mismo preset cargado con un elemento perdido. |

Introduzca A como la última versión de trabajo y C como la versión de fallo más temprana que probó. El cambio podría haber ocurrido en B o C. Si sólo sabes las fechas, dalas en su lugar. Mantenga el preset guardado privado.

</details>

**¿Escribir fuera de línea?** Elija su [edición y versión](Setup.md#elige-tu-copia), amplíe Copia un informe de error para esta versión y copie el bloque en una nota privada. Cuando vuelvas en línea, busca el síntoma antes de enviar. No se necesita acceso a Acciones.

## Qué incluir

**¿Cambió de escenario?** Utilice el [índice de configuración](Settings.csv) para encontrar su nombre, luego reporte el valor de su perfil. Por ejemplo, “La escala de Render era 2× y VSync estaba en”. Si usted no conoce los defectos, elija Desconocido. Mantenga el perfil intacto.

Para un problema de rendimiento, identifique el escenario de prueba y mencione el GPU, fuente de alimentación, escena y longitud de muestra. Si el problema ocurrió sólo una vez, describa lo que vio. Un punto de referencia es opcional. · [identificar el escenario de prueba](Performance.md#elegir-una-prueba)

| Síntoma | Observación más útil |
| --- | --- |
| [Controlador o teclado](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) | [Check input](../SUPPORT.md#comprobaciones-del-mando). Incluya la conexión, cualquier remapper y donde funciona la entrada. |
| Inflamación o congelación | Última pantalla visible, última acción y si el sonido o la entrada continuaron |
| La Misión deja de progresar | Misión, objetivo, puesto de control y el primer evento desaparecido |
| Salve o trofeo perdido | Si el jugador local seleccionado cambió, qué registro falta y si los filtros están activos. Omitir el nombre del jugador. |
| [Progreso perdido](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) | Comprueba el jugador y los filtros. Describe el último registro visible sin adjuntar partidas guardadas. · [Revise el reproductor y los filtros](Profiles.md#progreso-perdido) |
| [Diálogo silencioso](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) | Juego o película, lenguaje afectado y si la música y los efectos todavía juegan |
| Restablecimientos de configuración de superposición | Que escenario, donde lo cambiaste y si el cambio sobrevivió a un reinicio |

**Informe ilustrativo** · El ejemplo a continuación describe un problema hipotético.

> [**Bug] Audio se detiene después de regresar del menú de pausas**
>
> Durante una misión me detuve, abrí Sonido y reanudé sin cambiar los deslizadores. Esperaba que el diálogo y la música se reanudaran juntos. La música se reanudó pero el diálogo permaneció en silencio. Esto pasó una vez. No he intentado repetirlo.

Agregue su propia versión, el ID del título y la versión del juego en el formulario. Use Desconocido si el lanzador no puede abrirse. Nunca comparta contenido de juego, firmware, claves, archivos de guardado, volcados de memoria, detalles de cuenta o registros no editados.

## Verificar una corrección anunciada

Abrir errores con una solicitud de tirada vinculada muestra cambios propuestos. Compruebe si la solicitud de tirador se fusionó y qué versión lo incluye antes de volver a probar. · [Insectos abiertos con una solicitud de tirada vinculada](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug+linked%3Apr+sort%3Aupdated-desc)

Comience con los informes cerrados como completados. Lea el comentario de cierre y compruebe qué versión contiene el cambio. Un asunto cerrado por sí solo no establece que la solución está en su copia. · [los informes concluidos](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+reason%3Acompleted+label%3Abug+sort%3Aupdated-desc)

1. Coincide con el ID del título, la versión del juego, la escena y los ajustes pertinentes. Grabar cualquier diferencia que no puede evitar.
2. Use un perfil separado si es necesario. Omita cualquier paso que pueda sobrescribir el progreso o exponer datos privados.
3. Compare la misma acción en las versiones más recientes y afectadas cuando ambas estén disponibles. Si usted tiene sólo una versión, digamos.

| ¿Qué pasó? | Dónde escribir |
| --- | --- |
| El síntoma ocurrió de nuevo | Responder al hilo original con el primer paso que aún falla. |
| No puedes reproducirlo. | Responder con la versión y el número de intentos. Una carrera limpia no puede establecer una solución para todos. |
| El problema desapareció y regresó más tarde | [Presentar una regresión](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) y vincular el tema anterior. |
| Un síntoma diferente apareció | Busque ese síntoma antes de abrir un informe separado. · [Buscar ese síntoma](#buscar-un-informe-existente) |

### Copiar un comentario de seguimiento

Copia este bloque en el problema existente y eliminar líneas no utilizadas. Si la conversación está bloqueada, compruebe un reemplazo vinculado antes de presentar un nuevo informe.

```text
Resultado: volvió a ocurrir / no volvió a ocurrir / no se pudo comprobar sin riesgos
Compilación probada:
Compilación anterior afectada (si se conoce):
ID del título y versión del juego:
Escena y acción:
Se observó en __ de __ intentos:
Diferencias respecto a la configuración original:
```

[Mis informes](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me+sort%3Aupdated-desc) · [Panes en los que participé](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+involves%3A%40me+sort%3Aupdated-desc) · [Historial de pruebas](../CHANGELOG.md)

## Después del envío

Mantener el número de edición y suscribirse al hilo. Cuando una nueva versión está disponible, compruebe la solución reportada antes de presentar otro informe. · [Revisar la corrección reportada](#verificar-una-corrección-anunciada)

Si el rastreador no está disponible, mantén un borrador del informe local. La palabra “privada” en una descripción de la versión no hace un tema confidencial. · [proyecto de informe](Community.md#plantilla-de-informe)

[Cobertura de prueba conocida](../CHANGELOG.md#resultados-de-las-pruebas) · [Respaldos de perfil](Profiles.md#transferir-el-perfil-a-otro-pc) · [Volver al README](../README.md#primeros-pasos)

---

<sub>[↑ Volver a la solución de problemas](README.md#solución-de-problemas) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
