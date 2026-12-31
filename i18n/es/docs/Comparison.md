# Pruebas de rendimiento y regresión

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Selecciona un idioma</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Comparison.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Comparison.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Comparison.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Comparison.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Comparison.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Comparison.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Comparison.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Comparison.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primeros-pasos"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Todas las guías</a> › <a href="README.md#pruebas">📊 Pruebas</a></sub></p>

**La versión 0.0.2 está en desarrollo. La última versión disponible para Windows x64 es la 0.0.1.**<br>
🛠️ [Código fuente y compilación](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Temas relacionados del lanzador</strong></summary>

Abre la sección de información del lanzador y elige una categoría o usa los enlaces para leer los mismos temas aquí.

- 🚀 **<a href="../../../docs/guide/es.md#01-resumen-y-primeros-pasos">01 Resumen y primeros pasos</a>** — <a href="../../../docs/guide/es.md#comprobar-los-cambios-durante-la-partida">Comprobar los cambios durante la partida</a>
- 🖥️ **<a href="../../../docs/guide/es.md#02-compatibilidad-y-rendimiento">02 Compatibilidad y rendimiento</a>** — <a href="../../../docs/guide/es.md#rendimiento-y-tiempo-por-fotograma">Rendimiento y tiempo por fotograma</a>
- 🎮 **<a href="../../../docs/guide/es.md#04-ajustes-del-juego-en-pc">04 Ajustes del juego en PC</a>** — <a href="../../../docs/guide/es.md#supervisión-e-interpretación-de-métricas">Supervisión e interpretación de métricas</a>
- 🎛️ **<a href="../../../docs/guide/es.md#05-interfaz-y-ajustes-en-el-juego">05 Interfaz y ajustes en el juego</a>** — <a href="../../../docs/guide/es.md#pantalla-audio-y-supervisión-durante-la-partida">Pantalla, audio y supervisión durante la partida</a>

</details>

[📊 Elegir una prueba documentada](Performance.md#elegir-una-prueba) · [🧮 Calcular en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](#calcular-en-github) · [🐞 Informar de una regresión](#cuando-una-versión-presenta-una-regresión)

## Comparar dos pruebas

En la [prueba con batería](Performance.md#pruebas-de-campaña-con-radeon), solo Mission_01 tiene resultados para ambas versiones. Las [nuevas pruebas con el equipo enchufado](Performance.md#nuevas-pruebas-con-el-equipo-enchufado) incluyen las misiones 1 y 7. Compara ejecuciones de la misma misión con la misma fuente de alimentación. La [prueba de repetibilidad de la misión 7](Performance.md#repetibilidad-de-los-resultados-de-la-misión-7) tiene su propia referencia.

Usa la misma [edición y parche](Editions.md), escena, posición de cámara y secuencia de controles. Cambia una sola variable. Para comparar versiones, mantén los mismos ajustes gráficos. Para comparar ajustes, usa la misma versión.

| Pregunta | Prueba A | Prueba B | Qué registrar |
| --- | --- | --- | --- |
| ¿Aumenta la carga al abrir la superposición? | Pantalla de título, panel cerrado | Misma pantalla con Trofeos abierto | CPU, GPU y memoria residente para los mismos procesos |
| ¿Afecta la navegación al lanzador? | Pantalla de inicio visible | Cambiar de pestaña a ritmo constante | Interfaz y todos los procesos de <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 |
| ¿Ha perdido fluidez una misión? | Versión anterior | Versión más reciente | FPS medios, 1% low y tiempo por fotograma p99 |
| ¿Ha dejado de responder un control? | Versión en la que funcionaba | Versión en la que se sospecha el fallo | Ajustes de perfil, dispositivo, acción asignada y resultado observado |

### Repetir la comprobación

1. Haz una copia de seguridad del perfil antes de cambiar de versión. Usa un perfil desechable si la prueba puede alterar el progreso. Mantén las copias en privado.
2. Anota la compilación, el ID del título, la versión del juego, el controlador, la resolución, la escala, el límite de fotogramas, VSync y el modo de energía. Mantén visible la ventana.
3. Espera a que termine la preparación de shaders. Haz el recorrido una vez para calentar la caché. Si el problema solo ocurre la primera vez, registra esa pasada por separado.
4. Alterna A, B, A, B con intervalos de muestreo iguales. Para la [prueba de la superposición](Performance.md#impacto-de-la-superposición-en-el-rendimiento), omite los primeros cuatro segundos tras cada cambio de estado y toma muestras durante unos doce segundos.
5. Conserva todos los resultados. Si la variación entre repeticiones supera el cambio aparente, describe esa variación. Evita sacar conclusiones generales sobre la velocidad.

## Calcular en GitHub

Si tienes permisos de escritura y Actions está habilitado, abre Actions → Compare two runs → Run workflow. El flujo de trabajo debe existir en la rama predeterminada. Selecciona una rama de confianza. El cálculo usa únicamente los números proporcionados. Nunca ejecuta el juego.

1. Introduce uno o varios pares. En cada campo escribe A, un espacio y B. Usa hasta ocho cifras antes del punto decimal y hasta cuatro decimales. Omite las unidades y los separadores de miles. Los FPS y p99 deben ser positivos. La CPU y la GPU admiten valores de 0–100 y la memoria, cero o más MiB. Deja en blanco las filas sin mediciones. Quienes tengan acceso al repositorio pueden ver los datos introducidos y los registros del flujo de trabajo. Introduce solo las mediciones que quieras compartir.
2. Para el [ejemplo de la pantalla de título](Performance.md#impacto-de-la-superposición-en-el-rendimiento), escribe <code>13.87 13.93</code> en GPU y <code>811.7 813.3</code> en memoria residente.
3. Abre la ejecución finalizada y consulta Summary. Con las cifras mostradas, el ejemplo da +0,06 pp y +1,6 MiB. No se publica automáticamente ninguna incidencia ni comentario.
4. Si usas tus propios datos, elige Draft a comparison o Draft a regression en el resumen. <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub abre un formulario editable con las mediciones en el campo de resultados. Confirma las unidades, añade los identificadores de las compilaciones y el número de repeticiones y revisa el informe antes de enviarlo. Si el campo está vacío, copia la tabla del resumen. Nunca envíes el ejemplo como una observación nueva.

Si no tienes permiso de escritura, usa directamente [Performance comparison](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) o [Regression after an update](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml). [Elegir un formulario](../SUPPORT.md#elegir-un-formulario-de-incidencias) · [Cálculo manual](#interpretar-las-cifras).

## Interpretar las cifras

Ejemplo de la [misión 1](Performance.md#prueba-de-iluminación-de-la-misión-1). Con el registro de trazas desactivado, la media de FPS subió de 14,32 a 15,24 y el tiempo por fotograma p95 pasó de 83,70 a 88,15 ms. Aunque la media de FPS suba, algunos fotogramas pueden tardar más en aparecer.

Resta A de B. Si la lectura de la GPU pasa del 13,87% al 13,93%, la diferencia es de +0,06 puntos porcentuales. Un tiempo por fotograma p99 mayor indica que los fotogramas más lentos tardan más. Un valor de 1% low más alto suele indicar mayor fluidez. Con un límite de 60 FPS, compara ambas métricas aunque la media se mantenga cerca de 60.

Usa siempre la misma base para calcular el uso de CPU. Un proceso que ocupa por completo un núcleo lógico aparece como un 100% en una herramienta que mide por núcleo y como un 8,33% aproximadamente del total de un equipo de 12 hilos. Para las comparaciones, introduce porcentajes sobre el total del equipo. Deja en blanco las métricas que falten.

## Cuando una versión presenta una regresión

Una regresión ocurre cuando algo que antes funcionaba empieza a fallar. Indica la última versión que probaste con éxito y la primera que probaste en la que observaste el fallo. Si entre ambas hay versiones sin probar, indícalo. Si solo tienes una versión, [informa de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml).

**Ejemplo** — un control funcionaba en la versión A y dejó de hacerlo en la D. Si nunca probaste B ni C, indica A como la última que probaste con éxito y D como la primera en la que observaste el fallo. No presupongas la causa. No hace falta volver a una versión anterior ni repetir un paso arriesgado.

[Buscar regresiones abiertas](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Informar de una regresión](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [Verificar una corrección anunciada](Reports.md#verificar-una-corrección-anunciada)

| Campo del informe | Qué incluir |
| --- | --- |
| Entorno | ID del título, parche, sistema operativo, CPU, GPU, RAM, controlador y modo de energía |
| A y B | Identificadores de las compilaciones, único cambio realizado y versiones intermedias sin probar |
| Pasos | Escena, ajustes, acciones, comportamiento esperado y real |
| Pruebas | Si es un fallo funcional, describe el primer cambio visible. Para una prueba de rendimiento, incluye las repeticiones, las unidades, la duración del muestreo y los procesos medidos. |

Elimina las rutas privadas y los nombres de cuenta. Nunca adjuntes contenido del juego, firmware, claves, partidas guardadas ni volcados de memoria.

[Mediciones registradas](Performance.md) · [Historial de pruebas](../CHANGELOG.md) · [Ayuda](../SUPPORT.md)

---

<sub>[↑ Volver a las pruebas](README.md#pruebas) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
