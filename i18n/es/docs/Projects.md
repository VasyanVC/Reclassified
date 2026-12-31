# Guía del proyecto

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Selecciona un idioma</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Projects.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Projects.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Projects.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Projects.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Projects.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Projects.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Projects.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Projects.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primeros-pasos"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Todas las guías</a> › <a href="README.md#documentación-de-referencia-del-proyecto">🧩 Documentación de referencia del proyecto</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Código fuente y compilación](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Temas relacionados del lanzador</strong></summary>

Abre la sección de información del lanzador y elige una categoría o usa los enlaces para leer los mismos temas aquí.

- 📦 **<a href="../../../docs/guide/es.md#03-configuración-e-inicio">03 Configuración e inicio</a>** — <a href="../../../docs/guide/es.md#apoyo-voluntario-al-autor">Apoyo voluntario al autor</a>
- 🛠️ **<a href="../../../docs/guide/es.md#07-mi-trabajo-en-el-proyecto">07 Mi trabajo en el proyecto</a>** — <a href="../../../docs/guide/es.md#mi-trabajo-en-el-proyecto">Mi trabajo en el proyecto</a>
- ⚙️ **<a href="../../../docs/guide/es.md#08-tecnología-y-datos">08 Tecnología y datos</a>** — <a href="../../../docs/guide/es.md#proyectos-analizados-y-sus-diferencias">Proyectos analizados y sus diferencias</a> · <a href="../../../docs/guide/es.md#recompiladores-y-sdk-analizados">Recompiladores y SDK analizados</a>

</details>

