# Preguntas e incidencias

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Community.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Community.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Community.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Community.md) **[<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](Community.md)** [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Community.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Community.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Community.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primeros-pasos) › [Todas las guías](README.md) › [🛟 Solución de problemas](README.md#solución-de-problemas)</sub>

Check [Support](../SUPPORT.md#soluciones-por-síntoma) primero. Use Discusiones para preguntas e ideas, o Problemas para un fallo específico o solicitud de características. · [Debates](https://github.com/VasyanVC/Reclassified/discussions) · [Incidencias](../SUPPORT.md#elegir-un-formulario-de-incidencias)

## Elegir un canal

| ¿Qué quieres hacer? | ¿Dónde ir? | Qué incluir |
| --- | --- | --- |
| 🗺️ Pregunte sobre un futuro puerto | [Hoja de ruta de la plataforma](ROADMAP.md#orden-de-desarrollo-por-plataforma) | Comprueba primero el estado. Si propones una idea nueva, explica qué quieres hacer en ese dispositivo. |
| 💬 Obtener ayuda con la configuración o un perfil | [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) | Una sola pregunta, la guía que usaste y el último paso que funcionó |
| 💡 Compara las posibles mejoras | [Ideas](https://github.com/VasyanVC/Reclassified/discussions/categories/ideas) | El jugador necesita, alternativas y una compensación comercial |
| 📊 Compartir un diseño HUD, ajustes o una medida | [Show and tell](https://github.com/VasyanVC/Reclassified/discussions/categories/show-and-tell) | Ajustes en texto, escena, resultado y cualquier limitación |
| 🐞 Describir un fracaso o regresión | [Incidencias](../SUPPORT.md#elegir-un-formulario-de-incidencias) | El primer fracaso, comportamiento esperado y versión afectada si se sabe |
| 🛠️ Proponer un cambio específico | [Solicitud de una nueva función](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | Un resultado concreto y una manera de verificarlo |

En Q&A, marca la respuesta que resolvió tu problema como la respuesta. Si una idea se convierte en una solicitud concreta, abra un solo tema y vincule de nuevo a la discusión. Para un defecto sospechoso, añádase nuevas pruebas a la cuestión existente cuando sea posible. Siga la [política de seguridad](../SECURITY.md) para las preocupaciones privadas.

## Ejemplos

**Q&A** · “¿Cómo guardo mi preset HUD cuando me mudo a otro PC?” Mención si exportaste el perfil y seleccionaste la misma edición. [Compruebe la guía de transferencia](Profiles.md) antes de publicar. Mantenga el ZIP privado.

**Ideas** · “¿Qué cambios deben destacar una vista previa de diseño?” Explicar la tarea y comparar opciones antes de pedir una implementación específica.

**Show and tell** · “Me comparé el pacto compacto y el pacto de fotograma en la misma escena.” Lista las dos configuraciones, escala de visualización y lo que permaneció legible. Para un resultado de rendimiento, siga el [método de comparación](Comparison.md). Una prueba corta en una máquina no predice cada sistema.

[Consultar propuestas abiertas](Feedback.md#proponer-una-mejora) · [Informar de un error](Reports.md) · [Opinión de los idiomas](Feedback.md#informar-de-un-problema-de-idioma)

## Compartir un resultado de compatibilidad

**[Obtenga resultados de prueba](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+sort%3Aupdated-desc)** · [Cobertura registrada](Setup.md#elige-tu-copia) · [Vea la historia de la prueba](../CHANGELOG.md#resultados-de-las-pruebas)

Escoja su edición y versión en la [guía de configuración](Setup.md#elige-tu-copia). Revise primero un informe existente. Seleccione Compartir un resultado de prueba para registrar una sesión exitosa o un cheque parcial. Confirme el ID del título y la versión en la forma y termine el título sugerido con la escena o acción.

### ¿Qué etapa de prueba debería elegir?

Elija el punto más lejano que usted observó personalmente. Una prueba corta es útil incluso si se detuvo por elección.

| Lo que confirmaste | Seleccione en el formulario | Informes |
| --- | --- | --- |
| El lanzador abrió o comprobó los archivos | **Lanzamiento o configuración sólo** | [Buscar](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Launcher+or+setup+only%22+sort%3Aupdated-desc) |
| La pantalla de título o el menú del juego apareció | **Pantalla de título o menús** | [Buscar](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Title+screen+or+menus%22+sort%3Aupdated-desc) |
| Usted podría controlar el personaje en una misión o modo | **Misión o modo introducido** | [Buscar](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+entered%22+sort%3Aupdated-desc) |
| Usted llegó al final de una misión o modo | **Misión o modo completado** | [Buscar](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+completed%22+sort%3Aupdated-desc) |
| Terminaste toda la campaña en esta edición y versión | **Completa campaña completa** | [Buscar](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Full+campaign+completed%22+sort%3Aupdated-desc) |
| Usted comprobó una característica separada, como una transferencia de perfil | **Otros cheques** | [Buscar](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Other+check%22+sort%3Aupdated-desc) |

<sub>Cada búsqueda busca el nombre del escenario en informes de compatibilidad abiertos y cerrados. Añade tu ID del título y la versión (por ejemplo, <code>PCSB00232 1.02</code>) para reducir los resultados. Una búsqueda vacía significa que no se encontraron informes coincidentes.</sub>

*Ejemplo* · “Entré en la Operación 1, me mudé y me detuvo. Terminé la sesión allí. Elija Misión o modo entró y estado donde se detuvo.

Si un defecto ya tiene un hilo, responda allí. Para reportar un nuevo fracaso, utilice los formularios de fallo. Las observaciones comunitarias no cambian automáticamente la [tabla de compatibilidad verificada](Compatibility.csv). · [respuesta al respecto](Reports.md#copiar-un-comentario-de-seguimiento) · [formas de error](../SUPPORT.md#elegir-un-formulario-de-incidencias)

## Plantilla de informe

**Elija el formato adecuado.** Use este proyecto de observaciones. Para una comparación medida, registra ambas pruebas. Para información privada, siga la [política de seguridad](../SECURITY.md). · [récord de ambas pruebas](Comparison.md#comparar-dos-pruebas)

Copiar el texto, eliminar líneas irrelevantes y revisarlo antes de compartir.

```text
Compilación e ID del título / versión
Sistema operativo, CPU, GPU, RAM, controlador
Escena, controles y ajustes
Última etapa alcanzada y motivo por el que terminó la prueba
Últimas acciones o pasos para reproducir el problema
Resultado esperado y resultado real
Número de repeticiones, FPS y tiempo por fotograma
```

Excluye archivos del juego, actualizaciones, claves, firmware, volcados de memoria, código traducido, archivos de partidas guardadas y rutas personales. Revisa las esquinas de las capturas de pantalla por si aparecen notificaciones o nombres de cuenta.

---

[Primeros pasos](../README.md#primeros-pasos) · [Pautas para contribuir](../CONTRIBUTING.md) · [Política de seguridad](../SECURITY.md)

---

<sub>[↑ Volver a la solución de problemas](README.md#solución-de-problemas) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
