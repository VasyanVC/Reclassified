# Rendimiento y uso de recursos

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Performance.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Performance.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Performance.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Performance.md) **[<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](Performance.md)** [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Performance.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Performance.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Performance.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primeros-pasos) › [Todas las guías](README.md) › [📊 Pruebas](README.md#pruebas)</sub>

## Elegir una prueba

| Prueba | Lo que muestra | Ámbito |
| --- | --- | --- |
| 🪟 [Lanzador para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](#uso-de-recursos-del-lanzador) | CPU y memoria privada antes y después de la actualización del lanzador | Inicio, Información y ventana minimizada |
| 🔋 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon en batería](#pruebas-de-campaña-con-radeon) | Horas del fotograma en la entrada de la misión | Diez misiones, una base de referencia |
| 🔌 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon en potencia AC](#nuevas-pruebas-con-el-equipo-enchufado) | Variación entre las pruebas | Misiones 1 y 7 |
| 🔁 [Repetibilidad](#repetibilidad-de-los-resultados-de-la-misión-7) | Si el uso de memoria inferior persiste | Misión 7, tres pruebas |
| 💡 [Comparación de iluminación](#prueba-de-iluminación-de-la-misión-1) | Fotogramas medios y lentos después de un cambio de renderización | Misión 1, dos pares |
| 💻 [<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU](#operación-1) | Tasas de fotograma en dos ajustes presets | Operación histórica 1 prueba |

*Comience por igualar su hardware. Los resultados de diferentes GPU, modos de potencia y versiones no son directamente comparables.* · [que coincida con su hardware](Installation.md#comparar-tu-pc)

<sub>[Comparar dos pruebas](Comparison.md) · [Superposición](#impacto-de-la-superposición-en-el-rendimiento) · [Lanzador](#mediciones-del-lanzador) · [Almacenamiento](#almacenamiento-local)</sub>

**¿Cuánta memoria utiliza el lanzador?** Compare CPU y la memoria privada mientras el lanzador es visible o minimizado. El juego tiene sus propios requisitos de memoria. En una prueba anterior, los procesos del navegador se cerraron durante el juego. El shell restante utilizó 24.8–25.9 MiB de memoria residente, excluyendo el juego y su ayudante. [Vea las mediciones anteriores del juego](#qué-sigue-activo-al-pulsar-jugar). · [CPU y memoria privada](#uso-de-recursos-del-lanzador)

**¿Ha cambiado una nueva versión cómo funciona el juego?** [Compare la misma escena dos veces](Comparison.md) y grabe la última versión que funcionó. Un único fotograma lento vale la pena investigar, pero no identifica una regresión.

## Pruebas de campaña con Radeon

15 de diciembre de 2026 · PCSB00232 · portátil <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows en la batería · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · gráficos <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon integrado · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan · 1920 × 1080

**15.24 FPS** a través de 2.400 fotogramas · **65.61 ms** por fotograma · **6 fotogramas** dentro del objetivo 16.67 ms.

La versión actualizada promediaba menos de 60 FPS en cada misión probada. Las mediciones cubren sólo los primeros momentos de diez misiones. No establecen que las misiones puedan completarse. La anterior prueba Operación 1 utilizó un procesador gráfico diferente y una ventana de muestreo. · [anterior Prueba de la Operación 1](#operación-1)

![Tiempo medio por fotograma y percentil 99. Los intervalos medios oscilan entre 56.7 y 80.6 ms.](Campaign.svg)

[Explore todas las 11 muestras](Campaign.csv) · [Compare sus propias pruebas](Comparison.md#comparar-dos-pruebas)

**Leyendo la carta.** Cada punto muestra el intervalo promedio. La marca blanca muestra p99, el tiempo de fotograma en o debajo del cual el 99% de las muestras cayeron. Los IDs de nivel siguen la orden de captura. Una línea más larga significa fotogramas más lentos destacan más del promedio.

<details>
<summary>Encontrar una misión o comparar las dos versiones</summary>

Abra el CSV en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub y filtro para <code>Mission_01</code>. Seleccione un número de fila para compartir esa medición. Filtro para Actualizar para excluir la base de referencia. · <code>Updated</code>

Sólo la primera misión tiene una base de referencia en esta prueba de batería. Su promedio se trasladó de 12.391 a 12.411 FPS mientras que p99 subió de 116.735 a 118.321 ms. Una ejecución por versión con cargas de trabajo ligeramente diferentes no puede establecer una aceleración o una regresión.

</details>

<details>
<summary>Condiciones de prueba y límites de medición</summary>

- Los prefijos ejecutables <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 son <code>2e8afce3</code> (baseline) y <code>acc91ec3</code> (updated). Ambos corrieron directamente con un perfil aislado, audio mudo, películas saltadas y redes desactivadas.
- Ambos utilizaron la presentación FIFO, escala de renderizado 2×, <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA nivel 2 y 16× filtro anisotrópico. <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR y la generación de fotogramas estaban apagados.
- Cada entrada cubre los fotogramas 2201–2440. La ventana termina antes de una pantalla de reingreso posterior en la primera ruta. Cada nuevo fotograma de juego cuenta una vez. En general FPS divide el recuento de fotogramas por tiempo total transcurrido.
- El CSV incluye el recuento de fotogramas dentro del presupuesto, la utilización 3D de GPU y el procesamiento de la memoria residente en MiB. La utilización de GPU por sí sola no puede identificar el costo de un efecto específico.

</details>

## Nuevas pruebas con el equipo enchufado

15 de diciembre de 2026 · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrada · Potencia AC · 2× escala de renderizado · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA nivel 2 · 1920 × 1080 ventana. Cada carrera muestra 240 fotogramas. Comparar a través de una fila. Las muestras de la batería utilizaron una base de referencia separada. · [muestras de batería](#pruebas-de-campaña-con-radeon)

| Misión | Base de referencia FPS | Actualizado FPS | Repetir FPS | Dentro de 16.67 ms a través de las tres pruebas |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11.98 | 11.84 | 14.93 | 0 de 720 |
| 7 | 14.55 | 17.12 | 17.61 | 3 de 720 |

La **Misión 7** corrió más rápido en ambas muestras actualizadas. La Misión 1 tenía diferentes movimientos de combate y cámara. Su primera ejecución actualizada tuvo un peor tiempo en el fotograma de p95 (118.38 ms contra 100.25 ms). Ninguna ruta sostuvo 60 FPS. Estos exámenes cortos no pueden predecir el rendimiento a lo largo de la campaña o la vida de la batería.

[Compare sus propias pruebas](Comparison.md#comparar-dos-pruebas) · [Informar de una regresión](Reports.md#funcionaba-antes)

### Repetibilidad de los resultados de la misión 7

15 de diciembre de 2026 · Prueba de potencia AC separada · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrada · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan

Cada ejecución muestra 240 fotogramas consecutivos al inicio de la Misión 7 con entrada en script y un caché de tono cálido. Estas pruebas utilizaron una base de referencia separada. Compare las tres columnas siguientes entre sí, no con las muestras anteriores de la misión.

| métrica | Inicial | Versión final | La misma versión, repetida |
| --- | ---: | ---: | ---: |
| 🎞️ Promedio FPS | 15.35 | 15.55 | 15.51 |
| Tiempo de fotograma medio | 65.16 ms | 64.31 ms | 64.48 ms |
| 99th tiempo de fotograma percentil | 71.94 ms | 67.92 ms | 67.42 ms |
| Utilización en 3D de GPU | 99.25% | 99.04% | 98.93% |
| Conjunto de trabajo del proceso | 2,707 MiB | 2.559 MiB | 2.716 MiB |

**¿Qué cambió?** Las dos pruebas finales promediaron 15.53 FPS juntos. Ambos perdieron el presupuesto de fotogramas 16.67 ms para 60 FPS. El uso de memoria inferior en la primera carrera no se llevó a cabo a la repetición. La cámara terminó en un ángulo diferente en la repetición, por lo que estos resultados no establecen una aceleración general.

[Cómo comparar versiones](Comparison.md#comparar-dos-pruebas) · [Gráfico de prueba de batería](#pruebas-de-campaña-con-radeon)

## Prueba de iluminación de la misión 1

15 de diciembre de 2026 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · PCSB00232** · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrada · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan FIFO · 2× escala de renderizado · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA nivel 2

Cada ejecución muestra 240 fotogramas al comienzo de la primera misión. La configuración gráfica y la secuencia de entrada se mantuvo igual. El número de llamadas de sorteo varió ligeramente. El segundo par corrió en orden inverso, con la versión actualizada primero.

| Localización de la valla GPU | Promedio FPS | Tiempo de fotograma medio | p95 tiempo del fotograma | p99 tiempo del fotograma |
| --- | ---: | ---: | ---: | ---: |
| Encendida | 13.69 → 15.19 | 73.07 → 65.85 ms | 95.61 → 75.58 ms | 108.80 → 93.44 ms |
| Fuera. | 14.32 → 15.24 | 69.85 → 65.60 ms | 83.70 → 88.15 ms | 104.59 → 98.40 ms |

**Lea cada fila desde la versión de referencia a la versión actualizada.** Los tiempos inferiores del fotograma son mejores. El promedio mejoró en ambos pares, pero con el rastreo apagado, el percentil 95th subió por 4.45 ms. Ninguna ejecución actualizada produjo un fotograma dentro del presupuesto de 16.67 ms para 60 FPS.

<sub>El resultado 15.24 FPS con el rastreo apagado y la batería de diez emisiones promedio ronda al mismo valor. Vienen de diferentes pruebas. · [media de las pruebas con batería en diez misiones](#pruebas-de-campaña-con-radeon)</sub>

## Operación 1

Prueba histórica <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, 6 de diciembre de 2026. Construir 40124763, escala de renderizado 2×, presentación FIFO, 60 blanco FPS. La prueba cubrió 42 pruebas a través de 18 combinaciones de configuración. Cada carrera midió fotogramas 2201–2800, dando 25,200 fotogramas en general. La comparación a continuación selecciona los dos puntos finales. El portátil del proyecto registrado tiene un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RTX 4060 Laptop GPU con 8 GB VRAM, 16 GB RAM y <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro. No hay 8 puntos de referencia del sistema GB disponibles.

Cada célula es la mediana de los resultados de funcionamiento individual. El bajo 1% refleja fotogramas lentos. Dentro de una carrera, p99 es el tiempo de fotograma en o debajo del cual el 99% de las muestras cayeron. RSS mide la memoria del proceso residente. El sistema CPU incluye otros procesos. Estas cifras son para la escena del juego, no el lanzador independiente.

| Ajustes de escenarios | Corresponde | FPS | 1% bajo | p99 ms | Sistema CPU | GPU 3D | RSS MiB | Dedicado GPU MiB |
|---|---|---|---|---|---|---|---|---|
| Más alto | 5 | 60.00 | 52.38 | 17.90 | 10.38% | 36.62% | 921.16 | 794.18 |
| Lo más bajo | 3 | 59.90 | 40.48 | 19.20 | 10.06% | 33.48% | 937.67 | 822.61 |

El ajuste más alto va desde 57.41 a 60.00 FPS a través de cinco pruebas. Su más débil 1% bajo era 16.02 FPS. Los dos presets tenían diferentes recuentos de muestras y estaban tapados. Esto no muestra que la calidad superior es más rápida.

## Impacto de la superposición en el rendimiento

### Prueba repetida en la pantalla de título

15 de diciembre de 2026 · PCSB00232 1.02 · versión actualizada <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · 960 × 544 · FIFO · audio mudo · Potencia AC. En el portátil <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, el probador se alterna entre la pantalla de título y el panel Trophies dos veces. Cada estado promedio dos ventanas de aproximadamente 12 segundos. El muestreo saltó cuatro segundos después de cada toggle.

| Ayudador de juegos y consolas | CPU | GPU | Conjunto de trabajo | Privado compromiso |
| --- | --- | --- | --- | --- |
| Superposición cerrada | 2.89% | 13.87% | 811.7 MiB | 1306.9 MiB |
| Los trofeos abren | 3.05% | 13.93% | 813.3 MiB | 1308.2 MiB |

CPU aquí es una parte de la capacidad total de la máquina. Utilizando los valores redondeados mostrados, abriendo el panel añadió puntos porcentuales 0.16 CPU, puntos 0.06 GPU y 1.6 MiB de memoria residente. Las medidas originales antes de redondear dan puntos 0.15, puntos 0.06 y 1.5 MiB respectivamente. Esta es una prueba de menú estática. No puede predecir la misión FPS o la vida de la batería.

### Prueba anterior de una sola pasada

15 de diciembre de 2026 · Una antes y después de la carrera en 960×544 con audio apagado. Cada estado fue muestreado durante cinco segundos. El panel abierto mostró trofeos en la misma pantalla del título. CPU se mide para todo el proceso de juego, con un núcleo lógico igual al 100%. El parámetro de referencia de escena anterior utiliza CPU de todo el sistema.

| Estado | CPU antes | CPU después | RSS antes (MiB) | RSS después (MiB) |
| --- | --- | --- | --- | --- |
| Cerrado | 29.1% | 35.6% | 822.2 | 814.5 |
| Abierto | 46.9% | 34.4% | 862.0 | 817.7 |
| Cerrado de nuevo | 35.0% | 27.5% | 853.4 | 817.7 |

Con el panel abierto, la segunda prueba usó menos memoria residente. Con el panel cerrado, la primera lectura de uso de la CPU aumentó y la última disminuyó. Estas dos pruebas breves no bastan para determinar si suele reducirse el uso de la CPU, si cambia la tasa de fotogramas o si mejora la autonomía de la batería.

## Mediciones del lanzador

### Uso de recursos del lanzador

29 de diciembre de 2026 · Versiones internas <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Estas pruebas cortas comparan el lanzador anterior con el actualizado en el mismo portátil, conectado a la energía AC. <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 utilizó el <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon GPU integrado con <picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Direct3D 11. Ambas versiones utilizaron un 785 × 569 <picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS pixel viewport a escala 140%. Cada valor es la mediana de cuatro pruebas, mostrada como anterior → actualizada.

| Estado de lanzamiento | CPU (% de un procesador lógico) | Compromiso privado (MiB) |
| --- | --- | --- |
| Home, música tocando | 42.22% → 15.61% | 291.5 → 285.3 |
| Casa, música muda | 16.47% → 9.60% | 283.5 → 282.3 |
| Información, 2 a 10 s | 7.12% → 3.80% | 371.9 → 390.4 |
| Información, 12-20 s | 2.73% → 4.39% | 318.2 → 328.9 |
| Minimizado después de una solicitud retrasada | 1.64% → 0.31% | 294.9 → 261.2 |
| Home, música tocando de nuevo | 41.67% → 16.62% | 332.0 → 344.9 |
| Información, segunda visita | 1.48% → 1.48% | 340.7 → 314.1 |
| Casa, muda de nuevo | 18.34% → 9.21% | 321.8 → 311.0 |

El uso Mediano CPU cayó en 4 de 4 comparaciones de pantalla de inicio. Mediana de compromiso privado subió en 3 de 8 estados medidos. Estos recuentos usan las medianas redondeadas en la mesa. Las mediciones incluyen la primera visita a la Información y una visita de regreso más adelante en el mismo período de sesiones.

En otra prueba, el reproductor del menú cerró su contexto de audio unos 15.0 segundos después de silenciarlo. La posición de reproducción siguió avanzando. Al reactivar el sonido, la música se oyó cerca de la posición esperada. Cerrar el contexto de audio no garantiza una reducción inmediata del uso de memoria en <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Si una solicitud pendiente impide el primer intento, el lanzador vuelve a intentar suspender el navegador. En el primer ciclo de minimización y restauración, el lanzador registró la suspensión de <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 en 0 de 4 pruebas antes del cambio y en 4 de 4 después.

<details>
<summary>Gamas de muestra y método de prueba</summary>

| Estado de lanzamiento | métrica | Rango anterior | Rango actualizado |
| --- | --- | --- | --- |
| Home, música tocando | CPU (%) | 35.73–43.33 | 14.98–16.69 |
| Home, música tocando | Compromiso privado (MiB) | 290.4–292.3 | 283.9–286.4 |
| Casa, música muda | CPU (%) | 14.83–17.64 | 9.05–10.45 |
| Casa, música muda | Compromiso privado (MiB) | 281.9–285.8 | 277.7–284.4 |
| Información, 2 a 10 s | CPU (%) | 5.07–8.58 | 2.73–5.46 |
| Información, 2 a 10 s | Compromiso privado (MiB) | 309.8–427.4 | 356.9–423.5 |
| Información, 12-20 s | CPU (%) | 1.76–9.17 | 1.76–8.39 |
| Información, 12-20 s | Compromiso privado (MiB) | 298.9–342.7 | 301.1–329.6 |
| Minimizado después de una solicitud retrasada | CPU (%) | 0.78–2.50 | 0.16–0.78 |
| Minimizado después de una solicitud retrasada | Compromiso privado (MiB) | 290.1–297.2 | 253.0–269.5 |
| Home, música tocando de nuevo | CPU (%) | 38.39–43.54 | 15.14–20.12 |
| Home, música tocando de nuevo | Compromiso privado (MiB) | 307.4–380.4 | 302.7–394.9 |
| Información, segunda visita | CPU (%) | 1.09–4.53 | 0.78–3.28 |
| Información, segunda visita | Compromiso privado (MiB) | 326.8–391.4 | 312.9–316.9 |
| Casa, muda de nuevo | CPU (%) | 15.29–20.76 | 7.34–10.14 |
| Casa, muda de nuevo | Compromiso privado (MiB) | 313.6–331.4 | 307.5–316.4 |

La prueba usó cuatro pares de pruebas, con cada versión yendo primero dos veces. Cada carrera utilizó un nuevo perfil local. Midemos cada estado de casa y la ventana minimizada durante 10 segundos. En la primera visita a la Información, tomamos dos muestras de 8 segundos cada una, de 2 a 10 segundos y de 12 a 20 segundos después de la apertura de la página. La primera muestra muda comenzó 17 segundos después de mutar al jugador. Para probar la reiniciación después de minimizar la ventana, el script programó una respuesta simulada para 5.1 segundos más tarde. Después de restaurar la ventana, confirmamos que la solicitud simulada había terminado en menos de nueve segundos. La muestra de 10 segundos comenzó nueve segundos después de la minimización.

Después de un segundo ciclo de minimización y restauración, el guión midió otros 10 segundos en cada estado mientras tocaba música en casa, leía información y regresaba a casa con la música muda. Estas mediciones comenzaron al menos 95 segundos en el período de sesiones. La última muestra comenzó 18 segundos después de la mutación.

La primera muestra de la pantalla de inicio comenzó después de un calentamiento de 16 segundos. La contabilidad de empleo <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows cubrió el comando de lanzamiento y sus descendientes, incluyendo procesos de corta duración que comenzaron y salieron entre cheques. Hemos restado el tiempo CPU del proceso de prueba. Para el compromiso privado, resumimos los bytes privados de los procesos infantiles del comando de lanzamiento y sus descendientes una vez por segundo. Esto excluyó el envoltorio de comandos y el proceso de prueba. Tomamos la mediana para cada carrera, luego la mediana de esos cuatro resultados. El compromiso privado difiere de la memoria residente. Estas muestras pueden faltar procesos y picos de corta duración. Una lectura de CPU redondeada de 0.00% no descarta actividad breve. La salida de audio fue removida a lo largo de todo. Revisamos el estado del jugador y la posición en la pista antes y después de cada medición de Home, incluyendo ambas muestras mudas.

Corrimos cada versión de una copia independiente y verificada en un escritorio <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows inactivo para aislar la entrada de puntero. Una ventana en el escritorio activo puede utilizar diferentes recursos. Las tareas de fondo y las condiciones de potencia pueden afectar las mediciones, especialmente cuando se superponen los rangos. Estos resultados no pueden predecir los índices del juego, el uso total del sistema CPU o la vida de la batería.

</details>


<details>
<summary>¿Cuánta memoria utiliza el lanzador después de cambiar páginas?</summary>

En una prueba de estrés separada, comenzamos cada versión dos veces y visitamos nueve páginas en cada idioma de lanzamiento. Ampliamos todas las 113 entradas en Información antes de regresar a casa. Usamos el mismo PC y el movimiento reducido en ambas versiones. No forzamos la recolección de basura.

| Cuando tomamos la muestra | El lanzador anterior (MiB) | El lanzador actualizado (MiB) |
| --- | ---: | ---: |
| Después de 72 visitas de página | 1,050.5–1,051.0 | 1,076.2–1,098.5 |
| Después de 30 segundos en casa | 539.1–551.9 | 548.8–556.6 |
| Después de otros 30 segundos minimizados | 422.8–431.1 | 402.7–410.9 |
| 10 segundos después de restaurar la ventana | 468.1–477.0 | 475.6–481.8 |

Cada gama muestra dos observaciones de compromiso privado a través de los procesos del lanzador, incluyendo <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2. El compromiso privado difiere tanto del uso físico RAM como del uso de la memoria de vídeo. Ambas versiones publicaron la memoria después de regresar a Home. La versión actualizada se utiliza más justo después de la navegación y menos mientras se minimiza. Estos cheques breves no pueden establecer el uso máximo o descartar una fuga de memoria.

</details>

### Qué sigue activo al pulsar Jugar

Versión <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows anterior. Esta prueba midió la memoria residente. Contó los procesos del navegador mientras que el lanzador estaba abierto y la shell restante durante el juego.

| Estado | Procesos contados | Memoria de residentes | CPU | GPU |
| --- | --- | --- | --- | --- |
| Hogar visible | Shell y seis procesos <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 | 388.5 MiB | 0.36% | 0.07% |
| Cambios de pestañas animados | Los mismos siete procesos | 486.0 MiB | 2.54% | 3.56% |
| Minimizado después de la navegación | Los mismos siete procesos | 206.5 MiB | 0.03% | 0.00% |
| Jugando | Shell alone, 12 samples | 24.8–25.9 MiB | — | — |
| Entrenamiento sin conexión | Shell alone, 11 samples | 16.4–17.6 MiB | — | — |

Las tres primeras filas cubren una ventana de muestreo. La prueba de navegación cambió entre Sonido, Trofeos, Controles y Pantalla. En una prueba de lanzamiento separada, los procesos del navegador salieron cuando el juego comenzó. Las dos últimas filas excluyen el juego y su ayudante. Un dash significa que no se registró ningún valor. Añadir conjuntos de trabajo puede contar páginas compartidas más de una vez. Estos números no pueden establecer un requisito mínimo de RAM.

### Contenido de la ayuda

En una versión anterior, cargar cuatro imágenes de ayuda a la demanda redujo el documento de entrada del lanzador de 4,107,148 a 3,489,252 bytes. En siete muestras <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 aisladas utilizando el mismo local, mediana de tiempo para construir el contenido de ayuda pasó de 25.5 a 10.6 ms. Estas mediciones excluyen la pintura y no miden la puesta en marcha total del lanzador. Los textos completos de licencia siguen siendo verificables.

Otra versión redujo el documento de entrada a 3.235.749 bytes eliminando los fotogramas de demostración no utilizados. La vista previa del 29 de diciembre utiliza 3,872,216 bytes. Incluye la guía ampliada, traducciones actualizadas, el perfil del desarrollador y el tablero de apoyo. Las mediciones de tiempo anteriores no cubren estos cambios.

## Almacenamiento local

**¿Planeando una importación?** [Compruebe el espacio temporal primero](Installation.md#comprobar-el-espacio-necesario-para-el-archivo). Las cifras a continuación describen una biblioteca existente.

Tamaños de archivos lógicos en MiB, desde una biblioteca de desarrollo el 15 de diciembre. Las filas pueden incluir datos de trabajo y el contenido superpuesto. El gran árbol de trabajo PCSB00232 es específico para esta biblioteca. Estos valores no son tamaños de descarga o requisitos mínimos de disco.

| Edición | Base | Patch | Preparado con actualización |
|---|---|---|---|
| PCSB00213 | 2286.6 | 425.1 | 2425.8 |
| PCSB00232 | 3629.1 | 363.4 | 6410.3 |
| PCSE00097 | 2239.6 | 380.2 | 2378.6 |
| PCSG00135 | 2201.8 | 345.8 | 2341.5 |

La vista previa interna del 29 de diciembre contiene 1.141 archivos que totalizan alrededor de 2.28 GiB por tamaño lógico. Esto incluye seis tiempos de juego y aproximadamente 1.42 GiB de recursos web de lanzadores, la mayoría de los cuales cargan a la demanda. Usted debe suministrar los datos originales del juego y el software del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita por separado. El total cubre la carpeta de previsualización solamente. El lanzador interno también necesita archivos de soporte fuera de esa carpeta para cargar perfiles y preparar el juego. Permitir espacio extra para el archivo original, extracción temporal, firmware, cajas de tono y respaldos. Los enlaces duros pueden reducir el espacio utilizado en el disco.

## Red y pruebas repetibles

El juego local preparado se ejecuta en su PC sin un servidor <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified dedicado. El lanzador puede descargar el software del sistema de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony y buscar la [lista de partidarios](TECHNOLOGY.md#datos-locales-y-acceso-a-la-red) de <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist. Esta versión no tiene un repositorio de actualización configurado. Guías externas abren en su navegador. [Multiplayer](ROADMAP.md#multijugador) está planificado, sin fecha de lanzamiento confirmada. No hay mediciones de recursos del servidor disponibles.

Título de registro ID, parche, versión, controlador, resolución, cap, VSync y modo de potencia. Calentar los shaders y repetir una ruta dos veces. A 30 FPS un fotograma tiene 33.3 ms, a 60 FPS sobre 16.7 ms. Cambiar sólo un ajuste por comparación. Utilice el formulario de presentación de informes en la guía comunitaria.

---

[Primeros pasos](../README.md#primeros-pasos) · [Compare la configuración de gráficos](PLAYER.md#gráficos-y-rendimiento) · [Compartir mediciones](Community.md)

---

<sub>[↑ Volver a las pruebas](README.md#pruebas) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