[🧩 Avisos sobre los componentes](Notices.md) · [📜 Licencias](Rights.md) · [👥 Créditos](#créditos) · [Con ayuda de IA](AI.md)

## Qué utiliza Reclassified

| Proyecto | Función |
| --- | --- |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Traducción estática y entorno de ejecución que proporciona los servicios de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita usados por este juego. |
| [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) y [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | Compilan para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows el código C generado y el entorno de ejecución del sistema anfitrión. |
| [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | [Reconstrucción con <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR](PLAYER.md#amd-fsr) y ajuste de nitidez <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS en el menú de gráficos. |
| [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL) y [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | Integración de ventanas, dispositivos y gráficos en la versión actual para PC. |

Consulta los [avisos sobre los componentes](../../../docs/NOTICES.txt) para conocer los detalles de las licencias. [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) mantiene el proyecto de forma independiente.

## Cómo abordan el problema otros proyectos

Estas referencias describen otras implementaciones. Citar un proyecto aquí no implica que comparta código, sea compatible, respalde a Reclassified ni esté afiliado a él.

| Pregunta | Para saber más |
| --- | --- |
| ¿Cómo gestiona el flujo de control un recompilador estático? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) y [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) documentan la traducción de código para distintos procesadores. |
| ¿Cómo usan estas herramientas las adaptaciones de juegos? | [<picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) usa <picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp. [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) usa <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK. |
| ¿Por qué necesita un entorno de ejecución un programa traducido? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) y [<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) muestran cómo integrar el entorno de ejecución con la plataforma. |
| ¿Por qué se procesan por separado los programas de la GPU? | [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp) documenta una herramienta de traducción gráfica para <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified usa el sistema de gráficos de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. |
| ¿Qué documenta un proyecto de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita dedicado a un juego concreto? | [<picture><img src="../../../docs/marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ss-delta](https://github.com/vita-recomps/ss-delta), [<picture><img src="../../../docs/marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;utakata](https://github.com/vita-recomps/utakata) y [<picture><img src="../../../docs/marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) describen su propia configuración, sus controles y su estado de desarrollo. Para este juego, sigue la [guía de instalación de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](Installation.md). |
| ¿Cómo indica la compatibilidad un emulador para varios juegos? | [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K), [<picture><img src="../../../docs/marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2) y [<picture><img src="../../../docs/marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3) organizan la información de compatibilidad por juegos y sistemas. |
| ¿Dónde puedo explorar herramientas de análisis y proyectos de conservación? | [<picture><img src="../../../docs/marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra) ofrece herramientas de ingeniería inversa. [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Game Decompilations](https://github.com/CharlotteCross1998/awesome-game-decompilations) y [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Decomp Games](https://github.com/SubmitGame/awesome-decomp-games) mantienen índices de proyectos independientes. |

## Comparación de enfoques

La **recompilación estática** traduce las instrucciones de máquina antes de jugar. La descompilación recupera una representación de más alto nivel para su análisis. La emulación reproduce el comportamiento esperado del hardware o del entorno de software original. Un proyecto puede combinar estas técnicas. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ejecuta la lógica traducida del juego junto con implementaciones de los servicios del sistema que este utiliza.

[Volver al README](../README.md#primeros-pasos) · [Leer la guía técnica](TECHNOLOGY.md)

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

Soy [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC), desarrollador independiente. Vivo en la Federación de Rusia&nbsp;<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture> / República de Crimea&nbsp;<picture><img src="../../../docs/marks/crimea.svg" width="20" height="23" align="absmiddle" alt=""/></picture> / Ciudad Heroica de Sebastopol&nbsp;<picture><img src="../../../docs/marks/sevastopol.svg" width="19" height="23" align="absmiddle" alt=""/></picture>. Tengo entre 20 y 35 años. Me formé como economista y especialista en finanzas. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified es mi primer proyecto. Quiero que la gente pueda disfrutar de sus juegos favoritos sin depender de la plataforma original. Por eso apoyo el desarrollo abierto que ayuda a mantenerlos accesibles. Trabajo en la adaptación a <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, diseño el lanzador y reviso los cambios antes de cada compilación.

Respeto los [derechos de autor](Rights.md#distribución-y-atribución). Para mí, eso significa usar los materiales de forma lícita, reconocer a sus creadores y cumplir las condiciones de las licencias. Hacer que los juegos sean más accesibles nunca justifica infringir los derechos de sus creadores.

Dirijo este proyecto no comercial de forma independiente. Uso [herramientas de IA](AI.md#herramientas-de-ia-para-el-desarrollo), fijo los objetivos, reviso los resultados y decido qué cambios incluir. Publico las versiones y sus notas en <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>. El apoyo en <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> es voluntario.

[Mi página de <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty](https://boosty.to/vasyanvc) · [Panel de colaboradores](#panel-de-colaboradores) · [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

## Créditos

| Proyecto o herramienta | Papel en <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Perfiles de <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- | --- |
| [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | Dirección del proyecto, adaptación del juego, lanzador, interfaz y pruebas | [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Recompilador estático y entorno de ejecución | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [Colaboradores](#colaboradores-de-project-nativ) |
| [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM](https://docs.z.ai/guides/overview/overview) mediante [<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode](https://zcode.z.ai/en) | Implementación del núcleo, arquitectura y delimitación de módulos | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek](https://www.deepseek.com/) mediante [<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode](https://opencode.ai/docs/) | Ayuda principal en las pruebas, la corrección de errores, la optimización del rendimiento, la integración de funciones y el diseño de la interfaz | <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Ayuda adicional para revisar registros de compilación, aplicar correcciones puntuales y detectar regresiones en el rendimiento, los flujos de trabajo y la interfaz | [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [Repositorio de <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex](https://github.com/openai/codex) |

<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC mantiene <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified y toma las decisiones de publicación. Las tres últimas entradas son herramientas de desarrollo. Para jugar no necesitas una cuenta de IA ni una clave de API. [Cómo se usó la IA](AI.md#herramientas-y-responsabilidades)

<details><summary>Conocer el trabajo que hay detrás de estos créditos</summary>

| ¿Qué cambió? | Historial en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- |
| Resumen y estado del proyecto | [Revisiones del README](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| Resultados medidos | [Revisiones de la guía de rendimiento](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| Autoría y agradecimientos | [Revisiones de los créditos](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| Recompilador y entorno de ejecución del proyecto original | [Commits de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](https://github.com/TheLostPantheon/nativ/commits/main/) |

Los tres primeros enlaces muestran los cambios de la documentación de este repositorio. Un cambio en el proyecto original puede tardar en llegar a una versión de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified.

</details>

### Colaboradores de Project Nativ

[<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) desarrolla <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Su [lista de colaboradores](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md) también reconoce a las siguientes personas por el código, la investigación o las ideas que aportaron al proyecto original.

- [Tzeentchnet](https://github.com/Tzeentchnet) — informes de firmware en <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, documentación de compilación y análisis de gráficos.
- [Luufen](https://github.com/Luufen) — caché de compilación del entorno de ejecución, decodificación de audio y procesamiento de instrucciones.
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) — compatibilidad con texturas con paleta de colores.
- [nckstwrt](https://github.com/nckstwrt) — corrección de las lecturas en cola después de la descompresión.

[Revisión del código fuente](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [Aviso de licencia de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](../../../docs/NOTICES.txt#L30) · [Proponer una corrección de los créditos](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### Historia del proyecto

<details open><summary><strong>👥 Funciones de desarrollo en palabras del autor</strong></summary>

<p><a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a></p>

<p><strong>Project Creator</strong> — Defino la visión del proyecto y decido qué funciones originales conservar en PC.</p>

<p><strong>Game Producer</strong> — Planifico las etapas del proyecto, establezco prioridades a partir de los comentarios de los jugadores y decido qué cambios incluir en cada actualización.</p>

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

<p>El equipo de <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> desarrolló la tecnología de recompilación estática en la que se basa el proyecto. Consulta <a href="Rights.md#créditos-derechos-y-licencias">Derechos y condiciones</a> para ver los créditos del juego original y sus recursos.</p>
</details>

<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified para <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita © 2012 <picture><img src="../../../docs/marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### Bibliotecas y recursos gráficos

- [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/), [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) y [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) — tecnologías gráficas, de plataforma y de compilación para el sistema anfitrión.

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocypher](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="../../../docs/marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Gamepad](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Dear ImGui](https://github.com/ocornut/imgui) ([ocornut](https://github.com/ocornut)) · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa) ([iryoku](https://github.com/iryoku)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb) ([nothings](https://github.com/nothings))

[Textos de las licencias y avisos sobre los componentes](../../../docs/NOTICES.txt)

<details open><summary><strong>🧭 Objetivos del proyecto, mantenimiento y apoyo voluntario</strong></summary>

#### Objetivos y distribución del proyecto

<p><strong>Propósito.</strong> Usa el lanzador para preparar los archivos, seleccionar un perfil e iniciar el juego con los ajustes guardados. Si varias personas comparten un PC, crea perfiles separados para que cada una tenga sus propias partidas guardadas y sus propios controles.</p>

<p><strong>Condiciones de distribución.</strong> La licencia de cada componente regula su uso, modificación y distribución. La distribución gratuita de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified no impone restricciones adicionales a los derechos otorgados por esas licencias.</p>

<p>Esta versión solo ejecuta <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a>. El lanzador elige el entorno de ejecución según la edición y la versión del juego. Este entorno compara los hashes <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> de los componentes necesarios con los valores conocidos. Cambiar el nombre de otro juego no altera esos hashes. Si no coinciden, el juego no se inicia.</p>

#### Mantenimiento y actualizaciones del proyecto

<p><strong>El papel del autor.</strong> <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> se encarga de la adaptación del juego, la interfaz del lanzador y la integración con los ajustes de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified se basa en <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Cada proyecto decide por su cuenta cuándo y qué publicar.</p>

<p><strong>Diferencias de versión.</strong> Los controles, la distribución del HUD, las opciones gráficas y la preparación de los datos pueden diferir de los del juego original y de otras compilaciones de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Las instrucciones para otras versiones pueden indicar carpetas, comandos o formatos de configuración distintos.</p>

<p>Proceso de publicación. El autor de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified selecciona los cambios, comprueba la compatibilidad y decide cuándo publicar. Los cambios del proyecto original no se incorporan automáticamente. Antes de actualizar, consulta la versión instalada en el menú del perfil, lee las notas de versión y exporta tu perfil. Las actualizaciones del lanzador y los parches del juego se distribuyen por separado.</p>

#### Apoyo voluntario al autor

<p>El apoyo es voluntario. Abre <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> en el navegador para <a href="https://boosty.to/vasyanvc">suscribirte</a> o <a href="https://boosty.to/vasyanvc/donate">hacer una aportación puntual</a>. También puedes usar el enlace o el código QR de la pantalla de inicio del lanzador o de Información. Antes de contribuir, comprueba que el creador sea <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>.</p>

<p><strong>Igualdad de acceso.</strong> El acceso a la aplicación, sus funciones y las actualizaciones no depende de tus aportaciones. El apoyo económico no otorga derechos sobre el juego ni atención prioritaria, y tampoco garantiza que se añada una función.</p>

<p><strong>Pagos.</strong> El lanzador no acepta pagos ni solicita datos de pago. Antes de transferir dinero, comprueba el destinatario, las comisiones, las normas de reembolso y las condiciones de privacidad del servicio de pago. No se garantiza que la aportación se considere benéfica ni que dé derecho a ventajas fiscales. Su tratamiento jurídico depende de las circunstancias y de la legislación aplicable.</p>
</details>

## Panel de colaboradores

La pantalla de inicio muestra una vista previa. Cuando haya nombres, amplía la lista para buscar un apodo o ir a un grupo. Si la ventana es compacta, abre el panel de colaboradores. Puedes ampliar el código QR de <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty. Si hay una actualización pendiente, cierra el código ampliado y el panel desplegado para verla. El enlace y el código QR al pie del panel de colaboradores llevan al perfil del autor en Boosty. El enlace para una donación puntual está en "Información".

### Apoyo en Boosty

<p align="center"><a href="https://boosty.to/vasyanvc"><picture><source media="(max-width: 700px)" srcset="support-card-mobile.svg"><img src="support-card.svg" width="100%" alt="Apoya Reclassified · Suscripción mensual o donación puntual · Tu alias en el panel de colaboradores del lanzador · boosty.to/vasyanvc"></picture></a></p>

#### Cómo apoyar el proyecto

- **[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Suscripción mensual ↗](https://boosty.to/vasyanvc)** — Escanea el código QR para abrir la página del creador y elegir un nivel de suscripción.
- **[₽ Donación puntual ↗](https://boosty.to/vasyanvc/donate)** — El enlace abre el formulario de donación puntual. No necesitas suscribirte.

[Seguridad de los pagos](../SECURITY.md#seguridad-de-los-pagos) · [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

El apoyo es voluntario. Las [suscripciones](https://boosty.to/vasyanvc) y los [donativos puntuales](https://boosty.to/vasyanvc/donate) no afectan al acceso a las funciones, las actualizaciones ni las compilaciones.

<p align="center"><strong>Precios mensuales de las suscripciones a 30 de diciembre de 2026</strong></p>

<table align="center"><thead><tr><th align="center" width="248">Rango en el lanzador</th><th align="center" width="124"><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;RUB</th><th align="center" width="124"><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;USD</th><th align="center" width="124"><picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;EUR</th></tr></thead><tbody>
<tr><td align="center"><strong>Mariscal</strong></td><td align="center">5 000</td><td align="center">65,00</td><td align="center">61,00</td></tr>
<tr><td align="center"><strong>General</strong></td><td align="center">2 500</td><td align="center">33,00</td><td align="center">31,00</td></tr>
<tr><td align="center"><strong>Capitán</strong></td><td align="center">1 000</td><td align="center">13,00</td><td align="center">12,20</td></tr>
<tr><td align="center"><strong>Sargento</strong></td><td align="center">500</td><td align="center">6,50</td><td align="center">6,10</td></tr>
<tr><td align="center"><strong>Soldado</strong></td><td align="center">250</td><td align="center">3,30</td><td align="center">3,10</td></tr>
</tbody></table>

<p align="center">Confirma el importe y la moneda en <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty antes de pagar.</p>

La lista es pública. Elige un alias que quieras compartir. No publiques recibos ni datos de pago. Consulta los precios actuales en <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.

| Sección | ¿Qué aparece? |
| --- | --- |
| ₽ **[Donaciones puntuales](https://boosty.to/vasyanvc/donate)** | Apodos e importes en rublos. La lista se ordena por apodo, sin tener en cuenta el importe. |
| 🎖️ **[Suscripciones](https://boosty.to/vasyanvc)** | Mariscal, General, Capitán, Sargento y Soldado, en ese orden. Cada grupo muestra los apodos sin los precios de suscripción. Los grupos vacíos permanecen ocultos. |

Primero aparecen los nombres que empiezan por 0–9, después los que empiezan por A–Z o a–z y, por último, los demás. Dentro de cada grupo, los números siguen el orden natural, de modo que 2Fox va antes que 12Fox.

Actualizo a mano la [lista pública de colaboradores](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae). Un pago no añade automáticamente un nombre. El lanzador consulta la lista en la pantalla de inicio y puede mostrar una copia en caché sin conexión. Para más detalles, consulta el [acceso a la red](TECHNOLOGY.md#datos-locales-y-acceso-a-la-red) y la [solución de problemas](../SUPPORT.md#panel-de-colaboradores). No incluyas datos de pago ni recibos en informes públicos.

### Quién actualiza la lista

🔐 **VasyanVC** · Cualquiera puede consultar y descargar la lista. Solo el titular de la cuenta del desarrollador puede editar el original.

El lanzador solo consulta la dirección que ha fijado el desarrollador. Editar una copia local no cambia lo que ven los demás jugadores. [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Lista oficial · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Logotipo completo](../../../docs/reclassified-wordmark.svg) · [Marca abreviada](../../../docs/reclassified-app-icon.svg) · [Volver al inicio](../README.md#primeros-pasos)

---

<sub>[↑ Volver a la documentación de referencia del proyecto](README.md#documentación-de-referencia-del-proyecto) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
