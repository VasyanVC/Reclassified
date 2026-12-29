# Guía del proyecto

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Projects.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Projects.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Projects.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Projects.md) **[<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](Projects.md)** [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Projects.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Projects.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Projects.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primeros-pasos) › [Todas las guías](README.md) › [🧩 Documentación de referencia del proyecto](README.md#documentación-de-referencia-del-proyecto)</sub>

[🧩 Avisos sobre los componentes](Notices.md) · [📜 Licencias](Rights.md) · [👥 Créditos](#créditos) · [Con ayuda de IA](AI.md)

## Qué utiliza Reclassified

| Proyecto | Función |
| --- | --- |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Traducción estatica y el tiempo de ejecución que proporciona los servicios <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita utilizados por este juego. |
| [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) y [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | Compilar la C generada y el tiempo de ejecución de host para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. |
| [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | [Reconstrucción <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR](PLAYER.md#amd-fsr) y afilado <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS en el menú gráfico. |
| [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL) y [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | Integración de ventanas, dispositivos y gráficos en el objetivo PC actual. |

Vea los avisos del componente para los detalles de la licencia. El proyecto se mantiene independientemente por [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC). · [avisos sobre los componentes](../../../docs/NOTICES.txt)

## Cómo abordan el problema otros proyectos

Estas referencias describen otras implementaciones. La inclusión de un proyecto aquí no implica código compartido, compatibilidad, aprobación o afiliación.

| Pregunta | Lectura adicional |
| --- | --- |
| ¿Cómo un recompilador estático maneja el flujo de control? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) y [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) traducción de documentos para diferentes procesadores. |
| ¿Cómo usan los puertos de juego estas herramientas? | [<picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) utiliza <picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp. [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) utiliza el <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK. |
| ¿Por qué un programa traducido necesita un tiempo de ejecución? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) y [<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) ilustran el tiempo de ejecución y la integración de la plataforma. |
| ¿Por qué manejar los programas GPU por separado? | [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp) documenta una herramienta de traducción gráfica para <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified utiliza la ruta gráfica <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. |
| ¿Qué hace un documento de proyecto <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita específico para el juego? | [<picture><img src="../../../docs/marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ss-delta](https://github.com/vita-recomps/ss-delta), [<picture><img src="../../../docs/marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;utakata](https://github.com/vita-recomps/utakata) y [<picture><img src="../../../docs/marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) describen su propia configuración, controles y estado. Siga la [guía de instalación <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](Installation.md) para este juego. |
| ¿Cómo un emulador multi-títulos reporta compatibilidad? | [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K), [<picture><img src="../../../docs/marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2) y [<picture><img src="../../../docs/marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3) organizan soporte alrededor de diferentes juegos y sistemas. |
| ¿Dónde puedo explorar herramientas de análisis y proyectos de conservación? | [<picture><img src="../../../docs/marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra) proporciona herramientas de ingeniería inversa. Impresionantes Decompilaciones del juego y impresionantes proyectos independientes del índice Decomp Games. · [impresionantes descompilaciones del juego](https://github.com/CharlotteCross1998/awesome-game-decompilations) · [Juegos impresionantes descompuestas](https://github.com/SubmitGame/awesome-decomp-games) |

## Comparación de enfoques

La recompilación estática traduce las instrucciones de la máquina antes de jugar. La descomposición recupera una representación de alto nivel para el análisis. La emulación proporciona el comportamiento esperado del hardware original o entorno de software. Un proyecto puede combinar estas técnicas. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ejecuta la lógica del juego traducido junto a las implementaciones de los servicios del sistema el uso del juego.

[Volver al README](../README.md#primeros-pasos) · [Lea la guía técnica](TECHNOLOGY.md)

<details open><summary><strong>🔎 Otros proyectos estudiados durante el desarrollo</strong></summary>

#### Proyectos analizados y sus diferencias

<p><strong>Recompilación estática.</strong> La documentación de <a href="https://github.com/N64Recomp/N64Recomp"><picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp</a>, <a href="https://github.com/hedge-dev/XenonRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp</a>, <a href="https://github.com/hedge-dev/XenosRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp</a>, <a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue</a> y <a href="https://github.com/andrewrk/jamulator"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;jamulator</a> muestra distintos métodos para traducir código máquina, procesar shaders y ejecutar programas en distintas plataformas y con diferentes formatos de datos.</p>

<p><strong>Datos suministrados por el usuario.</strong> <a href="https://github.com/Zelda64Recomp/Zelda64Recomp"><picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp</a>, <a href="https://github.com/hedge-dev/UnleashedRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;UnleashedRecomp</a> y <a href="https://github.com/HarbourMasters/Shipwright"><picture><img src="../../../docs/marks/harbourmasters.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ship of Harkinian</a> explican que el usuario debe aportar una copia compatible del juego. <a href="https://github.com/OpenMW/openmw"><picture><img src="../../../docs/marks/openmw.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenMW</a> y <a href="https://github.com/scummvm/scummvm"><picture><img src="../../../docs/marks/scummvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ScummVM</a> describen cómo proporcionar los datos del juego. Son ejemplos útiles para documentar la configuración inicial. Cada distribución necesita su propio inventario.</p>

<p><strong>Significado de estas referencias.</strong> Consultar la documentación de otros proyectos no implica que se haya incorporado su código, que exista una colaboración ni que sus licencias se apliquen a <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Las dependencias utilizadas se indican por separado. Cuando un proyecto especifica qué recursos excluye, esa información solo se refiere a su propio paquete.</p>

#### Recompiladores y SDK analizados

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> y <a href="https://github.com/sp00nznet/vitarecomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaRecomp</a>. Esta versión se basa en <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. El proyecto independiente <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;sp00nznet/vitarecomp describe el análisis de binarios, la traducción de <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> a C y las bibliotecas de ejecución. Que distintas herramientas tengan nombres parecidos en varios repositorios no demuestra el origen de los archivos. Los créditos corresponden a las fuentes realmente utilizadas.</p>

<p><a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK</a> y <a href="https://github.com/zonehammer/conan-recomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled</a>. <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue documenta las herramientas y el entorno de ejecución para proyectos de <a href="https://www.xbox.com/"><picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360</a> y reconoce la contribución de <a href="https://github.com/xenia-project/xenia"><picture><img src="../../../docs/marks/xenia-project.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xenia</a>. <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled explica la traducción de código <picture><img src="../../../docs/marks/chip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerPC a C++ para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 y distingue la licencia de su código de las de sus dependencias. Ambos proyectos se estudiaron como ejemplos de arquitectura y atribución.</p>

<p><a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> y bibliotecas de apoyo. Los archivos de cabecera, los identificadores de funciones y los programas de ejemplo tienen finalidades distintas. <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ cita la base de datos de identificadores de <picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK como fuente para asociar los identificadores numéricos con sus nombres. Esto no otorga derechos sobre la implementación del software del sistema del proveedor.</p>
</details>

## Desarrollador

Soy [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC), un desarrollador independiente. Vivo en la Federación <picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt="Flag of Russia"/></picture>&nbsp;Rusa / República de Crimea / Ciudad <picture><img src="../../../docs/marks/crimea.svg" width="20" height="23" align="absmiddle" alt="Coat of arms of Crimea"/></picture>&nbsp;Hero de Sebastopol. Tengo entre 20 y 35 años. Me entrené como economista y especialista en finanzas. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified es mi primer proyecto. Quiero que la gente sea capaz de jugar los juegos que aman independientemente de la plataforma original. Es por eso que apoyo el desarrollo abierto que ayuda a mantener los juegos accesibles. Trabajo en el puerto <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, diseñar el lanzador y revisar cambios antes de cada versión.

Respeto los [derechos de autor](Rights.md#distribución-y-atribución). Para mí, eso significa usar material legalmente, acreditar a los creadores y cumplir con los términos de licencia. Hacer juegos más accesibles nunca justifica violar los derechos de sus creadores.

Ejecuto este proyecto no comercial de forma independiente. Uso [herramientas AI](AI.md#herramientas-de-ia-para-el-desarrollo), establecer los objetivos, revisar los resultados y decidir qué cambios incluir. Planeo publicar versiones en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub cuando estén listas para su distribución. El soporte en <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty es opcional.

[Mi página <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty](https://boosty.to/vasyanvc) · [Panel de colaboradores](#panel-de-colaboradores) · [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

## Créditos

| Proyecto o herramienta | Papel en <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Perfiles <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- | --- |
| [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | Dirección del proyecto, adaptación del juego, lanzador, interfaz y pruebas | [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Recopilador estatico y tiempo de ejecución | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [Contributors](#colaboradores-de-project-nativ) |
| <picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [GLM](https://docs.z.ai/guides/overview/overview) via <picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ZCode](https://zcode.z.ai/en) | Implementación básica, arquitectura y límites de módulos | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://www.deepseek.com/) via <picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [OpenCode](https://opencode.ai/docs/) | Asistencia primaria con pruebas, correcciones de errores, rendimiento, integración de características y diseño de interfaces | <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Ayuda adicional revisar los registros de versiones, hacer correcciones específicas y comprobar el rendimiento, los flujos de trabajo y la interfaz para las regresiones | [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [Repositorio de <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex](https://github.com/openai/codex) |

<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC mantiene <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified y toma decisiones de liberación. Las últimas tres entradas son herramientas de desarrollo. El juego no requiere cuenta AI o clave API. [Cómo se utilizó AI](AI.md#herramientas-y-responsabilidades)

<details><summary>Explore el trabajo detrás de estos créditos</summary>

| ¿Qué cambió? | Historia de <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- |
| Panorama general y situación del proyecto | [Revisiones README](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| Resultados medidos | [Revisiones de la guía de ejecución](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| Autorización y reconocimientos | [Revisiones de créditos](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| Recopilador de corriente y tiempo de funcionamiento | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ se compromete](https://github.com/TheLostPantheon/nativ/commits/main/) |

Los tres primeros enlaces rastrean la documentación de este repositorio. Un cambio de corriente puede tomar tiempo para llegar a una versión <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified.

</details>

### Colaboradores de Project Nativ

ElPantheon perdido desarrolla Nativ. Su lista de colaboradores también acredita a las siguientes personas para el código, la investigación o las ideas utilizadas arriba. · [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [lista de contribuyentes](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md)

- [Tzeentchnet](https://github.com/Tzeentchnet) — <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows firmware reporting, documentación de versiones y análisis de gráficos.
- [Luufen](https://github.com/Luufen) — caching versión en tiempo de ejecución, decodificación de audio y manejo de instrucciones.
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) — soporte para texturas paletizadas.
- [nckstwrt](https://github.com/nckstwrt) — una solución para las lecturas hechas después de la descompresión.

[Revisión de fuentes](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [Aviso de licencia de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](../../../docs/NOTICES.txt#L30) · [Sugerir una corrección de crédito](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### Historia del proyecto

<details open><summary><strong>👥 Funciones de desarrollo en las propias palabras del autor</strong></summary>

<p><a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a></p>

<p><strong>Project Creator</strong> — Defino la visión del proyecto y decido qué funciones originales conservar en PC.</p>

<p><strong>Game Producer</strong> — Planifico las etapas del proyecto, priorizo las sugerencias de los jugadores y decido qué cambios incluir en cada actualización.</p>

<p><strong>Visual Designer</strong> — Diseño la identidad visual, los logotipos, la tipografía y las animaciones de las ventanas.</p>

<p><strong>UI/UX Designer</strong> — Diseño la navegación, la búsqueda y los paneles de ajustes que se adaptan al tamaño de la ventana.</p>

<p><strong>UI Programmer</strong> — Implemento las transiciones entre paneles, la navegación entre los elementos de la interfaz con el mando y el guardado de ajustes entre sesiones.</p>

<p><strong>Launcher Developer</strong> — Desarrollo la configuración inicial, la verificación de ediciones, la base de datos y la migración de perfiles.</p>

<p><strong>Tools Engineer</strong> — Desarrollo herramientas para comparar fotogramas, verificar recursos y diagnosticar problemas en las compilaciones.</p>

<p><strong>HUD Programmer</strong> — Desarrollo el editor del HUD y ajusto la escala, los puntos de anclaje y la alineación de los contadores, las indicaciones y los iconos de los botones.</p>

<p><strong>PC Port Engineer</strong> — Integro el entorno de ejecución de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ con el lanzador y adapto el inicio del juego a <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64.</p>

<p><strong>Graphics Programmer</strong> — Implemento los ajustes de resolución de renderizado y campo de visión, así como las vistas previas para comparar la imagen antes y después de cada cambio.</p>

<p><strong>Rendering Engineer</strong> — Compruebo los fotogramas generados con <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan, el renderizado de las sombras y la composición del HUD a distintas resoluciones.</p>

<p><strong>Technical Artist</strong> — Comparo la iluminación, el color y el brillo con grabaciones del juego original y ajusto la gamma y el detalle de las sombras.</p>

<p><strong>Shader Programmer</strong> — Adapto el procesamiento de imágenes en los shaders y compruebo el suavizado de bordes, la nitidez y la corrección del color en escenas en movimiento.</p>

<p><strong>Performance Engineer</strong> — Analizo los tiempos de cada fotograma, optimizo la preparación de shaders y configuro la supervisión del rendimiento.</p>

<p><strong>Input Programmer</strong> — Implemento los controles de ratón, teclado y mando, la reasignación de acciones y la vibración.</p>

<p><strong>Gameplay Programmer</strong> — Implemento los controles de postura, las opciones de entrenamiento y los modificadores de juego integrados.</p>

<p><strong>Systems Designer</strong> — Defino cómo afectan los ajustes de entrenamiento al progreso y qué resultados se guardan en el perfil del jugador.</p>

<p><strong>Audio Programmer</strong> — Implemento controles de volumen independientes para los diálogos, la música y los efectos, y añado muestras de audio al menú.</p>

<p><strong>Localization Specialist</strong> — Traduzco los textos del lanzador y compruebo que se ajusten al espacio disponible en los menús y las indicaciones.</p>

<p><strong>Technical Writer</strong> — Redacto guías de configuración y recuperación de perfiles, descripciones de ajustes y notas sobre las licencias.</p>

<p><strong>QA Tester</strong> — Pruebo los modos Operaciones, Contrarreloj y Enemigos. Reproduzco los problemas notificados y verifico las correcciones.</p>

<p><strong>QA Automation Engineer</strong> — Automatizo las pruebas del lanzador en varios idiomas y tamaños de ventana y reproduzco los fotogramas grabados para detectar regresiones.</p>

<p><strong>Build Engineer</strong> — Compilo el entorno de ejecución y el lanzador para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 y verifico el contenido del paquete y los valores hash de los archivos.</p>

<p>El equipo <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> desarrolló la tecnología de recompilación estática subyacente. Ver Derechos y términos para el juego original y los créditos de activos. · <a href="Rights.md#créditos-derechos-y-licencias">Derechos y condiciones</a></p>
</details>

<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified para <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita © 2012 <picture><img src="../../../docs/marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### Bibliotecas y recursos gráficos

- [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/), [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) y [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) — los gráficos anfitriones, las tecnologías de plataforma y compilador.

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocypher](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="../../../docs/marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Juego](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

Estimado ImGui ([ocornut](https://github.com/ocornut)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Dear ImGui](https://github.com/ocornut/imgui) · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa) ([iryoku](https://github.com/iryoku)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb) ([nada](https://github.com/nothings)s)

[Textos de licencia y avisos de componentes](../../../docs/NOTICES.txt)

<details open><summary><strong>🧭 Objetivos de los proyectos, mantenimiento y apoyo voluntario</strong></summary>

#### Objetivos y distribución del proyecto

<p><strong>Propósito.</strong> Usa el lanzador para preparar los archivos, seleccionar un perfil e iniciar el juego con los ajustes guardados. Si varias personas comparten un PC, crea perfiles separados para que cada una tenga sus propias partidas guardadas y sus propios controles.</p>

<p><strong>Condiciones de distribución.</strong> La licencia de cada componente regula su uso, modificación y distribución. La distribución gratuita de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified no impone restricciones adicionales a los derechos otorgados por esas licencias.</p>

<p>Esta versión solo ejecuta <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a>. El lanzador elige el entorno de ejecución según la edición y la versión del juego. Este entorno compara los hashes <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> de los componentes necesarios con los valores conocidos. Cambiar el nombre de otro juego no altera esos hashes. Si no coinciden, el juego no se inicia.</p>

#### Mantenimiento y actualizaciones del proyecto

<p><strong>El papel del autor.</strong> <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> se encarga de la adaptación del juego, la interfaz del lanzador y la integración con los ajustes de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified se basa en <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Cada proyecto decide por su cuenta cuándo y qué publicar.</p>

<p><strong>Diferencias de versión.</strong> Los controles, la distribución del HUD, las opciones gráficas y la preparación de los datos pueden diferir de los del juego original y de otras compilaciones de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Las instrucciones para otras versiones pueden indicar carpetas, comandos o formatos de configuración distintos.</p>

<p><strong>Publicación de versiones.</strong> El autor <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified selecciona cambios, verifica la compatibilidad y decide cuándo publicar. Los cambios de corriente no se incorporan automáticamente. Antes de actualizar, compruebe la versión instalada en el menú de perfil, lea notas de liberación y exporta su perfil. Las actualizaciones de lanzamiento y los parches de juego se distribuyen por separado.</p>

#### Apoyo voluntario al autor

<p>El soporte es opcional. Visite <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> en su navegador para suscribirse o hacer una contribución única. También puede utilizar el enlace o código QR en la pantalla de inicio del lanzador o en Información. Antes de contribuir, comprueba que el creador es <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>.</p>

<p><strong>Igualdad de acceso.</strong> El acceso a la aplicación, sus funciones y las actualizaciones no depende de tus aportaciones. El apoyo económico no otorga derechos sobre el juego ni atención prioritaria, y tampoco garantiza que se añada una función.</p>

<p><strong>Pagos.</strong> El lanzador no acepta pagos ni solicita datos de pago. Antes de transferir dinero, comprueba el destinatario, las comisiones, las normas de reembolso y las condiciones de privacidad del servicio de pago. No se garantiza que la aportación se considere benéfica ni que dé derecho a ventajas fiscales. Su tratamiento jurídico depende de las circunstancias y de la legislación aplicable.</p>
</details>


## Panel de colaboradores

La pantalla de inicio muestra una vista previa. Cuando los nombres están disponibles, amplíe la lista para buscar un apodo o saltar a un grupo. En una ventana compacta, tablero de soporte abierto. Puede ampliar el código <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty QR. Si una actualización está pendiente, cierre el código ampliado y la tabla ampliada para verla.

| Sección | ¿Qué aparece? |
| --- | --- |
| ₽ **Donaciones de una sola vez** | Apodos y cantidades en rublos. La lista es ordenada por el apodo, independientemente de la cantidad. |
| 🎖️ **Suscripciones** | Marshal, General, Capitán, Sargento y Privado, en ese orden. Cada grupo enumera apodos sin precios de suscripción. Los grupos vacíos permanecen ocultos. |

Los nombres que comienzan con 0–9 aparecen primero, seguidos por nombres que comienzan con A–Z o a–z, luego todos los otros nombres. Dentro de cada grupo, los números se clasifican naturalmente, por lo que 2Fox viene antes de 12Fox.

Actualizo la lista de apoyo público manualmente. Un pago no añade automáticamente un nombre. El lanzador revisa la lista en la pantalla de inicio y puede mostrar una copia caché fuera de línea. Para obtener más información, consulte el [acceso a la red](TECHNOLOGY.md#datos-locales-y-acceso-a-la-red) y la [solución de problemas](../SUPPORT.md#panel-de-colaboradores). Mantenga los datos de pago y los recibos de los informes públicos. · [public supporter list](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Full wordmark](../../../docs/reclassified-wordmark.svg) · [Marca corta](../../../docs/reclassified-app-icon.svg) · [Volver al inicio](../README.md#primeros-pasos)

---

<sub>[↑ Volver a la documentación de referencia del proyecto](README.md#documentación-de-referencia-del-proyecto) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
