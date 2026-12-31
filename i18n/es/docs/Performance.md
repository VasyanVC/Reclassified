# Rendimiento y uso de recursos

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Selecciona un idioma</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Performance.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Performance.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Performance.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Performance.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Performance.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Performance.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Performance.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Performance.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primeros-pasos"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Todas las guías</a> › <a href="README.md#pruebas">📊 Pruebas</a></sub></p>

**La versión 0.0.2 está en desarrollo. La última versión disponible para Windows x64 es la 0.0.1.**<br>
🛠️ [Código fuente y compilación](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Temas relacionados del lanzador</strong></summary>

Abre la sección de información del lanzador y elige una categoría o usa los enlaces para leer los mismos temas aquí.

- 🖥️ **<a href="../../../docs/guide/es.md#02-compatibilidad-y-rendimiento">02 Compatibilidad y rendimiento</a>** — <a href="../../../docs/guide/es.md#guía-de-hardware-para-windows">Guía de hardware para <picture><img src="../../../docs/windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> · <a href="../../../docs/guide/es.md#rendimiento-y-tiempo-por-fotograma">Rendimiento y tiempo por fotograma</a>
- 🎮 **<a href="../../../docs/guide/es.md#04-ajustes-del-juego-en-pc">04 Ajustes del juego en PC</a>** — <a href="../../../docs/guide/es.md#elegir-la-configuración-de-la-imagen">Elegir la configuración de la imagen</a> · <a href="../../../docs/guide/es.md#supervisión-e-interpretación-de-métricas">Supervisión e interpretación de métricas</a>

</details>

## Elegir una prueba

| Prueba | Lo que muestra | Alcance |
| --- | --- | --- |
| 🪟 [Lanzador para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](#uso-de-recursos-del-lanzador) | Uso de CPU y memoria privada antes y después de actualizar el lanzador | Inicio, Información y ventana minimizada |
| 🔋 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon con el equipo funcionando con batería](#pruebas-de-campaña-con-radeon) | Tiempos por fotograma al inicio de las misiones | Diez misiones, una referencia |
| 🔌 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon con el equipo enchufado](#nuevas-pruebas-con-el-equipo-enchufado) | Variación entre las pruebas | Misiones 1 y 7 |
| 🔁 [Repetibilidad](#repetibilidad-de-los-resultados-de-la-misión-7) | Si se mantuvo el menor uso de memoria | Misión 7, tres pruebas |
| 💡 [Comparación de iluminación](#prueba-de-iluminación-de-la-misión-1) | Media y fotogramas lentos tras un cambio de renderizado | Misión 1, dos pares |
| 💻 [<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU](#operación-1) | Frecuencias de fotogramas con dos preajustes | Prueba anterior de la Operación 1 |

*Empieza por [buscar un equipo con hardware equivalente](Installation.md#comparar-tu-pc). No se pueden comparar directamente los resultados de GPU, modos de energía o compilaciones distintos.*

<sub>[Comparar dos pruebas](Comparison.md) · [Superposición](#impacto-de-la-superposición-en-el-rendimiento) · [Lanzador](#mediciones-del-lanzador) · [Almacenamiento](#almacenamiento-local)</sub>

**¿Cuánta memoria usa el lanzador?** Compara el uso de [CPU y memoria privada](#uso-de-recursos-del-lanzador) con el lanzador visible y minimizado. El juego tiene sus propios requisitos de memoria. En una prueba anterior se cerraron los procesos del navegador durante la partida. El proceso de la interfaz que siguió activo usó entre 24,8 y 25,9 MiB de memoria residente, sin contar el juego ni su proceso auxiliar. [Consulta las mediciones anteriores durante la partida](#qué-sigue-activo-al-pulsar-jugar).

**¿Ha cambiado el funcionamiento del juego con una nueva versión?** [Compara dos veces la misma escena](Comparison.md) y anota la última versión que funcionaba. Merece la pena investigar un fotograma lento aislado, pero por sí solo no demuestra que haya una regresión.

## Pruebas de campaña con Radeon

15 de diciembre de 2026 · PCSB00232 · Portátil con <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows funcionando con batería · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · GPU integrada <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon Graphics · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan · 1920 × 1080

**15,24 FPS** en 2.400 fotogramas · **65,61 ms** por fotograma · **6 fotogramas** dentro del objetivo de 16,67 ms.

La versión actualizada promedió menos de 60 FPS en todas las misiones probadas. Solo se midieron los primeros instantes de diez misiones. Los resultados no demuestran que se puedan completar. En la [prueba anterior de la Operación 1](#operación-1) se usaron otro procesador gráfico y otro intervalo de muestreo.

![Tiempo medio por fotograma y percentil 99. Los intervalos medios oscilan entre 56,7 y 80,6 ms.](Campaign.svg)

[Consultar las 11 muestras](Campaign.csv) · [Comparar tus propias pruebas](Comparison.md#comparar-dos-pruebas)

**Cómo leer el gráfico.** Cada punto indica el intervalo medio. La marca blanca representa p99, el tiempo por fotograma que no superó el 99% de las muestras. Los ID de los niveles siguen el orden de captura. Cuanto más larga es la línea, más se alejan de la media los fotogramas lentos.

<details>
<summary>Encontrar una misión o comparar las dos versiones</summary>

Abre el CSV en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub y filtra por <code>Mission_01</code>. Selecciona el número de una fila para compartir esa medición. Filtra por <code>Actualizada</code> para excluir la referencia.

En esta prueba con batería, solo la primera misión tiene una medición de referencia. La media pasó de 12,391 a 12,411 FPS y p99 subió de 116,735 a 118,321 ms. Una sola ejecución por versión con cargas de trabajo algo distintas no demuestra ni una mejora de velocidad ni una regresión.

</details>

<details>
<summary>Condiciones de prueba y límites de medición</summary>

- Los prefijos <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 de los ejecutables son <code>2e8afce3</code> (referencia) y <code>acc91ec3</code> (actualizado). Ambos se ejecutaron directamente con un perfil aislado, el audio silenciado, los vídeos omitidos y la red desactivada.
- Ambos usaron presentación FIFO, escala de renderizado de 2×, <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA de nivel 2 y filtrado anisotrópico de 16×. <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR y la generación de fotogramas estaban desactivados.
- Cada entrada abarca los fotogramas 2201–2440. En el primer recorrido, el intervalo termina antes de que aparezca la pantalla para reintentar. Cada fotograma nuevo del juego se cuenta una vez. Los FPS globales se calculan dividiendo el número de fotogramas por el tiempo total transcurrido.
- El CSV recoge el número de fotogramas dentro del tiempo previsto, el uso del motor 3D de la GPU y la memoria residente del proceso en MiB. El uso de GPU por sí solo no permite determinar el coste de un efecto concreto.

</details>

## Nuevas pruebas con el equipo enchufado

15 de diciembre de 2026 · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrada · Equipo enchufado · escala de renderizado de 2× · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA de nivel 2 · Ventana de 1920 × 1080. En cada ejecución se tomaron muestras de 240 fotogramas. Compara los valores de una misma fila. Las [muestras con batería](#pruebas-de-campaña-con-radeon) usaron otra referencia.

| Misión | FPS de referencia | FPS de la versión actualizada | FPS de la repetición | Fotogramas dentro de 16,67 ms en las tres ejecuciones |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11,98 | 11,84 | 14,93 | 0 de 720 |
| 7 | 14,55 | 17,12 | 17,61 | 3 de 720 |

La **misión 7** fue más rápida en ambas muestras de la versión actualizada. En la misión 1 variaron el combate y el movimiento de la cámara. En la primera ejecución actualizada empeoró el tiempo por fotograma p95 (118,38 ms frente a 100,25 ms). Ninguno de los recorridos mantuvo 60 FPS. Estas pruebas breves no permiten predecir el rendimiento en toda la campaña ni la duración de la batería.

[Comparar tus propias pruebas](Comparison.md#comparar-dos-pruebas) · [Informar de una regresión](Reports.md#funcionaba-antes)

### Repetibilidad de los resultados de la misión 7

15 de diciembre de 2026 · Prueba independiente con el equipo enchufado · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrada · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan

En cada ejecución se midieron 240 fotogramas consecutivos al comienzo de la misión 7 con entradas programadas y la caché de shaders ya preparada. Estas pruebas usaron otra referencia. Compara las tres columnas siguientes entre sí, sin mezclar los resultados con las muestras anteriores.

| Métrica | Inicial | Versión final | Repetición con la misma versión |
| --- | ---: | ---: | ---: |
| 🎞️ FPS medios | 15,35 | 15,55 | 15,51 |
| Tiempo medio por fotograma | 65,16 ms | 64,31 ms | 64,48 ms |
| Percentil 99 del tiempo por fotograma | 71,94 ms | 67,92 ms | 67,42 ms |
| Uso del motor 3D de la GPU | 99,25% | 99,04% | 98,93% |
| Conjunto de trabajo del proceso | 2.707 MiB | 2.559 MiB | 2.716 MiB |

**¿Qué cambió?** La media conjunta de las dos últimas ejecuciones fue de 15,53 FPS. Ninguna cumplió el objetivo de 16,67 ms por fotograma para 60 FPS. La reducción del uso de memoria de la primera ejecución no se mantuvo al repetir la prueba. En la repetición, la cámara terminó con otro ángulo, por lo que estos resultados no demuestran una mejora general de velocidad.

[Cómo comparar versiones](Comparison.md#comparar-dos-pruebas) · [Gráfico de la prueba con batería](#pruebas-de-campaña-con-radeon)

## Prueba de iluminación de la misión 1

**15 de diciembre de 2026 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · PCSB00232** · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrada · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan FIFO · escala de renderizado de 2× · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA de nivel 2

Se midieron 240 fotogramas al inicio de la primera misión en cada ejecución. Los ajustes gráficos y la secuencia de entradas se mantuvieron iguales. El número de llamadas de dibujo varió ligeramente. En el segundo par se invirtió el orden y se probó primero la versión actualizada.

| Registro de trazas de sincronización de la GPU | FPS medios | Tiempo medio por fotograma | Tiempo por fotograma p95 | Tiempo por fotograma p99 |
| --- | ---: | ---: | ---: | ---: |
| Activado | 13,69 → 15,19 | 73,07 → 65,85 ms | 95,61 → 75,58 ms | 108,80 → 93,44 ms |
| Desactivado | 14,32 → 15,24 | 69,85 → 65,60 ms | 83,70 → 88,15 ms | 104,59 → 98,40 ms |

**Lee cada fila de la versión de referencia a la actualizada.** Cuanto menor sea el tiempo por fotograma, mejor. La media mejoró en ambos pares, pero con el registro de trazas desactivado, el percentil 95 aumentó 4,45 ms. Ninguna de las dos ejecuciones actualizadas generó un fotograma dentro de los 16,67 ms necesarios para 60 FPS.

<sub>Los 15,24 FPS con el registro de trazas desactivado y la [media de las pruebas con batería en diez misiones](#pruebas-de-campaña-con-radeon) coinciden al redondear. Proceden de pruebas distintas.</sub>

## Operación 1

Prueba anterior en <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, 6 de diciembre de 2026. Compilación 40124763, escala de renderizado de 2×, presentación FIFO y objetivo de 60 FPS. Se hicieron 42 ejecuciones con 18 combinaciones de ajustes. Cada ejecución midió los fotogramas 2201–2800, con un total de 25.200 fotogramas. La comparación siguiente muestra los dos extremos. El portátil del proyecto tiene un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, una <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RTX 4060 Laptop GPU con 8 GB de VRAM, 16 GB de RAM y <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro.

🔎 **[8 GB de RAM](ROADMAP.md#4-medir-el-rendimiento-en-un-pc-con-8-gb-de-ram)** · No se dispone de una prueba de rendimiento en un equipo con 8 GB de RAM.

La segunda columna indica el número de ejecuciones por configuración. Las siguientes muestran la mediana de cada métrica en esas ejecuciones. El indicador 1% low refleja los fotogramas lentos. En cada ejecución, p99 es el tiempo por fotograma que no superó el 99% de las muestras. RSS mide la memoria residente del proceso. El uso de CPU del sistema incluye otros procesos. Las cifras corresponden a la escena del juego, no al lanzador por separado.

| Ajustes de la escena | Ejecuciones | FPS | 1% low (FPS) | p99 ms | CPU del sistema | GPU 3D | RSS MiB | Memoria dedicada de la GPU en MiB |
|:---|---:|---:|---:|---:|---:|---:|---:|---:|
| Máximo | 5 | 60,00 | 52,38 | 17,90 | 10,38% | 36,62% | 921,16 | 794,18 |
| Mínimo | 3 | 59,90 | 40,48 | 19,20 | 10,06% | 33,48% | 937,67 | 822,61 |

Con el ajuste máximo se registraron entre 57,41 y 60,00 FPS en cinco ejecuciones. El peor valor de 1% low fue de 16,02 FPS. Los dos preajustes tuvieron cantidades de muestras distintas y un límite de FPS. Esto no demuestra que una calidad superior sea más rápida.

## Impacto de la superposición en el rendimiento

### Prueba repetida en la pantalla de título

15 de diciembre de 2026 · PCSB00232 1.02 · versión actualizada para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · 960 × 544 · FIFO · audio silenciado · Equipo enchufado. En el portátil con <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, se alternó dos veces entre la pantalla de título y el panel Trofeos. Cada estado muestra la media de dos intervalos de unos 12 segundos. Se excluyeron los cuatro segundos posteriores a cada cambio.

| Juego y proceso auxiliar de consola | CPU | GPU | Conjunto de trabajo | Memoria privada comprometida |
| --- | --- | --- | --- | --- |
| Superposición cerrada | 2,89% | 13,87% | 811,7 MiB | 1306,9 MiB |
| Panel Trofeos abierto | 3,05% | 13,93% | 813,3 MiB | 1308,2 MiB |

Aquí el uso de CPU se expresa como porcentaje de la capacidad total del equipo. Según los valores redondeados de la tabla, abrir el panel añadió 0,16 puntos porcentuales de CPU, 0,06 de GPU y 1,6 MiB de memoria residente. Las mediciones originales sin redondear dan 0,15 puntos, 0,06 puntos y 1,5 MiB, respectivamente. Esta prueba en un menú estático no permite predecir los FPS en una misión ni la duración de la batería.

### Prueba anterior de una sola pasada

15 de diciembre de 2026 · Una sola comparación antes y después a 960×544 con el audio silenciado. Se midió cada estado durante cinco segundos. El panel abierto mostraba los trofeos sobre la misma pantalla de título. Se midió la CPU de todo el proceso del juego, con un núcleo lógico equivalente al 100%. La prueba anterior de la escena usa la CPU de todo el sistema.

| Estado | CPU antes | CPU después | RSS antes (MiB) | RSS después (MiB) |
| --- | --- | --- | --- | --- |
| Cerrado | 29,1% | 35,6% | 822,2 | 814,5 |
| Abierto | 46,9% | 34,4% | 862,0 | 817,7 |
| Cerrado de nuevo | 35,0% | 27,5% | 853,4 | 817,7 |

Con el panel abierto, la segunda prueba usó menos memoria residente. Con el panel cerrado, la primera lectura de uso de la CPU aumentó y la última disminuyó. Estas dos pruebas breves no bastan para determinar si suele reducirse el uso de la CPU, si cambia la tasa de fotogramas o si mejora la autonomía de la batería.

## Mediciones del lanzador

### Uso de recursos del lanzador

29 de diciembre de 2026 · Versiones internas para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Estas pruebas breves comparan el lanzador anterior con el actualizado en el mismo portátil enchufado. <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 usó la GPU integrada <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon con <picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Direct3D 11. Ambas versiones usaron un área visible de 785 × 569 píxeles <picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS con una escala del 140%. Cada valor es la mediana de cuatro ejecuciones, en el orden anterior → actualizado.

| Estado del lanzador | CPU (% de un procesador lógico) | Memoria privada comprometida (MiB) |
| --- | --- | --- |
| Inicio, música en reproducción | 42,22% → 15,61% | 291,5 → 285,3 |
| Inicio, música silenciada | 16,47% → 9,60% | 283,5 → 282,3 |
| Información, 2–10 s | 7,12% → 3,80% | 371,9 → 390,4 |
| Información, 12–20 s | 2,73% → 4,39% | 318,2 → 328,9 |
| Minimizado tras una solicitud con retraso | 1,64% → 0,31% | 294,9 → 261,2 |
| Inicio, música de nuevo en reproducción | 41,67% → 16,62% | 332,0 → 344,9 |
| Información, segunda visita | 1,48% → 1,48% | 340,7 → 314,1 |
| Inicio, música silenciada de nuevo | 18,34% → 9,21% | 321,8 → 311,0 |

La mediana de uso de CPU bajó en 4 de 4 comparaciones de la pantalla de inicio. La mediana de memoria privada comprometida subió en 3 de 8 estados medidos. Los recuentos se basan en las medianas redondeadas de la tabla. Las mediciones incluyen la primera visita a Información y otra posterior en la misma sesión.

En otra prueba, el reproductor del menú cerró su contexto de audio unos 15,0 segundos después de silenciarlo. La posición de reproducción siguió avanzando. Al reactivar el sonido, la música se oyó cerca de la posición esperada. Cerrar el contexto de audio no garantiza una reducción inmediata del uso de memoria en <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Si una solicitud pendiente impide el primer intento, el lanzador vuelve a intentar suspender el navegador. En el primer ciclo de minimización y restauración, el lanzador registró la suspensión de <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 en 0 de 4 pruebas antes del cambio y en 4 de 4 después.

<details>
<summary>Intervalos de las muestras y método de prueba</summary>

| Estado del lanzador | Métrica | Rango anterior | Rango actualizado |
| --- | --- | --- | --- |
| Inicio, música en reproducción | CPU (%) | 35,73–43,33 | 14,98–16,69 |
| Inicio, música en reproducción | Memoria privada comprometida (MiB) | 290,4–292,3 | 283,9–286,4 |
| Inicio, música silenciada | CPU (%) | 14,83–17,64 | 9,05–10,45 |
| Inicio, música silenciada | Memoria privada comprometida (MiB) | 281,9–285,8 | 277,7–284,4 |
| Información, 2–10 s | CPU (%) | 5,07–8,58 | 2,73–5,46 |
| Información, 2–10 s | Memoria privada comprometida (MiB) | 309,8–427,4 | 356,9–423,5 |
| Información, 12–20 s | CPU (%) | 1,76–9,17 | 1,76–8,39 |
| Información, 12–20 s | Memoria privada comprometida (MiB) | 298,9–342,7 | 301,1–329,6 |
| Minimizado tras una solicitud con retraso | CPU (%) | 0,78–2,50 | 0,16–0,78 |
| Minimizado tras una solicitud con retraso | Memoria privada comprometida (MiB) | 290,1–297,2 | 253,0–269,5 |
| Inicio, música de nuevo en reproducción | CPU (%) | 38,39–43,54 | 15,14–20,12 |
| Inicio, música de nuevo en reproducción | Memoria privada comprometida (MiB) | 307,4–380,4 | 302,7–394,9 |
| Información, segunda visita | CPU (%) | 1,09–4,53 | 0,78–3,28 |
| Información, segunda visita | Memoria privada comprometida (MiB) | 326,8–391,4 | 312,9–316,9 |
| Inicio, música silenciada de nuevo | CPU (%) | 15,29–20,76 | 7,34–10,14 |
| Inicio, música silenciada de nuevo | Memoria privada comprometida (MiB) | 313,6–331,4 | 307,5–316,4 |

Se hicieron cuatro pares de pruebas, con cada versión en primer lugar dos veces. Cada ejecución usó un perfil local nuevo. Medimos cada estado de la pantalla de inicio y la ventana minimizada durante 10 segundos. En la primera visita a Información tomamos dos muestras de 8 segundos, de 2 a 10 segundos y de 12 a 20 segundos tras abrir la página. La primera muestra sin sonido empezó 17 segundos después de silenciar el reproductor. Para comprobar el reintento tras minimizar la ventana, el script programó una respuesta simulada para 5,1 segundos después. Tras restaurar la ventana, confirmamos que la solicitud simulada había terminado en menos de nueve segundos. La muestra de 10 segundos comenzó nueve segundos después de minimizar la ventana.

Tras un segundo ciclo de minimizar y restaurar, el script midió otros 10 segundos en cada estado mientras se reproducía música en Inicio, se consultaba Información y se volvía a Inicio con la música silenciada. Las mediciones empezaron al menos 95 segundos después de iniciar la sesión. La última muestra comenzó 18 segundos después de silenciar la música.

La primera muestra de la pantalla de inicio comenzó tras 16 segundos de calentamiento. La contabilidad de trabajos de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows cubrió el comando de inicio y sus descendientes, incluso los procesos breves que se iniciaron y terminaron entre comprobaciones. Restamos el tiempo de CPU del propio proceso de prueba. Para medir la memoria privada comprometida, sumamos una vez por segundo los bytes privados de los procesos secundarios del comando de inicio y sus descendientes. Se excluyeron el proceso que ejecutaba el comando y el de prueba. Calculamos la mediana de cada ejecución y después la mediana de los cuatro resultados. La memoria privada comprometida es distinta de la memoria residente. Este muestreo puede pasar por alto procesos breves y picos. Una lectura de CPU redondeada al 0,00% no descarta actividad breve. La salida de audio permaneció silenciada durante toda la prueba. Comprobamos el estado del reproductor y la posición en la pista antes y después de cada medición de Inicio, incluidas las dos muestras con la música silenciada.

Ejecutamos cada versión desde una copia verificada independiente en un escritorio inactivo de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows para aislar la entrada del puntero. Una ventana en el escritorio activo podría consumir otros recursos. Las tareas en segundo plano y las condiciones de alimentación pueden afectar a las mediciones, sobre todo cuando los intervalos se solapan. Estos resultados no permiten predecir los FPS del juego, el uso total de CPU del sistema ni la autonomía de la batería.

</details>


<details>
<summary>¿Cuánta memoria usa el lanzador al cambiar de página?</summary>

En otra prueba de carga, iniciamos cada versión dos veces y visitamos nueve páginas en todos los idiomas del lanzador. Desplegamos las 113 entradas de Información antes de volver a Inicio. Usamos el mismo PC y activamos la reducción de movimiento en ambas versiones. No forzamos la recolección de basura.

| Momento de la medición | Lanzador anterior (MiB) | Lanzador actualizado (MiB) |
| --- | ---: | ---: |
| Tras 72 visitas a páginas | 1,050,5–1,051,0 | 1,076,2–1,098,5 |
| Tras 30 segundos en Inicio | 539,1–551,9 | 548,8–556,6 |
| Tras otros 30 segundos con la ventana minimizada | 422,8–431,1 | 402,7–410,9 |
| 10 segundos después de restaurar la ventana | 468,1–477,0 | 475,6–481,8 |

Cada intervalo recoge dos mediciones de memoria privada comprometida de los procesos del lanzador, incluido <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2. Esta medida difiere del uso de RAM física y de memoria de vídeo. Ambas versiones liberaron memoria al volver a Inicio. La actualizada usó más justo después de navegar y menos con la ventana minimizada. Estas pruebas breves no permiten determinar el consumo máximo ni descartar una fuga de memoria.

</details>

### Qué sigue activo al pulsar Jugar

Versión anterior para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Esta prueba midió la memoria residente. Incluyó los procesos del navegador mientras el lanzador estaba abierto y la interfaz que seguía activa durante la partida.

| Estado | Procesos incluidos | Memoria residente | CPU | GPU |
| --- | --- | --- | --- | --- |
| Pantalla de inicio visible | Interfaz y seis procesos de <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 | 388,5 MiB | 0,36% | 0,07% |
| Cambios de pestaña con animación | Los mismos siete procesos | 486,0 MiB | 2,54% | 3,56% |
| Minimizado después de la navegación | Los mismos siete procesos | 206,5 MiB | 0,03% | 0,00% |
| Jugando | Solo la interfaz, 12 muestras | 24,8–25,9 MiB | — | — |
| Entrenamiento sin conexión | Solo la interfaz, 11 muestras | 16,4–17,6 MiB | — | — |

Cada una de las tres primeras filas corresponde a un intervalo de muestreo. La prueba de navegación alternó entre Sonido, Trofeos, Controles y Pantalla. En otra prueba de inicio, los procesos del navegador se cerraron al iniciarse el juego. Las dos últimas filas excluyen el juego y su proceso auxiliar. Un guion indica que no se registró ningún valor. Sumar los conjuntos de trabajo puede contar varias veces las páginas compartidas. Estas cifras no determinan un requisito mínimo de RAM.

### Contenido de la ayuda

En una versión anterior, cargar cuatro imágenes de ayuda bajo demanda redujo el documento inicial del lanzador de 4.107.148 a 3.489.252 bytes. En siete muestras aisladas de <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 con el mismo idioma, la mediana del tiempo de creación del contenido de ayuda pasó de 25,5 a 10,6 ms. Las mediciones excluyen el dibujado en pantalla y no abarcan todo el inicio del lanzador. Se puede seguir buscando en los textos completos de las licencias.

Otra versión redujo el documento inicial a 3.235.749 bytes al eliminar fotogramas de demostración sin usar. La versión preliminar del 29 de diciembre ocupa 3.872.216 bytes. Incluye la guía ampliada, las traducciones actualizadas, el perfil del desarrollador y el panel de colaboradores. Las mediciones de tiempo anteriores no cubren estos cambios.

## Almacenamiento local

**¿Vas a importar archivos?** [Comprueba primero el espacio temporal](Installation.md#comprobar-el-espacio-necesario-para-el-archivo). Las cifras siguientes corresponden a una biblioteca existente.

Tamaños lógicos en MiB de los archivos de una biblioteca de desarrollo el 15 de diciembre. Las filas pueden incluir datos de trabajo y contenidos que se solapan. El gran tamaño de la carpeta de trabajo de PCSB00232 es específico de esta biblioteca. No son tamaños de descarga ni requisitos mínimos de espacio en disco.

| Edición | Base | Parche | Preparada con actualización |
|---|---|---|---|
| PCSB00213 | 2286,6 | 425,1 | 2425,8 |
| PCSB00232 | 3629,1 | 363,4 | 6410,3 |
| PCSE00097 | 2239,6 | 380,2 | 2378,6 |
| PCSG00135 | 2201,8 | 345,8 | 2341,5 |

La versión preliminar interna del 29 de diciembre contiene 1.141 archivos con un tamaño lógico total de unos 2,28 GiB. Esto incluye seis entornos de ejecución del juego y unos 1,42 GiB de recursos web del lanzador, que en su mayoría se cargan bajo demanda. Debes aportar por separado los datos del juego original y el software del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. El total cubre solo la carpeta de la versión preliminar. El lanzador interno también necesita archivos auxiliares externos a esa carpeta para cargar perfiles y preparar el juego. Reserva espacio adicional para el archivo original, la extracción temporal, el firmware, las cachés de shaders y las copias de seguridad. Los enlaces físicos pueden reducir el espacio ocupado en disco.

## Red y pruebas repetibles

Una vez preparado, el juego local se ejecuta en tu PC sin un servidor dedicado de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. El lanzador puede descargar el software del sistema de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony y consultar la [lista de colaboradores](TECHNOLOGY.md#datos-locales-y-acceso-a-la-red) en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist. Esta versión no tiene configurado un repositorio de actualizaciones. Las guías externas se abren en tu navegador. El modo [multijugador](ROADMAP.md#multijugador) está previsto, pero no tiene fecha de lanzamiento confirmada. No hay mediciones del uso de recursos de servidores.

Anota el ID del título, el parche, la compilación, el controlador, la resolución, el límite de fotogramas, VSync y el modo de energía. Prepara la caché de shaders y repite dos veces un recorrido. A 30 FPS hay 33,3 ms por fotograma y a 60 FPS, unos 16,7 ms. Cambia un solo ajuste por comparación. Usa el formulario de informes de la guía de la comunidad.

---

[Primeros pasos](../README.md#primeros-pasos) · [Comparar ajustes gráficos](PLAYER.md#gráficos-y-rendimiento) · [Compartir mediciones](Community.md)

---

<sub>[↑ Volver a las pruebas](README.md#pruebas) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
