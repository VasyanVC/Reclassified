# De tu copia de PS Vita al primer inicio

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Selecciona un idioma</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Installation.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Installation.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Installation.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Installation.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Installation.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Installation.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Installation.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Installation.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primeros-pasos"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Todas las guías</a> › <a href="README.md#primer-inicio">🎮 Primer inicio</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Código fuente y compilación](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Archivos y pasos de compilación</summary>

El código fuente del lanzador, el recompilador y el entorno de ejecución está en src. La compilación completa requiere otras dependencias y archivos locales. El repositorio no incluye el juego, el firmware ni las claves.

Para compilar la versión preliminar 0.0.2 también necesitas el ZIP original de Windows de la versión 0.0.1. Contiene los recursos y los ejecutables precompilados.

En [RecompLauncher](https://recomplauncher.com/sdk), abre **Easy Setup** para Reclassified 0.0.2 y selecciona la carpeta del juego base. También puedes indicar una carpeta aparte con la actualización 1.02 de la misma región y el software oficial del sistema PS Vita 3.74, ya sea un archivo PUP original o una carpeta del sistema verificada.

Espera la confirmación de la importación. RecompLauncher importa los archivos seleccionados una sola vez durante la preparación. Pulsa **Play** para abrir Reclassified. Si omitiste el software del sistema, añádelo en Reclassified. Prepara los sombreadores e inicia el juego.

Puedes abrir Reclassified.exe directamente sin instalar RecompLauncher. Si inicias el programa directamente o eliges **Skip Easy Setup**, importa los archivos a mano en la configuración del juego. En Reclassified no tienes que seleccionar la carpeta de instalación de RecompLauncher.

**Si al pulsar Play aparece un aviso de que el juego ya está en ejecución**, cierra la otra ventana de Reclassified y vuelve a intentarlo. En una biblioteca nueva se instala la versión 1.00 si no añades ninguna actualización. Si ya tienes instalada la actualización 1.02 para esta región, se conservará al volver a importar solo el juego base.

Conserva toda la instalación de Reclassified, incluidos los datos. El inicio directo usa `Data` y el inicio desde [RecompLauncher](https://recomplauncher.com/sdk) usa `recompdata`. Los perfiles no se transfieren automáticamente entre estas carpetas.

La inclusión en el catálogo de [RecompLauncher](https://recomplauncher.com/sdk) está pendiente de confirmación.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Temas relacionados del lanzador</strong></summary>

Abre la sección de información del lanzador y elige una categoría o usa los enlaces para leer los mismos temas aquí.

- 🚀 **<a href="../../../docs/guide/es.md#01-resumen-y-primeros-pasos">01 Resumen y primeros pasos</a>** — <a href="../../../docs/guide/es.md#antes-del-primer-inicio">Antes del primer inicio</a>
- 📦 **<a href="../../../docs/guide/es.md#03-configuración-e-inicio">03 Configuración e inicio</a>** — <a href="../../../docs/guide/es.md#inicio-y-personalización">Inicio y personalización</a> · <a href="../../../docs/guide/es.md#tu-copia-del-juego-y-el-software-del-sistema">Tu copia del juego y el software del sistema</a> · <a href="../../../docs/guide/es.md#descarga-e-instalación-del-software-del-sistema">Descarga e instalación del software del sistema</a> · <a href="../../../docs/guide/es.md#shaders-caché-y-preparación-para-el-inicio">Shaders, caché y preparación para el inicio</a>

</details>

> [!IMPORTANT]
> Esta guía explica cómo usar la versión del lanzador para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. El ZIP de documentación no incluye instalador. Necesitas tu propia copia del juego original de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita adquirida legalmente y el [software oficial del sistema](#4-configura-el-software-del-sistema). Si usas una actualización, comprueba que el ID del título coincida con el del juego base.<br>[Versiones](https://github.com/VasyanVC/Reclassified/releases) · **Reclassified 0.0.1 · Windows x64**

[Obtener la lista de comprobación de tu edición](Setup.md) · [Elegir un método de importación](Setup.md#métodos-de-importación) · [Informar de un problema de configuración](../SUPPORT.md#informes-sobre-la-configuración)

[Requisitos](#requisitos) · [Primer inicio](#primer-inicio) · [Importación](#3-importa-el-juego) · [Software del sistema](#4-configura-el-software-del-sistema) · [Próximo inicio](#iniciar-una-segunda-sesión) · [Actualizaciones](#actualizaciones)

[Lista de comprobación sin conexión y verificación de archivos](Setup.md#crear-una-única-lista-de-comprobación)

## Requisitos

El juego funcionó en todas las configuraciones de PC que probó el desarrollador. El PC de las pruebas de rendimiento en <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows tenía 16 GB de RAM.

🔎 **[8 GB de RAM](ROADMAP.md#4-medir-el-rendimiento-en-un-pc-con-8-gb-de-ram)** · Aún no se ha probado el juego en un PC con 8 GB de RAM. La memoria de vídeo se cuenta aparte.

| Elemento | Configuración actual de desarrollo |
| --- | --- |
| Sistema | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. La guía del lanzador recomienda mantener <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 actualizado. |
| Lanzador | **Incluido** · <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> · <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> · <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> · <picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip |
| Gráficos | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan mediante <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU. Aún se están evaluando los requisitos mínimos de GPU y VRAM. |
| Juego | Tu propia copia de una edición compatible de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita en la versión 1.00. Para jugar en modo normal basta con el juego base. La [práctica sin conexión](Profiles.md#práctica-sin-conexión-y-registros-locales) requiere la actualización oficial 1.02 para el mismo ID del título. |
| Software del sistema | Software oficial del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. El objetivo es admitir la versión 3.74 o posterior. La compilación actual solo admite la 3.74. |
| Importación | Una carpeta del juego o un archivo PKG independiente. La versión portátil incluye <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> para los archivos ZIP, 7z y RAR. |

### Comparar tu PC

El portátil de prueba usa <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro con un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, 16 GB de RAM y dos procesadores gráficos. Comprueba qué GPU usó el juego antes de comparar las frecuencias de fotogramas.

| Tu configuración | Referencia más cercana | Qué comprobar |
| --- | --- | --- |
| 🔋 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrada con el equipo funcionando con batería | [Inicio de diez misiones](Performance.md#pruebas-de-campaña-con-radeon) | Compara la misma misión en el mismo modo de energía. |
| 🔌 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrada con el equipo enchufado | [Misiones 1 y 7](Performance.md#nuevas-pruebas-con-el-equipo-enchufado) | Compara las pruebas de una misma fila. La prueba con batería usó una referencia distinta. |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU · 8 GB VRAM | [Operación 1](Performance.md#operación-1) | En esa prueba anterior se usaron otra compilación y otro intervalo de muestreo. |
| 🔎 8 GB de RAM del sistema | [Prueba de hardware pendiente](ROADMAP.md#4-medir-el-rendimiento-en-un-pc-con-8-gb-de-ram) | Está previsto probar una CPU de cuatro núcleos y ocho hilos y una GPU con 4 GB de VRAM. Aún no hay una estimación de FPS. |

<sub>¿Tienes otro hardware? [Compara dos ejecuciones en tu propio PC](Comparison.md#comparar-dos-pruebas) con la misma misión, los mismos ajustes y el mismo modo de energía.</sub>

### Plataformas

[🗺️ Fases de desarrollo](ROADMAP.md#orden-de-desarrollo-por-plataforma) · [📊 Resultados de las pruebas en <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Performance.md) · [🛟 Ayuda para la configuración](../SUPPORT.md#informes-sobre-la-configuración)

| Plataforma | Disponibilidad |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | 0.0.1 · Se recomienda <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11. El objetivo es que también sea compatible con <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 22H2. |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | Desarrollo previsto en paralelo con <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android y los mods. Las primeras pruebas se harán en <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS con <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. No se ha verificado el funcionamiento con <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine ni <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton. |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | [Desarrollo previsto en paralelo con <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux y los mods](ROADMAP.md#11-planificar-la-adaptación-a-android). Aún no se han definido los dispositivos compatibles ni los requisitos mínimos. |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | Previsto junto con Vita Sync en la siguiente fase. El primer objetivo es un <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac con M1 y <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal. El plan actual no incluye los Mac con procesador <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel. |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | Tras la adaptación a <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, está previsto llevar el juego a la consola original. No necesitas la versión para consola para ver indicaciones de botones de <picture><img src="../../../docs/marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo en PC. |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | [Por confirmar. Podríamos estudiar una adaptación tras la fase de <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch](ROADMAP.md#posible-adaptación-a-wii-u). |

<details open><summary><strong>🖥️ Especificaciones para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows y tiempos por fotograma</strong></summary>

#### Plataformas y requisitos

<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1, la primera versión para <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64, se publicó el 31 de diciembre de 2026. Se recomienda <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 11 x64. La compatibilidad con <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 22H2 está pendiente de confirmación. Se necesita una GPU con un controlador <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Falta probar una instalación limpia de <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 y un equipo con 8 GB de RAM.

<p>En la primera fase prevemos desarrollar mods en paralelo con las versiones para <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 y <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android.</p>

<p>En la siguiente fase tenemos previsto desarrollar la versión para <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS e integrar Vita Sync. Después prevemos adaptar el juego a la <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> original. Más adelante podríamos considerar una versión para <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

<p>El multijugador aún no está disponible. Su lanzamiento está previsto para 2027.</p>

[Fases de desarrollo](ROADMAP.md#orden-de-desarrollo-por-plataforma) · [Multijugador](ROADMAP.md#multijugador)

En <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>, elige <code>Reclassified-0.0.1-Windows-x64.zip</code> en la sección Assets. Los archivos de Source code no incluyen el lanzador listo para usar.

<p>Las configuraciones de las futuras versiones son propuestas para las pruebas. Aún no se han confirmado los requisitos mínimos, los FPS ni las fechas de lanzamiento. Evita comprar hardware basándote solo en estas estimaciones.</p>

<p><strong>Fase 1.</strong> En <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux probaremos la compilación de shaders, el sonido y los controles. Compararemos el tiempo por fotograma con el de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows en la misma misión. En <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android empezaremos por el arranque y la estabilidad en sesiones largas. Aún no se ha definido qué dispositivos serán compatibles.</p>

<p><strong>Fase 2.</strong> En <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS compararemos el rendimiento de <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal con 8 y 16 GB de memoria unificada. Para <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync tendremos que probar la transferencia del progreso entre dispositivos y la gestión de conflictos entre partidas guardadas.</p>

<p><strong>Fase 3.</strong> En la <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch original compararemos los modos portátil y televisor. Comprobaremos el uso de memoria, la calidad de imagen y la respuesta de los controles. Después decidiremos si seguimos adelante con una versión para <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

#### Guía de hardware para Windows

<p>Recomendamos <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 x64</a>. Para <a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>, el objetivo es la versión 22H2 x64. Abrir el lanzador no basta para comprobar cómo se renderiza el juego.</p>

El ZIP incluye <picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET, <picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2, <picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python y <picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip. No tienes que instalarlos por separado. Necesitas <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 y un controlador <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan compatible. Solo se han probado algunas configuraciones.

<p>Las mediciones actuales en <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows se hicieron con 16 GB de RAM del sistema. La prueba con 8 GB sigue pendiente. La memoria de vídeo se cuenta aparte.</p>

<p>El portátil de prueba del proyecto usa <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro, un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS, 16 GB de RAM y una <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU con 8 GB de VRAM.</p>

<p>También se prevén pruebas con un equipo más modesto de 4 núcleos, 8 hilos, 8 GB de RAM y 4 GB de VRAM. Aún no se ha comprobado si puede mantener 30 o 60 FPS estables.</p>

<p>Reserva espacio para el juego extraído, la actualización, el software del sistema, la caché de shaders y los perfiles. Durante la importación, el archivo comprimido y su contenido extraído pueden ocupar espacio a la vez. Comprueba el espacio libre antes de extraer los archivos.</p>

#### Rendimiento y tiempo por fotograma

<p>Empieza con 30 FPS y una resolución de renderizado moderada. Cada fotograma dispone de unos 33,3 ms a 30 FPS o 16,7 ms a 60 FPS. La media de FPS puede ocultar tirones.</p>

<p>En «Supervisión», elige «Ritmo de fotogramas». Tras preparar los shaders, recorre dos veces la misma ruta sin cambiar el modo de energía, la resolución ni la sincronización vertical.</p>

<p>Si bajan los FPS, reduce la resolución de renderizado un nivel. Prueba el suavizado por separado. Si ninguna de las dos medidas ayuda, restaura la calidad anterior y revisa las tareas en segundo plano y el modo de energía.</p>
</details>

<details open><summary><strong>🗓️ Planes por plataforma y posibles adaptaciones futuras</strong></summary>

#### Plan de pruebas para Linux

<p>Para las primeras pruebas se propone <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64 con 16 GB de RAM y una GPU con un controlador compatible con <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Las demás distribuciones requieren pruebas independientes. Esta configuración servirá de referencia para comparar los resultados con <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>Tenemos previsto mantener <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> y <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Probaremos por separado <a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> y los controladores del fabricante para evaluar la compilación de shaders, el sonido, los controles y el ritmo de los fotogramas.</p>

<p>Hay que adaptar la ventana del lanzador, las rutas de los perfiles y el bloqueo de archivos. Aún no se ha verificado el funcionamiento con <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine ni con <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton.</p>

#### Android

<p>El desarrollo para <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android está previsto en paralelo con <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux y los mods. Aún no hay una versión disponible ni una lista de dispositivos compatibles.</p>

#### macOS y Apple Silicon

<p>Las primeras pruebas están previstas en un <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> con <a href="https://support.apple.com/en-sg/120282"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a>. Compararemos 16 y 8 GB de memoria unificada, empezando por 16 GB. Aún no se ha fijado la versión mínima de <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS.</p>

<p>Para ejecutar el juego de forma nativa en <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon se necesita una compilación para <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64. Tenemos previsto usar <a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> y traducir los shaders de <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> a <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language. No copies la caché de shaders de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>La CPU y la GPU comparten la memoria. Las pruebas evaluarán la carga de texturas, la presión sobre la memoria y la regularidad de los fotogramas en sesiones prolongadas. Por ahora no se incluyen los Mac con procesadores <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel.</p>

<p>Tenemos previsto añadir la sincronización mediante Vita Sync en paralelo con la versión para <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Esta función aún no está disponible.</p>

#### Nintendo Switch original

<p>Después de la fase de <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, prevemos adaptar el juego a la <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> original. Aún no hay una versión disponible para la consola. Después de las pruebas se definirán los requisitos de software del sistema y de almacenamiento, así como el objetivo de FPS.</p>

<p>Primero hay que evaluar los límites de memoria, los gráficos y los controles. Después se probarán los modos portátil y TV. Se desconoce si el juego será compatible.</p>

<p>«<picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console» permite elegir los símbolos de los botones que se muestran en PC. Si conectas los <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con o un <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller a un PC, usa la versión para PC.</p>

#### Wii U

<p>Podríamos estudiar una adaptación a <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U tras la fase de <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. No hay tareas de desarrollo programadas.</p>
</details>

## Primer inicio

### 📦 Versión portátil 0.0.1

Extrae todo el archivo en una carpeta con permisos de escritura. Abre <code>Reclassified.exe</code> junto a la carpeta <code>App</code>. El ZIP del código fuente de <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> no incluye el lanzador listo para usar.

De forma predeterminada, los perfiles, las partidas guardadas, los ajustes, la biblioteca y la caché de sombreadores se guardan en la carpeta <code>Data</code>. Cierra el juego y el lanzador antes del traslado. Copia la carpeta Reclassified completa y conserva la original hasta comprobar tu progreso en la nueva ubicación.

👤 [Transferir un perfil](Profiles.md) · 🛟 [Ayuda con el inicio](../SUPPORT.md) · [Archivos del juego](#3-importa-el-juego) · [Software del sistema](#4-configura-el-software-del-sistema) · [Shaders e inicio](#5-verifica-y-juega)

1. **Crea un perfil.** Elige un avatar y un idioma para la interfaz. Tu apodo debe tener 10–24 caracteres sin espacios. Usa solo letras (A–Z, a–z), dígitos (0–9) y los símbolos `! ? . _ -`. Incluye al menos una mayúscula, un dígito y uno de esos símbolos. El asistente guarda tu progreso a medida que avanzas. [Reanuda la configuración si se interrumpe](Profiles.md#reanudar-la-configuración-del-perfil).

   El lanzador usa el idioma de la interfaz para los títulos de los selectores de archivos y carpetas. Los botones estándar como Abrir y Cancelar los proporciona <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, por lo que pueden aparecer en otro idioma.
2. El primer perfil ya incluye ajustes de pantalla, gráficos, sonido, controles y HUD. La casilla «<strong>Ir a la preparación del juego</strong>» solo aparece en el primer perfil y está desmarcada de forma predeterminada. Pulsa «Siguiente» para revisar o cambiar los ajustes de los pasos 2 a 6. Si prefieres ir directamente al paso 7 con esos mismos ajustes, marca primero la casilla.
3. **Abre Preparar juego.** Selecciona el juego y el software del sistema en cualquier orden. Confirma el ID del título detectado, selecciona un idioma disponible y pulsa Comprobar y aplicar. Durante la configuración inicial, Siguiente también aplica los cambios.
4. **Termina de crear el perfil.** Pulsa Siguiente, revisa Trucos e Información y selecciona Crear perfil.
5. **Prepara los shaders.** En la pantalla de inicio, si se solicita, selecciona Compilación de shaders debajo de Jugar. Actualizar el controlador o restablecer la caché puede exigir una nueva compilación.
6. **Confirma el perfil y la edición activos.** [Si Jugar sigue bloqueado](../SUPPORT.md#por-qué-está-bloqueado-el-botón-jugar), comprueba las dos filas de preparación que aparecen debajo.

### Elige tu punto de partida

<details><summary>Tengo una carpeta, un PKG o un archivo comprimido</summary>

Para una edición nueva, selecciona el juego base y, si quieres, la actualización de la misma región. Puedes elegir los archivos en cualquier orden. Si incluyes un PUP, el lanzador instala primero el software del sistema. Luego instala el juego base antes de su actualización. La práctica requiere la versión 1.02 de esa edición.

Si la edición ya está instalada, [cambia a ella sin volver a importarla](#5-verifica-y-juega). Si usas una carpeta, elige la que contiene <code>sce_sys</code>. No hace falta meter un PKG independiente en un ZIP. Usa una edición por archivo comprimido. Puedes incluir el juego base, la actualización correspondiente o ambos. [Consulta la estructura y los límites](#3-importa-el-juego).

Para importar el juego y la actualización a la vez, selecciona la carpeta que contiene <code>app0</code> y <code>patch0</code>. Ambos deben tener el mismo ID de título. Al volver a importar <code>app0</code> se conserva la actualización 1.02 ya instalada para ese ID de título. Para ejecutar la versión 1.00 por separado, extrae el ZIP en una carpeta nueva y vacía e importa allí solo <code>app0</code>. Antes de cambiar de versión, cierra el juego y haz una copia de seguridad de la carpeta [<picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md).

> En la versión 0.0.2, elige Carpeta en la configuración del juego y selecciona la carpeta que contiene una sola edición. El lanzador lee los archivos `sce_sys/param.sfo` de las subcarpetas para identificar el juego, la actualización, la región y las versiones. Para la versión 1.00 basta con el juego base. Una vez confirmada la importación, el juego queda guardado en la biblioteca. Ya no necesitas la copia original para jugar. Puedes borrar los archivos de origen o la imagen del juego que estén fuera de la instalación. Guarda una copia de seguridad para reinstalar el juego. Conserva la instalación completa, incluida la carpeta Data para el inicio directo o recompdata si usas RecompLauncher.
>
> `app/PCSB00232` + `patch/PCSB00232`

</details>

<details><summary>Tengo una copia de seguridad o solo una actualización</summary>

Conserva una copia de seguridad de Content Manager para poder recuperar los datos. El lanzador no puede importarla directamente. La actualización 1.02 también necesita la base 1.00 con el mismo ID del título. [Identificar la edición](Editions.md) · [Consulta los requisitos de la copia](#2-haz-una-copia-privada).

</details>

<details><summary>Tengo el juego, pero aún necesito el software del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita</summary>

La primera vez, descarga el software del sistema <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74 de <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> o selecciona el archivo PUP original. En la versión 0.0.2, usa "Carpeta 3.74" solo para reutilizar los archivos extraídos de una instalación anterior. El lanzador comprueba el tamaño y el hash SHA-256 del PUP o el archivo de versión y dos módulos de la carpeta.

</details>

## 1 Identifica tu copia

[Comparar los ID de los títulos y los idiomas del juego](Editions.md)

Comprueba el ID del título en la tarjeta o en los metadatos de la aplicación instalada. Usa el mismo ID para ambas carpetas. La versión base es la 1.00 y la actualización opcional compatible es la 1.02. Un parche por sí solo no permite iniciar el juego. Elige la edición por su ID antes de elegir el idioma. Aunque ambas ediciones son europeas, PCSB00213 y PCSB00232 ofrecen idiomas distintos.

## 2 Haz una copia privada

Usa tu propia copia del juego. Elige un método de exportación permitido para tu sistema y en tu lugar de residencia. Conserva una copia de seguridad independiente de las partidas guardadas.

- **Copia de seguridad de la consola.** Si ya tienes Content Manager Assistant, conecta la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita al PC, abre Content Manager → Copy Content → <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita System to PC → Applications, selecciona el juego si aparece y cópialo. Consulta las instrucciones de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony sobre [transferencia de aplicaciones](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html) y [copias de seguridad](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html). Esta copia es para recuperar los datos. El lanzador no admite la importación de copias de seguridad de Content Manager.
- **Copia de la carpeta.** Si tu <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita ya te da acceso autorizado a los archivos legibles del juego, busca la carpeta del título en `gro0:app` si usas una tarjeta o en `ux0:app` si el juego está instalado. Copia la carpeta completa a un directorio nuevo del PC y conserva los nombres y la estructura. Si tienes instalada la actualización, copia por separado la carpeta correspondiente de `ux0:patch`. Comprueba que la transferencia haya terminado antes de desconectar la consola. Consulta la [guía de inicio rápido de <picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://vita3k.org/quickstart) para ver la estructura de carpetas de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. Sus formatos de instalación son distintos de los de este lanzador.
- **Paquete existente.** Si ya tienes un PKG compatible de una fuente autorizada, selecciónalo directamente. El lanzador no obtiene el juego, las actualizaciones ni las licencias que falten. Las copias cifradas o incompletas y los ejecutables modificados pueden fallar la verificación. Cambiarles el nombre o meterlos en un ZIP no los hará compatibles.

Ejemplo para la edición <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;estadounidense. Selecciona cada carpeta que contenga directamente `sce_sys`. Guarda los originales fuera de la biblioteca con acceso de escritura.

```text
Base/PCSE00097/
  sce_sys/param.sfo
  eboot.bin
  build.psa
  …
Update/PCSE00097/
  sce_sys/param.sfo
  …
```

## 3 Importa el juego

Crea un perfil local. Abre Preparar juego y elige Carpeta o Paquete. Si el juego base y la actualización están separados, puedes seleccionar cualquiera de los dos primero. Si los incluyes en un único archivo comprimido, conserva las dos carpetas separadas. Al cambiar el ID del título se borra la selección de origen anterior. El lanzador lee los metadatos locales y comprueba el ID del título y la versión antes de aceptar la selección. Usa 1.00 para el juego base y 1.02 para la actualización opcional. Superar esta comprobación no garantiza que coincidan el ejecutable ni todos los recursos.

La versión portátil incluye <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> para los archivos ZIP, 7z y RAR. Incluye como máximo un juego base y la actualización correspondiente. Si hay una versión no compatible o un segundo juego en el mismo archivo, el lanzador rechaza toda la selección. El importador rechaza las rutas duplicadas y las entradas cifradas. **0.0.1** · Extrae por separado los archivos comprimidos anidados. No hace falta comprimir un PKG independiente. **0.0.2** · Los archivos ZIP, 7z y RAR admiten dos niveles de anidamiento. Cada importación admite hasta 16 archivos comprimidos, 50 000 entradas y 8 GiB de datos descomprimidos en total.

**Si un archivo <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR no se abre**, compruébalo con <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip y revisa el ID del título y la versión de cada elemento. El lanzador ya reconoce las entradas normales de <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 con campos de enlace vacíos. Si el archivo supera la prueba pero el lanzador sigue rechazándolo, [informa del problema de configuración](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml). Indica la versión de <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip y el tamaño descomprimido. No compartas nombres de archivo, rutas ni datos del juego.

### Comprobar el espacio necesario para el archivo

📦 **Antes de importar** · En <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, abre el nivel superior del archivo y selecciona todas las entradas. Usa el valor total de Tamaño en bytes sin comprimir. La columna Tamaño comprimido muestra los datos comprimidos y puede subestimar el espacio necesario.

| Qué comprobar | Límite o requisito |
| --- | --- |
| Contenido del archivo | Hasta 50.000 entradas y 8 GiB sin comprimir (8.589.934.592 bytes). Disponer de más espacio en disco no aumenta ninguno de los dos límites. |
| Unidad temporal | Tamaño descomprimido más 256 MiB. Un archivo que ocupa 3 GiB tras la extracción necesita 3.328 MiB de espacio temporal. |
| Unidad de la biblioteca | Reserva espacio adicional para el juego instalado y las actualizaciones. Si ambas ubicaciones están en la misma unidad, necesitas espacio para las dos a la vez. [Consulta los tamaños medidos](Performance.md#almacenamiento-local). |

[Calcular espacio temporal en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Setup.md#crear-una-única-lista-de-comprobación) · Elige Archive e introduce solo el número de bytes sin comprimir. En el ejemplo anterior, introduce `3221225472`. El cálculo no puede examinar tu archivo ni comprobar ninguna de las unidades.

## 4 Configura el software del sistema

Usa un archivo PUP oficial de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony sin modificar. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified solo acepta la versión 3.74 por ahora. El objetivo es admitir la versión 3.74 o posterior. Tenemos previsto incorporar las versiones más recientes a medida que las verifiquemos.

| Archivo | Resultado |
| --- | --- |
| PUP original de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 3.74 | Se acepta si coinciden la cabecera, el tamaño y el valor <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. El lanzador vuelve a comprobar el archivo local antes de instalarlo. |
| 📂 **Carpeta 3.74** · 0.0.2 | Elige la carpeta 3.74 extraída en una instalación anterior. Si solo tienes el PUP, selecciona el archivo directamente. `Data/Library/firmware/3.74` · `recompdata/Library/firmware/3.74` |
| Una versión posterior de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony | Espera a que haya una versión del lanzador que la admita expresamente. Un número de versión más alto no garantiza la compatibilidad. |
| PUP antiguo, modificado, incompleto o desconocido | Se rechaza. Obtén el archivo original directamente de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Cambiar el nombre de un archivo no modifica su contenido. |

La descarga desde <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> requiere conexión a Internet. Puedes comprobar un PUP original o una carpeta 3.74 ya preparada sin conexión.

**Si el software del sistema sigue figurando como ausente**, deja la carpeta existente donde está. El lanzador comprueba el registro de versión instalado y dos módulos necesarios con la misma lista de archivos que usa el entorno de ejecución. El nombre de la carpeta no demuestra que la instalación esté completa. Vuelve a seleccionar el PUP original o pulsa Descargar y comprueba el indicador del software del sistema.

El tamaño esperado del PUP oficial 3.74 es de 133.834.240 bytes. Para examinar tu archivo en <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, ejecuta el siguiente comando desde la carpeta que lo contiene y sustituye el nombre de ejemplo por el real.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 Verifica y juega

[🔒 El botón Jugar está bloqueado](../SUPPORT.md#por-qué-está-bloqueado-el-botón-jugar) · [🪟 Ventana en blanco o pantalla negra](../SUPPORT.md#problemas-de-inicio-y-pantallas-negras)

1. Selecciona el idioma del juego. Pulsa Comprobar y aplicar para guardar los cambios pendientes o Comprobar para verificar la configuración actual. Puedes cambiar entre las ediciones instaladas sin volver a importarlas.

   🛠️ **Inicio rápido** · El lanzador detecta la región y la versión de tu copia y selecciona automáticamente el ejecutable de <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> correspondiente, ya compilado. No hace falta compilar el código del juego en tu equipo. Espera a que termine la importación. Si el lanzador te lo pide, prepara los sombreadores para tu tarjeta gráfica y selecciona «Jugar».
2. Revisa los indicadores del juego y del software del sistema. Si elegiste una actualización, confirma la edición y la versión.
3. Vuelve al menú principal. Si debajo de Jugar aparece pendiente la Compilación de shaders, selecciónala y espera a que termine. Cambiar de edición o actualizar el controlador gráfico puede requerir una nueva caché de shaders.
4. Comprueba el perfil activo y pulsa Jugar. Si el botón sigue bloqueado, completa el paso pendiente que aparece justo debajo.

**Mantener una edición seleccionada.** Si la única edición instalada es distinta de la guardada, el lanzador puede mostrarla temporalmente. Para conservarla, selecciona su idioma aunque ya esté resaltado y pulsa Comprobar y aplicar. Si cancelas, se conserva la edición guardada. Si hay varias ediciones y ninguna está seleccionada, elige primero el ID del título.

Mantén en privado el juego, el PUP, tus partidas guardadas y las exportaciones del perfil. Que el hash coincida solo confirma la identidad del archivo. Antes de compartir una captura o un informe, elimina las rutas personales y las notificaciones.

---

[Primeros pasos](../README.md#primeros-pasos) · [Primer inicio](#primer-inicio) · [Configurar los controles](PLAYER.md#controles)

[Configuración del juego y primer inicio](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Iniciar una segunda sesión

Elige el perfil por nombre y avatar. Comprueba la edición en Preparar juego y pulsa Jugar. Puedes reutilizar los archivos preparados para otros perfiles de este PC. Tras actualizar el controlador o cambiar la escala de renderizado, comprueba si se solicita volver a preparar los shaders.

**Si Jugar no está disponible**, lee el paso pendiente justo debajo. En [Preparar juego → Base de datos](Profiles.md#encontrar-archivos-en-la-base-de-datos) puedes localizar el paquete de origen o la carpeta preparada. Busca perfiles, shaders o HUD en Información para obtener ayuda sin abrir el navegador.

## Actualizaciones

**¿Qué versión estás consultando?** La barra de título y el menú del perfil muestran la versión instalada de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Preparar juego muestra la versión del juego y comprueba por separado el software del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Por ejemplo, ver 3.74 junto a 1.00 es normal si juegas sin el parche opcional.

| ¿Qué cambió? | Qué comprobar |
| --- | --- |
| Versión de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Inicio directo · En el menú del perfil, selecciona el número de versión para leer las notas de la compilación instalada, si están disponibles. En esta compilación, Buscar actualizaciones no tiene una fuente configurada. [Exporta el perfil de cada jugador](Profiles.md#en-el-pc-original) antes de cambiar de versión. El ZIP del repositorio no permite actualizar el lanzador. Si inicias el juego desde RecompLauncher, los datos se guardan en recompdata y RecompLauncher gestiona las actualizaciones. |
| Juego base · 1.00 | [Comprueba el ID del título](Setup.md#elige-tu-copia). Si solo tienes la actualización, importa primero el juego original. El paquete 1.00 no requiere parche. Las [pruebas de juego](Editions.md#cómo-leer-los-resultados) se registran por separado. |
| Parche oficial del juego · 1.02 | Conserva el juego base 1.00. Comprueba que coincida el ID del título en ambas copias e [importa la actualización](#3-importa-el-juego). La descarga del software del sistema no incluye este parche. |
| Software del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita · Esta compilación solo admite la versión 3.74 | La descarga desde <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> requiere conexión a Internet. Puedes comprobar un PUP original o una carpeta 3.74 ya preparada sin conexión. |
| Controlador gráfico | Comprueba el estado de los shaders debajo de Jugar. Si la preparación está pendiente, espera a que termine antes de [comparar el rendimiento](Comparison.md#comparar-dos-pruebas). |

<details>
<summary>Antes y después de cambiar de versión</summary>

**Antes** · Termina la sesión y vuelve al lanzador. Conserva intacta la exportación anterior y guarda la nueva con otro nombre. Los ZIP de los perfiles contienen datos personales y no están cifrados. Mantenlos en privado.

**Después** · Confirma el jugador activo, el ID del título y la versión del juego. Usa la [lista de comprobación del perfil](Profiles.md#verificar-la-transferencia) para comparar un punto de control conocido, un preajuste del HUD y el número de trofeos obtenidos. Si el progreso no coincide, [detente antes de guardar una partida nueva](Profiles.md#progreso-perdido).

Copia este bloque en una nota privada para comparar dos sesiones.

```text
Compilación del lanzador antes / después
ID del título y versión del juego antes / después
Comprobación del software del sistema
Versión del controlador y estado de preparación de los shaders
Punto de control, preajuste del HUD y número de trofeos
Primera diferencia observada
```

</details>

**¿Algo dejó de funcionar?** Si la misma acción funcionaba en una versión anterior, [informa de una regresión](Reports.md#funcionaba-antes). Si la configuración nunca terminó, [identifica el primer paso bloqueado](../SUPPORT.md#informes-sobre-la-configuración). Puedes comunicar lo que observaste sin reinstalar una versión anterior.

## Guía de consulta del lanzador

<details open><summary><strong>🎮 Configuración del PC, perfiles y menú principal</strong></summary>

#### Configuración del PC con Windows 11 o Windows 10

<p><strong>Sistema recomendado.</strong> Usa una instalación oficial de <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 con licencia, activada y al día. Para un PC personal puedes usar Home o Pro. El lanzador no requiere una suscripción a <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a>, no solicita la clave de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ni gestiona la activación.</p>

<p>Compatibilidad con <a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>. El soporte estándar de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 Home y Pro finalizó el 14 de octubre de 2025. Las versiones LTSC y las actualizaciones de seguridad extendidas tienen sus propios calendarios. La compatibilidad depende de la compilación del sistema operativo, los controladores y los componentes del sistema. No se han probado todas las versiones de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10.</p>

<p>La versión portátil incluye <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> y <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. Si la ventana queda en blanco, comprueba que la carpeta <code>App</code> esté presente y vuelve a extraer el archivo en otra carpeta. El juego necesita un controlador compatible con <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> del fabricante de la tarjeta gráfica o del equipo.</p>

#### Inicio y personalización

<p>La primera vez que uses el lanzador o al añadir un perfil, pulsa el icono del lápiz para elegir entre 27 avatares. Elige el idioma del menú. Usa 10–24 caracteres sin espacios. Solo se admiten letras del alfabeto inglés, dígitos y los símbolos <code>! ? . _ -</code>. Incluye al menos una mayúscula, un dígito y uno de esos símbolos.</p>

<p>Nueve segmentos indican el progreso. El primer perfil ya incluye ajustes de pantalla, gráficos, sonido, controles y HUD. La casilla «<strong>Ir a la preparación del juego</strong>» solo aparece en el primer perfil y está desmarcada de forma predeterminada. Pulsa «Siguiente» para revisar o cambiar los ajustes de los pasos 2 a 6. Si prefieres ir directamente al paso 7 con esos mismos ajustes, marca primero la casilla.</p>

<p><strong>Ajustes iniciales</strong> · El juego se inicia a pantalla completa con sincronización vertical, un límite de 60 FPS, un campo de visión de 90° y una escala de renderizado de 2×. Los cuatro niveles de volumen están al 100 %. El dispositivo de entrada se selecciona automáticamente. La escala de los subtítulos del HUD es del 65 %.</p>

<p>Los cambios se guardan automáticamente. Usa «Atrás» y «Siguiente» para cambiar de paso. Una vez guardado el nombre, la configuración se reanuda al volver a abrir el lanzador. «Crear perfil» abre el menú principal.</p>

<p>El primer perfil es obligatorio. Para descartar un perfil adicional que aún estás configurando, selecciona «Cancelar» debajo de la barra de progreso. Espera dos segundos y selecciona «Detener». Comprueba qué perfil está activo.</p>

#### Menú principal y pasos para iniciar el juego

<p><strong>Primeros pasos.</strong> Selecciona un perfil en el menú principal. Si «Jugar» no está disponible, revisa los elementos que aparecen debajo. Primero verifica el juego y el software del sistema y luego prepara los shaders. Antes de iniciar una misión puedes configurar la pantalla, los gráficos, los controles, el HUD y el sonido.</p>

<p><strong>Cómo guardar los cambios.</strong> Los ajustes habituales se aplican al modificarlos. Elige «Guardar» para conservarlos. Si aparece un aviso al salir, elige «Guardar» o «Cancelar». Los preajustes con nombre se crean por separado.</p>

<p><a href="PLAYER.md#música-del-menú">Música del menú</a>. En la pantalla de inicio, pulsa el disco para pausar o reanudar la reproducción. Si la pista no se carga, vuelve a pulsar el disco para reintentar. Arrastra el ratón o el dedo por la forma de onda para desplazarte por la pista. Con el foco en el botón del disco, pulsa <kbd>Tab</kbd> para ir a la línea de tiempo. Usa las flechas izquierda y derecha para retroceder o avanzar un segundo por pulsación. Con un mando, enfoca la línea de tiempo, pulsa Confirmar y usa la izquierda o la derecha de la cruceta. Pulsa Confirmar o Atrás para terminar.</p>

<p><strong>Enlaces y disponibilidad.</strong> En la parte inferior de la pantalla de inicio, el código QR de la izquierda abre <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. El panel de colaboradores enlaza a <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. Los tres códigos QR de la parte superior de Información abren el <a href="https://github.com/VasyanVC">perfil de <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a>, <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> y <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. El archivo del repositorio contiene el código fuente y la documentación. Descarga el lanzador listo para usar desde Releases. Modificaciones y Native Sync aún no están disponibles. Native Sync es el nombre actual de la opción del menú. En la <a href="ROADMAP.md#orden-de-desarrollo-por-plataforma">hoja de ruta</a> está prevista la integración de Vita Sync.</p>

[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Suscripción mensual ↗](https://boosty.to/vasyanvc) · [₽ Donación puntual ↗](https://boosty.to/vasyanvc/donate) · [Cómo apoyar el proyecto](Projects.md#cómo-apoyar-el-proyecto)
</details>

<details open><summary><strong>📦 Paquetes, archivos comprimidos y archivos temporales</strong></summary>

#### Tu copia del juego y el software del sistema

<p><strong>Archivos de origen.</strong> En «Preparar juego», elige una carpeta o un paquete de tu propia copia. Si la ley y tu licencia lo permiten, puedes crear una imagen local de tu copia (dump). Comprueba que coincidan la región y la versión de la actualización. Los paquetes de ediciones distintas pueden ser incompatibles.</p>

<p><strong>Software del sistema.</strong> Debes obtener el software del sistema por separado. Respeta las condiciones del proveedor al descargarlo y usarlo. Consulta las instrucciones de instalación del archivo PUP en la sección sobre el software del sistema.</p>

<p><strong>Verificación.</strong> Selecciona Comprobar para actualizar el estado de los archivos instalados. El estado Listo indica que se han superado las comprobaciones de compatibilidad técnica. Estas comprobaciones no acreditan la procedencia de los archivos ni otorgan derechos. La base de datos muestra dónde se encuentran los datos originales y los preparados.</p>

<p><strong>Partidas guardadas.</strong> Crea un perfil o importa tu propio archivo de perfil. Haz una copia de seguridad de tu progreso antes de importar datos o restablecer el progreso. Guarda el juego original, las actualizaciones y tus archivos personales fuera de la biblioteca de trabajo.</p>

#### Preparación del juego y verificación de versiones

<p><strong>Primeros pasos.</strong> Selecciona la carpeta o paquete del juego y el software del sistema en cualquier orden. Para jugar en modo normal basta con la versión 1.00. La práctica requiere la actualización 1.02 correspondiente. Elige un idioma y pulsa Comprobar y aplicar. Durante la configuración inicial, Siguiente también aplica los cambios. Para importar el juego y la actualización a la vez, selecciona la carpeta que contiene <code>app0</code> y <code>patch0</code>. Ambos deben tener el mismo ID de título.</p>

<p><strong>Ediciones regionales.</strong> PCSE00097 (<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;EE. UU.), PCSB00213 (<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa), PCSB00232 (<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Rusia y <picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polonia) y PCSG00135 (<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japón) usan carpetas distintas. El lanzador selecciona automáticamente el ejecutable de la versión 1.00. La actualización 1.02 y el juego base deben tener el mismo ID de título. Los idiomas disponibles varían según la edición. Algunas mejoras y trucos están diseñados para la versión 1.02.</p>

<p>Cambiar de edición. En Preparar juego, selecciona una edición instalada y un idioma disponible. Puedes cambiar sin volver a importar los mismos archivos. Pulsa Comprobar y aplicar y comprueba que los shaders estén listos. El perfil activo recuerda tu elección. Usa perfiles separados para mantener el progreso de cada uno por separado.</p>

<p><strong>Carpetas y paquetes.</strong> Para datos extraídos, selecciona la carpeta del juego. El selector de paquetes muestra PKG, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z y <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. La extensión permite seleccionar el archivo, pero el contenido debe tener la estructura prevista. Una actualización no sustituye al juego base. Puedes seleccionar los archivos en cualquier orden. Si incluyes un PUP, el lanzador lo instala primero, después instala el juego base y, por último, la actualización correspondiente.</p>

<p>Si falla la verificación. Comprueba que puedas acceder a la carpeta, que haya espacio libre en la unidad y que la versión del paquete coincida. Haz una copia de seguridad de tu progreso antes de volver a importar. Evita mezclar archivos de la instalación de otra persona con los tuyos. <a href="Editions.md#buscar-un-idioma-del-juego">Consulta los idiomas disponibles para cada ID del título</a> antes de importar otra edición.</p>

#### Importar archivos ZIP, 7z, RAR y PKG

<p>En «Preparar juego», elige la opción de paquete. La versión portátil incluye <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> para los archivos ZIP, 7z y RAR. Puedes seleccionar un archivo PKG directamente.</p>

<p><strong>Qué se puede importar a la vez.</strong> Incluye una sola edición por archivo comprimido. Puedes incluir el juego base con una actualización, solo el juego base o solo la actualización. El importador busca archivos PKG y carpetas que contengan sce_sys/param.sfo. 0.0.1 · Extrae por separado los archivos comprimidos anidados. No hace falta comprimir un PKG independiente. 0.0.2 · Los archivos ZIP, 7z y RAR admiten dos niveles de anidamiento. Cada importación admite hasta 16 archivos comprimidos, 50 000 entradas y 8 GiB de datos descomprimidos en total.</p>

<p><strong>Extracción manual.</strong> Abre tu archivo en <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, elige «Extraer» y selecciona otra carpeta vacía. Conserva la estructura de carpetas. Si obtienes un archivo PKG, selecciónalo en el lanzador. Si ya has extraído el juego, elige la carpeta que contiene directamente sce_sys. Evita combinar carpetas de ediciones distintas.</p>

#### Límites de importación y archivos temporales

<p><strong>Antes de la extracción.</strong> El importador examina la lista de entradas del archivo y rechaza las entradas cifradas, los enlaces, las rutas duplicadas y las que apuntan fuera de la carpeta de extracción. Admite un máximo de 50 000 entradas y un total de 8 GiB de datos descomprimidos.</p>

<p><strong>Espacio libre.</strong> En la unidad que contiene la carpeta temporal del lanzador, reserva espacio para los archivos del juego descomprimidos y al menos 256 MiB adicionales. Ten en cuenta también el espacio que ocupa la biblioteca, sobre todo si está en la misma unidad.</p>

<p><strong>Después de la extracción.</strong> La extracción tiene un límite de cinco minutos. Después se comprueban las rutas resultantes, los tipos de paquete y las ediciones. Al finalizar normalmente, se elimina la carpeta temporal de preparación. Estas comprobaciones no acreditan la autenticidad del contenido. Usa archivos de fuentes fiables.</p>
</details>

<details open><summary><strong>💾 Software del sistema, idiomas y almacenamiento</strong></summary>

#### Descarga e instalación del software del sistema

<p>La primera vez, descarga el software del sistema <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74 de <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> o selecciona el archivo PUP original. En la versión 0.0.2, usa "Carpeta 3.74" solo para reutilizar los archivos extraídos de una instalación anterior. El lanzador comprueba el tamaño y el hash SHA-256 del PUP o el archivo de versión y dos módulos de la carpeta.</p>

<p>Cómo funciona Descargar. El lanzador solicita la página del proveedor y localiza la actualización del sistema. La disponibilidad depende del proveedor. Las direcciones, la disponibilidad regional y las condiciones pueden cambiar. Si falla la descarga, puedes seleccionar un archivo compatible que hayas obtenido legalmente antes. El enlace PSVUPDAT.PUP abre la página del software del sistema de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si el lanzador sigue indicando que faltan archivos, deja la carpeta en su sitio. <a href="#4-configura-el-software-del-sistema">Vuelve a instalar el software del sistema</a> con Descargar o con el PUP original 3.74. El lanzador comprueba el registro de versión y dos módulos necesarios.</p>

<p><strong>Actualizaciones separadas.</strong> La actualización del software del sistema y la del juego cumplen funciones distintas. Instalar una no instala la otra. La descarga del software del sistema no incluye niveles, partidas guardadas ni la actualización del juego.</p>

#### Idioma del lanzador, idioma del juego y región

<p><strong>Idioma del lanzador.</strong> Al aplicar un idioma al juego, también cambian el lanzador y la superposición. Después puedes cambiar el idioma de la interfaz en el menú del perfil. La elección se guarda para el perfil activo. Afecta a las etiquetas, los mensajes, la indicación para omitir vídeos y las notificaciones de trofeos locales. No modifica los textos, los diálogos ni los vídeos del juego.</p>

<p><strong>Idioma del juego.</strong> El lanzador contrasta la selección con los idiomas detectados en la instalación. Si falta un idioma, comprueba la edición y los archivos. El selector no descarga traducciones ni proporciona grabaciones de voz que falten.</p>

<p><strong>Región y transferencias.</strong> Cada edición corresponde a una región. Haz una copia de seguridad antes de transferir partidas guardadas de una edición a otra. Que dos versiones compartan un idioma no garantiza que una acepte el progreso o la actualización de la otra.</p>

#### Almacenamiento, archivos de trabajo y copias de seguridad

<p>Ubicaciones de los archivos. Abre Preparar juego → Base de datos. Elige una edición instalada para localizar el paquete de origen, los archivos extraídos, el contenido multimedia, los recursos, el software del sistema, el perfil, el lanzador y los diagnósticos. Mostrar selecciona un archivo y Abrir entra en una carpeta. Las entradas dependen de los datos disponibles.</p>

<p><strong>Escritura en disco.</strong> La importación, la extracción, la preparación, los cambios de ajustes y las partidas crean o actualizan archivos locales. Guarda copias independientes de la imagen original y de la actualización del sistema. El contenido de la biblioteca de trabajo puede cambiar.</p>

<p><strong>Antes de mover archivos.</strong> Cierra el juego y espera a que terminen las operaciones con archivos. Exporta por separado los perfiles que necesites. Tras el traslado, comprueba que se detecte la biblioteca, se carguen los perfiles y se conserve tu progreso antes de eliminar las copias anteriores.</p>
</details>

---

<sub>[↑ Volver al primer inicio](README.md#primer-inicio) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
