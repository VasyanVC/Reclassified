# Pruebas de rendimiento y regresión

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Comparison.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Comparison.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Comparison.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Comparison.md) **[<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](Comparison.md)** [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Comparison.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Comparison.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Comparison.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primeros-pasos) › [Todas las guías](README.md) › [📊 Pruebas](README.md#pruebas)</sub>

[📊 Escoge una prueba grabada](Performance.md#elegir-una-prueba) · [🧮 Calcular en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](#calcular-en-github) · [🐞 Informar de una regresión](#cuando-una-versión-presenta-una-regresión)

## Comparar dos pruebas

En la [prueba de batería](Performance.md#pruebas-de-campaña-con-radeon), sólo Mission_01 tiene resultados para ambas versiones. Las pruebas enchufadas abarcan las misiones 1 y 7. Compare las pruebas de la misma misión utilizando la misma fuente de energía. La prueba de repetibilidad de la Misión 7 tiene su propia base de referencia. · [Retests enchufados](Performance.md#nuevas-pruebas-con-el-equipo-enchufado) · [Prueba de repetibilidad de Misión 7](Performance.md#repetibilidad-de-los-resultados-de-la-misión-7)

Utilice la misma [edición y parche](Editions.md), escena, posición de la cámara y secuencia de entrada. Cambiar una variable. Para una comparación de versiones, mantenga la misma configuración de gráficos. Para una comparación de ajustes, mantenga la misma versión.

| Pregunta | Ejecutar A | Corre B | Grabación |
| --- | --- | --- | --- |
| ¿Abría la sobrecarga añadir carga? | Pantalla de título, panel cerrado | La misma pantalla, los trofeos abren | CPU, GPU y memoria residente para los mismos procesos |
| ¿La navegación afecta el programa del lanzador? | Hogar, visible | Interruptor de pestañas a un ritmo constante | Shell y todos los procesos <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 |
| ¿Una misión se puso menos lisa? | Versión anterior | Versión más reciente | Promedio FPS, 1% bajo y p99 tiempo de fotograma |
| ¿Una entrada dejó de responder? | Versión de trabajo | Versión sospechosa | Ajustes de perfil, dispositivo, acción asignada y resultado observado |

### Repetir la comprobación

1. Retroceda su perfil antes de cambiar las versiones. Use un perfil desechable para pruebas que puedan cambiar el progreso. Mantén tus respaldos privados.
2. Escriba la versión, ID del título, versión del juego, controlador, resolución, escala, gorra de fotograma, VSync y modo de potencia. Mantenga la ventana visible.
3. Permitir la preparación de la sombra para terminar. Ejecute la ruta una vez para calentarse. Para un problema de primera ejecución, registre el primer paso por separado.
4. Alternate A, B, A, B con ventanas de muestreo iguales. Para la [prueba de superposición](Performance.md#impacto-de-la-superposición-en-el-rendimiento), omita los primeros cuatro segundos después de cada toggle y muestre unos doce segundos.
5. Mantenga cada resultado. Si la propagación entre las repeticiones supera el cambio aparente, describa la variación. Evite una reclamación de velocidad general.

## Calcular en GitHub

Si tienes permisos de escritura y Actions está habilitado, abre Actions → Compare two runs → Run workflow. El flujo de trabajo debe existir en la rama predeterminada. Selecciona una rama de confianza. El cálculo usa únicamente los números proporcionados. Nunca ejecuta el juego.

1. Introduzca uno o más pares. Cada campo toma A, un espacio, luego B. Use hasta ocho dígitos antes del punto decimal y hasta cuatro decimales. Unidades Omit y miles de separadores. FPS y p99 deben ser positivos. CPU y GPU aceptan 0–100, y la memoria acepta cero o más MiB. Deja las filas sin seguro en blanco. Las personas con acceso al repositorio pueden ver entradas y registros de flujo de trabajo. Introduzca sólo las medidas que usted tiene la intención de compartir.
2. Para el ejemplo de la pantalla de título, introduzca <code>13.87 13.93</code> bajo GPU y <code>811.7 813.3</code> bajo memoria residente. · [Ejemplo de la pantalla del título](Performance.md#impacto-de-la-superposición-en-el-rendimiento)
3. Abra la carrera completa y lea Resumen. El ejemplo da +0.06 pp y +1.6 MiB de las figuras mostradas. Ningún problema o comentario se publica automáticamente.
4. Con sus propios datos, seleccione Borrar una comparación o Borrar una regresión en el resumen. <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub abre un formulario editable con las mediciones en el campo de resultados. Confirme las unidades, agregue identificadores de versión y conteos de repetición, luego revise el informe antes de presentarlo. Si el campo está vacío, copie la tabla del resumen. Nunca presente el ejemplo como una nueva observación.

Sin acceso a escritura, utilice la comparación de rendimiento o [regresión después de una actualización](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) directamente. Seleccione un formulario · [Comparación del rendimiento](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) · [Elegir un formulario](../SUPPORT.md#elegir-un-formulario-de-incidencias) · [Cálculo manual](#interpretar-las-cifras).

## Interpretar las cifras

Ejemplo de la [Misión 1](Performance.md#prueba-de-iluminación-de-la-misión-1). Con el rastreo apagado, el promedio de FPS subió de 14.32 a 15.24, mientras que el tiempo del fotograma p95 aumentó de 83.70 a 88.15 ms. Más fotogramas por segundo en promedio todavía puede significar esperas más largas para algunos fotogramas.

Extracto A de B. Una lectura GPU de 13.87% seguido por los cambios 13.93% por puntos porcentuales +0.06. Un tiempo de fotograma p99 más alto significa fotogramas más lentos cerca de la cola. Un bajo 1% más alto generalmente indica una entrega más suave. En una tapa de 60 FPS, compare ambas métricas incluso cuando el promedio permanece cerca de 60.

Use el mismo denominador CPU en todas partes. Un proceso usando un núcleo lógico completo lee el 100% en una herramienta por núcleo y alrededor del 8.33% de una máquina de 12 hilos. Ingrese porcentajes de todo el equipo para las comparaciones. Dejar las métricas perdidas en blanco.

## Cuando una versión presenta una regresión

Una regresión es el comportamiento que funcionó antes y falla ahora. Grabar la última versión de trabajo que en realidad probaste y la primera versión de fallo que probaste. Si hay versiones no comprobadas entre sí, digamos. Si sólo tienes una versión, [reporta un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml).

**Ejemplo**: Una entrada funcionó en la versión A y se detuvo en la versión D. Si B y C nunca fueron probados, reporte A como la última versión de trabajo que trató y D como el primer fracaso que observó. Deja la causa abierta. No es necesario reducir o repetir un paso arriesgado.

[Búsqueda de regresiones abiertas](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Presentar una regresión](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [Verificar una corrección anunciada](Reports.md#verificar-una-corrección-anunciada)

| Informe sobre el terreno | Incluido |
| --- | --- |
| Medio ambiente | ID del título, parche, OS, CPU, GPU, RAM, modo de conducción y potencia |
| A y B | Construir identificadores, el único cambio y cualquier diferencia no comprobada |
| Pasos | Escena, ajustes, acciones, comportamiento esperado y real |
| Pruebas | Para un fallo funcional, describa el primer cambio visible. Para un punto de referencia, incluyen repeticiones, unidades, duración de muestreo y alcance de proceso. |

Elimina las rutas privadas y los nombres de cuenta. Nunca adjuntes contenido del juego, firmware, claves, partidas guardadas ni volcados de memoria.

[Medidas grabadas](Performance.md) · [Historial de pruebas](../CHANGELOG.md) · [Ayuda](../SUPPORT.md)

---

<sub>[↑ Volver a las pruebas](README.md#pruebas) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
