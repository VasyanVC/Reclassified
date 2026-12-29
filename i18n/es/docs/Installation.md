# De tu copia de PS Vita al primer inicio

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Installation.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Installation.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Installation.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Installation.md) **[<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](Installation.md)** [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Installation.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Installation.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Installation.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primeros-pasos) › [Todas las guías](README.md) › [🎮 Primer inicio](README.md#primer-inicio)</sub>

> [!IMPORTANT]
> Esta guía cubre el lanzador interno <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. La documentación ZIP no contiene ningún instalador. Usted necesita su propia copia legalmente comprada del juego original <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita y el [software oficial del sistema](#4-configura-el-software-del-sistema). Si utiliza una actualización, coincida con su ID del título al juego base.

[Obtenga una lista de verificación para su edición](Setup.md) · [Elegir un método de importación](Setup.md#métodos-de-importación) · [Informar de un problema de configuración](../SUPPORT.md#informes-sobre-la-configuración)

[Requisitos](#requisitos) · [Primer inicio](#primer-inicio) · [Importación](#3-importa-el-juego) · [Software de sistema](#4-configura-el-software-del-sistema) · [Próximo inicio](#iniciar-una-segunda-sesión) · [Actualizaciones](#actualizaciones)

[Lista de verificación Offline y verificación de archivos](Setup.md#crear-una-única-lista-de-comprobación)

## Requisitos

Planeamos probar un PC con 8 GB del sistema RAM. Las pruebas <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows hasta la fecha se utilizaron 16 GB. El rendimiento estable en 8 GB sigue sin ser verificado. La memoria de vídeo es separada.

| Tema | Configuración actual del desarrollo |
| --- | --- |
| Sistema | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. La guía de lanzamiento recomienda una instalación Windows 11 actualizada. |
| Lanzador | <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime se requiere por separado. El paquete interno incluye.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET, el intérprete <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python y scripts de soporte. |
| Gráficos | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan a <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU. Mínimo GPU y VRAM todavía están siendo evaluados. |
| Juego | Su propia edición de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita en 1.00. El juego normal funciona con el juego base. La práctica sin conexión requiere la actualización oficial 1.02 para el mismo ID del título. · [Entrenamiento sin conexión](Profiles.md#práctica-sin-conexión-y-registros-locales) |
| Software de sistema | Software oficial del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Meta 3.74 o posterior. Versión actual 3.74 solamente. |
| Importación | Un directorio de juego o standalone PKG. [<picture><img src="../../../docs/marks/archive.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZIP](https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5), [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z](https://www.7-zip.org/7z.html) y [<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR](https://www.rarlab.com/) manejan utiliza una instalación local de <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip. |

### Comparar tu PC

El portátil de prueba ejecuta <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro con un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, 16 GB de RAM y dos procesadores gráficos. Compruebe qué GPU el juego utilizado antes de comparar las tasas de fotograma.

| Su configuración | Referencia más cercana | Qué hacer para comprobar |
| --- | --- | --- |
| 🔋 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrado en batería | [Diez entradas de misión](Performance.md#pruebas-de-campaña-con-radeon) | Compare el mismo modo de misión y potencia. |
| 🔌 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrado en potencia AC | [Misiones 1 y 7](Performance.md#nuevas-pruebas-con-el-equipo-enchufado) | Compara las pruebas de una misma fila. La prueba con batería usó una referencia distinta. |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU · 8 GB VRAM | [Operación 1](Performance.md#operación-1) | Esta prueba histórica utilizó una versión diferente y una ventana de muestreo. |
| 🔎 8 GB sistema RAM | [Prueba de hardware pendiente](ROADMAP.md#4-medir-el-rendimiento-en-un-pc-con-8-gb-de-ram) | Se planea realizar una prueba de cuatro núcleos, ocho hilos CPU y un GPU con 4 GB de VRAM. No hay estimación FPS disponible. |

<sub>¿Diferente hardware? [Compare dos pruebas en su propio PC](Comparison.md#comparar-dos-pruebas) con la misma misión, configuración y modo de potencia.</sub>

### Plataformas

[🗺️ Fases de desarrollo](ROADMAP.md#orden-de-desarrollo-por-plataforma) · [📊 Resultados de la prueba <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Performance.md) · [🛟 Ayuda para la configuración](../SUPPORT.md#informes-sobre-la-configuración)

| Plataforma | Disponibilidad |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | Versión de desarrollo actual. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 se recomienda. Windows 10 22H2 es un objetivo de compatibilidad. |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | Planeada junto a <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android y mods. Las primeras pruebas están destinadas a <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS con <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine y <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton siguen sin ser verificados. |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | [Planeada junto con <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux y mods](ROADMAP.md#11-planificar-la-adaptación-a-android). Todavía no se han determinado dispositivos compatibles y requisitos mínimos. |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | Planeada con Vita Sync en la siguiente fase. El primer objetivo es un <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac M1 con <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal. <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Macs están fuera del plan actual. |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | Planeamos un puerto a la consola original después del puerto <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Utilizar los avisos de botón <picture><img src="../../../docs/marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo en PC no requiere una versión de consola. |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | Tentativa. Podemos explorar un puerto después de la fase <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. · [Por decidir](ROADMAP.md#posible-adaptación-a-wii-u) |

<details open><summary><strong>🖥️ <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows especificaciones y tiempos de fotograma</strong></summary>

#### Plataformas y requisitos

<p>La versión interna actual funciona en <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. En todas las fases seguiremos mejorando el rendimiento, la estabilidad, el lanzador y su interfaz.</p>

<p>En la primera fase prevemos desarrollar mods en paralelo con las versiones para <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 y <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android.</p>

<p>La siguiente fase combinará la versión para <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS con la integración de Vita Sync. Después prevemos adaptar el juego a la <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> original. Más adelante podríamos considerar una versión para <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

<p>El modo multijugador aún no está disponible. Podría estrenarse durante el desarrollo de las versiones para <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux y <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android y de los mods, o durante la fase de <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Aún no hay fecha.</p>

[Fases de desarrollo](ROADMAP.md#orden-de-desarrollo-por-plataforma) · [Multijugador](ROADMAP.md#multijugador)

<p>Cada plataforma necesita un lanzador y tiempo de ejecución compatibles. No hay versión pública disponible. Si se publica una versión en <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>, compruebe el sistema operativo, la arquitectura CPU y la versión antes de descargarla.</p>

<p>Las configuraciones de las futuras versiones son propuestas para las pruebas. Aún no se han confirmado los requisitos mínimos, los FPS ni las fechas de lanzamiento. Evita comprar hardware basándote solo en estas estimaciones.</p>

#### Guía de hardware para Windows

<p>Preferir <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64. El objetivo de compatibilidad <a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2">Windows 10 x64</a> es 22H2. Compruebe el controlador <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> y <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Alcanzar la pantalla de inicio confirma que el lanzador comenzó y cargó un perfil. Juegos de configuración y juego requieren cheques separados.</p>

<p>Las mediciones actuales de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows utilizan 16 GB del sistema RAM. Probando a 8 GB todavía está pendiente. La memoria de vídeo es separada.</p>

<p>El portátil de prueba del proyecto usa <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro, un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS, 16 GB de RAM y una <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU con 8 GB de VRAM.</p>

<p>También se prevén pruebas con un equipo más modesto de 4 núcleos, 8 hilos, 8 GB de RAM y 4 GB de VRAM. Aún no se ha comprobado si puede mantener 30 o 60 FPS estables.</p>

<p>Reserva espacio para el juego extraído, la actualización, el software del sistema, la caché de shaders y los perfiles. Durante la importación, el archivo comprimido y su contenido extraído pueden ocupar espacio a la vez. Comprueba el espacio libre antes de extraer los archivos.</p>

#### Rendimiento y tiempo por fotograma

<p>Empieza con 30 FPS y una resolución de renderizado moderada. Cada fotograma dispone de unos 33,3 ms a 30 FPS o 16,7 ms a 60 FPS. La media de FPS puede ocultar tirones.</p>

<p>En «Supervisión», elige «Ritmo de fotogramas». Tras preparar los shaders, recorre dos veces la misma ruta sin cambiar el modo de energía, la resolución ni la sincronización vertical.</p>

<p>Si bajan los FPS, reduce la resolución de renderizado un nivel. Prueba el suavizado por separado. Si ninguna de las dos medidas ayuda, restaura la calidad anterior y revisa las tareas en segundo plano y el modo de energía.</p>
</details>

<details open><summary><strong>🗓️ Planes de plataforma y posibles puertos futuros</strong></summary>

#### Plan de pruebas para Linux

<p>Para las primeras pruebas se propone <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64 con 16 GB de RAM y una GPU con un controlador compatible con <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Las demás distribuciones requieren pruebas independientes. Esta configuración servirá de referencia para comparar los resultados con <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>Tenemos previsto mantener <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> y <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Probaremos por separado <a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> y los controladores del fabricante para evaluar la compilación de shaders, el sonido, los controles y el ritmo de los fotogramas.</p>

<p>Hay que adaptar la ventana del lanzador, las rutas de los perfiles y el bloqueo de archivos. Aún no se ha verificado el funcionamiento con <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine ni con <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton.</p>

#### Android

<p>El trabajo en <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android está planificado junto con <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux y mods. Todavía no hay versión o lista de compatibilidad con dispositivos.</p>

#### macOS y Apple Silicon

<p>Las primeras pruebas están previstas en un <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> con <a href="https://support.apple.com/en-sg/120282"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a>. Compararemos 16 y 8 GB de memoria unificada, empezando por 16 GB. Aún no se ha fijado la versión mínima de macOS.</p>

<p>Para ejecutar el juego de forma nativa en <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon se necesita una compilación para <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64. Tenemos previsto usar <a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> y traducir los shaders de <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> a <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language. No copies la caché de shaders de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>La CPU y la GPU comparten la memoria. Las pruebas evaluarán la carga de texturas, la presión sobre la memoria y la regularidad de los fotogramas en sesiones prolongadas. Por ahora no se incluyen los Mac con procesadores <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel.</p>

<p>Tenemos previsto añadir la sincronización mediante Vita Sync en paralelo con la versión para <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Esta función aún no está disponible.</p>

#### Nintendo Switch original

<p>Después de la fase de <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, prevemos adaptar el juego a la <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> original. Aún no hay una versión disponible para la consola. Tras las pruebas se definirán los objetivos de software del sistema, almacenamiento y FPS.</p>

<p>Primero hay que evaluar los límites de memoria, los gráficos y los controles. Después se probarán los modos portátil y TV. Se desconoce si el juego será compatible.</p>

<p>«<picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console» permite elegir los símbolos de los botones que se muestran en PC. Si conectas los <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con o un <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller a un PC, usa la versión para PC.</p>

#### Wii U

<p>Podemos explorar un puerto <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U después de la fase <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. No hay trabajo de desarrollo programado.</p>
</details>

## Primer inicio

**Mantenga la instalación interna juntos.** Comience <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified desde su atajo de lanzamiento. La carpeta de previsualización depende de otras partes de la instalación para cargar perfiles y preparar el juego. Si se movió sólo esa carpeta, compruebe la instalación antes de cambiar los datos de cualquier jugador. · [comprobar la instalación](../SUPPORT.md#problemas-de-inicio-y-pantallas-negras)

1. Crea un perfil. Elige un avatar y un idioma para la interfaz. Tu apodo debe tener 10–24 caracteres sin espacios. Usa solo letras (A–Z, a–z), dígitos (0–9) y los símbolos `! ? . _ -`. Incluye al menos una mayúscula, un dígito y uno de esos símbolos. El asistente guarda tu progreso a medida que avanzas. Reanuda la configuración si se interrumpe. · [Reanudar una configuración interrumpida](Profiles.md#reanudar-la-configuración-del-perfil)

   El lanzador utiliza su lenguaje de interfaz para los títulos de carpetas y archivos. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows suministra botones estándar como Open y Cancel, por lo que su idioma puede diferir.
2. Seleccione la pantalla, gráficos, sonido, controles y configuración HUD. Comience con predeterminados si desea comparar el rendimiento más adelante.
3. **Abrir juego de configuración.** Seleccione su software de juego y sistema en cualquier orden. Confirme el título detectado ID, seleccione un idioma disponible y seleccione Comprobar y aplicar. Durante la configuración inicial, Next también aplica tus opciones.
4. Finalizar la creación del perfil. Seleccione Siguiente, revise Cheats e Información, a continuación, seleccione Crear perfil.
5. **Preparen los shaders.** En la pantalla de inicio, elija Shader Compilation bajo Play si se le solicita. Una actualización de controlador o reajuste de caché puede requerir otra compilación.
6. **Confirme el perfil activo y la edición.** [Si Play permanece bloqueado](../SUPPORT.md#por-qué-está-bloqueado-el-botón-jugar), compruebe las dos filas de preparación debajo de él.

### Elige tu punto de partida

<details><summary>Tengo una carpeta, un PKG o un archivo</summary>

Para una nueva edición, seleccione el juego base y, opcionalmente, la actualización regional coincidente. Puede seleccionar los archivos en cualquier orden. Si usted incluye un PUP, el lanzador instala el software del sistema primero. Instala el juego base antes de la actualización de coincidencia. La práctica requiere 1.02 para esa edición. Si la edición ya está instalada, cambie sin importarla de nuevo. Para una carpeta, elija el directorio que contiene <code>sce_sys</code>. Un solo PKG no necesita ningún envoltorio ZIP. Utilice una edición por archivo. Usted puede empaquetar el juego base, su actualización coincidente o ambos. [Compruebe el diseño y los límites](#3-importa-el-juego). · [interruptor sin importarlo de nuevo](#5-verifica-y-juega)

</details>

<details><summary>Tengo una copia de seguridad o sólo una actualización</summary>

Mantenga una copia de seguridad de Content Manager para la recuperación. El lanzador no puede importarlo directamente. Una actualización 1.02 también necesita una base 1.00 con el mismo ID del título. [Identificar la edición](Editions.md) · Revise los requerimientos de copia. · [Revisar los requisitos de copia](#2-haz-una-copia-privada)

</details>

<details><summary>Tengo el juego pero todavía necesito el software del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita</summary>

En la configuración del juego, utilice Descargar o seleccione su propio PUP. La versión actual comprueba el 3.74 PUP por separado de la actualización del juego. [Compruebe el tamaño del archivo y <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](#4-configura-el-software-del-sistema).

</details>

## 1 Identifica tu copia

[Compare los IDs de título y los idiomas de juego](Editions.md)

Compruebe el ID del título en la tarjeta o en los metadatos de aplicación instalados. Use el mismo ID para ambas carpetas. La base es 1.00 y la actualización opcional soportada es 1.02. Un parche solo no puede comenzar el juego. Elija la edición por ID antes de elegir un idioma. PCSB00213 y PCSB00232 tienen diferentes conjuntos de idiomas a pesar de ser versiones europeas.

## 2 Haz una copia privada

Utilice su propia copia del juego. Elija un método de exportación permitido para su sistema y ubicación. Mantenga una copia de seguridad separada.

- **Respaldo de consola.** En un sistema con el Asistente de Administrador de Contenidos ya disponible, conecte su <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita al PC, open Content Manager → Copiar Contenido → Sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita a PC → Aplicaciones, seleccione el juego si aparece y lo copia. Compruebe las instrucciones de [transferencia de aplicaciones](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html) y copia de seguridad de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Esta es una copia de recuperación. Una copia de seguridad de Content Manager no es una importación de lanzador compatible. · [Instrucciones de copia de seguridad](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html)
- **Un basurero.** Si su <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita ya proporciona acceso autorizado a los archivos de juego legibles, localice la carpeta de título bajo `gro0:app` para una tarjeta o `ux0:app` para un juego instalado. Copie la carpeta completa a un nuevo directorio en el PC, preservando nombres de archivo y jerarquía. Copia la carpeta de emparejamiento de `ux0:patch` por separado si la actualización está instalada. Comprueba la transferencia completada antes de desconectar. Vea el arranque rápido <picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K para el diseño del directorio Vita. Sus formatos de instalación difieren de este lanzador. · [Vita3K quickstart](https://vita3k.org/quickstart)
- **Paquete existente.** Si ya tiene un PKG compatible con una fuente autorizada, escogelo directamente. El lanzador no adquiere el juego, actualizaciones o licencias perdidas. Copias de seguridad cifradas, copias incompletas y ejecutables modificados pueden fallar la verificación. Renombrarlos o ponerlos en un ZIP no los hará compatibles.

Ejemplo para la edición <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US. Seleccione cada carpeta que contiene directamente `sce_sys`. Mantenga sus originales fuera de la biblioteca.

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

Cree un perfil local. Abrir juego de configuración y elegir Carpeta o paquete. Si la base y la actualización son separadas, puede seleccionar uno primero. En un archivo combinado, mantenga los dos directorios separados. Cambiar el ID del título aclara la selección de fuentes previas. El lanzador lee los metadatos locales y comprueba el ID del título y la versión antes de aceptar una selección. Utilice 1.00 para el juego base y 1.02 para su actualización opcional. Pasar este cheque no garantiza que el ejecutable o cada recurso coincida.

ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z y <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR necesitan [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip](https://www.7-zip.org/) en su instalación estándar <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Incluya en la mayoría de un juego base y una actualización coincidente. Una versión sin soporte o un segundo juego en el mismo archivo hace que el programa del lanzador rechace toda la selección. El importador rechaza los caminos duplicados y las entradas cifradas. Extraer archivos anidados por separado. Un PKG independiente no necesita ningún envoltorio de archivos.

Si un archivo <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR no abre, prueba tu propio archivo en <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip y compruebe el ID del título y la versión de cada artículo. El lanzador reconoce ahora las entradas ordinarias de <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 con campos de enlace vacíos. Si el archivo pasa la prueba, pero el lanzador todavía lo rechaza, reporte el problema de configuración. Incluye la versión <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip y el tamaño sin empaquetar. Mantenga los nombres de archivo, caminos y datos de juego privados. · [informar del problema de configuración](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Comprobar el espacio necesario para el archivo

📦 **Antes de importar** · En <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, abra el archivo a su nivel superior y seleccione todas las entradas. Use el total desempaquetado Talla en bytes. La columna Packed Size muestra datos comprimidos y puede subestimar el espacio necesario.

| Qué hacer para comprobar | Límite o requisito |
| --- | --- |
| Contenido del archivo | Hasta 50.000 entradas y 8 GiB sin empaquetar (8,589,934,592 bytes). Más espacio en disco no puede elevar ni un límite. |
| Unidad temporal | Tamaño sin empaquetar más 256 MiB. Un archivo 3 GiB después de la extracción necesita 3,328 MiB de espacio temporal. |
| Unidad de biblioteca | Deja espacio adicional para el juego instalado y las actualizaciones. Si ambas ubicaciones comparten una unidad, presupuesto para ambos a la vez. [Ver tamaños medidos](Performance.md#almacenamiento-local). |

[Calcular espacio temporal en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Setup.md#crear-una-única-lista-de-comprobación) · Elija Archivo y introduzca sólo el recuento de byte sin empaquetar. Por ejemplo, ingrese `3221225472`. El cálculo no puede inspeccionar su archivo o comprobar la unidad.

## 4 Configura el software del sistema

Utilice un PUP oficial no modificado de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified actualmente acepta 3.74 solamente. El objetivo es 3.74 o más tarde. Planeamos añadir soporte para versiones más nuevas como las verificamos.

| Archivo | Resultado |
| --- | --- |
| Original <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 3.74 PUP | Aceptado cuando el encabezado, el tamaño y el partido <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. El lanzador verifica el archivo local de nuevo antes de la instalación. |
| A later <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony release | Esperar una versión de lanzamiento que lo apoye explícitamente. Un número de versión superior por sí solo no puede confirmar la compatibilidad. |
| Más viejo, modificado, incompleto o desconocido PUP | Rechazado. Obtenga el archivo original directamente desde <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Renombrar un archivo no puede cambiar su contenido. |

Abra la fila de software del sistema en la configuración del juego. Seleccione Descargar para solicitar la actualización de la página de soporte [<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/) o seleccione un PUP local. El cheque local funciona fuera de línea. Una descarga de firmware no instala un parche de juego.

Si el software del sistema todavía parece faltar, deje la carpeta existente en su lugar. El lanzador comprueba el registro de versión instalado y dos módulos requeridos contra la misma lista de archivos que utiliza el tiempo de ejecución. Un nombre de carpeta por sí solo no puede establecer que la instalación está completa. Seleccione el PUP original de nuevo o use Download, a continuación, compruebe el indicador de software del sistema.

Para el 3.74 oficial PUP el tamaño esperado es de 133,834,240 bytes. Ambos caminos verifican <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Para inspeccionar su propio archivo en <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, ejecute lo siguiente desde el directorio que lo contiene y sustituya su nombre real.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 Verifica y juega

[🔒 El botón Jugar está bloqueado](../SUPPORT.md#por-qué-está-bloqueado-el-botón-jugar) · [🪟 Ventana blanca o pantalla negra](../SUPPORT.md#problemas-de-inicio-y-pantallas-negras)

1. Seleccione el idioma del juego. Use Check y aplique para guardar los cambios pendientes o Check para verificar la configuración actual. Puede cambiar entre ediciones instaladas sin importarlas de nuevo.
2. Revise los indicadores de software de juego y sistema. Si ha seleccionado una actualización, confirme la edición y la versión.
3. Regrese al menú principal. Si Shader Compilation está pendiente bajo Play, seleccione y espere a que termine. Cambiar ediciones o actualizar su controlador de gráficos puede requerir un nuevo caché de tono.
4. Compruebe el perfil activo, a continuación, seleccione Reproducir. Si el botón permanece bloqueado, siga el paso pendiente directamente debajo de él.

**Mantener una edición seleccionada.** Si la única edición instalada difiere de su elección guardada, el lanzador puede mostrarlo temporalmente. Para mantenerlo, seleccione su idioma incluso si ya está resaltado, luego elija Check y aplicar. Cancelando deja tu edición guardada sin cambios. Si tiene varias ediciones y ninguna se selecciona, elija el ID del título primero.

Mantenga su juego, PUP, ahorra y el perfil exporta privado. Un cheque exitoso establece la identidad de archivo solamente. Antes de compartir una captura de pantalla o reportar, eliminar caminos personales y notificaciones.

---

[Primeros pasos](../README.md#primeros-pasos) · [Primer inicio](#primer-inicio) · [Controles de configuración](PLAYER.md#controles)

[Configuración del juego y primer inicio](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Iniciar una segunda sesión

Seleccione el perfil por nombre y avatar. Consulta la edición bajo Juego de configuración y uso. Reutiliza archivos preparados para otros perfiles en este PC. Después de una actualización del controlador o un cambio en la escala de renderizado, compruebe si la preparación del tono se solicita de nuevo.

**Si Play no está disponible**, lea el paso pendiente directamente debajo de él. Use Juego de configuración → Base de datos para localizar el paquete fuente o directorio preparado. En Información, busque perfiles, shaders o HUD para encontrar ayuda sin abrir un navegador. · [Configuración del juego → Base de datos](Profiles.md#encontrar-archivos-en-la-base-de-datos)

## Actualizaciones

**¿Qué versión estás mirando?** La barra de títulos y el menú de perfil muestran la versión <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified instalada. La configuración del juego muestra la versión del juego y comprueba el software del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita por separado. Por ejemplo, ver 3.74 junto a 1.00 es normal si juegas sin el parche opcional.

| ¿Qué cambió? | Qué hacer para comprobar |
| --- | --- |
| Versión <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | En el menú de perfil, seleccione el número de versión para leer las notas de versión instaladas, si está disponible. Check for updates has no update source in this version. Exportar cada perfil de reproductor antes de cambiar las versiones. El repositorio ZIP no puede actualizar el lanzador. · [Exportar cada perfil de jugador](Profiles.md#en-el-pc-original) |
| Juego base · 1.00 | Revisa tu ID del título. Si solo tienes la actualización, importa primero el juego original. El paquete 1.00 no requiere un parche. La [cobertura de juego](Editions.md#cómo-leer-los-resultados) se rastrea por separado. · [Comprobar el ID del título](Setup.md#elige-tu-copia) |
| Parche oficial del juego · 1.02 | Mantenga la base 1.00. Coincide con el ID del título en ambas copias e importa la actualización. La descarga del software del sistema no puede suministrar este parche. · [importar la actualización](#3-importa-el-juego) |
| Software del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita · 3.74 sólo en esta versión | Use Juego de configuración → Software del sistema. Elija Descargar o utilizar un PUP de [<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/) Soporte. Esto no actualiza el juego. · [Configuración del juego → Software del sistema](#4-configura-el-software-del-sistema) |
| Conductor gráfico | Verifique la preparación de la sombra debajo de Play. Si la preparación está pendiente, déjelo terminar antes de comparar el rendimiento. · [comparando el rendimiento](Comparison.md#comparar-dos-pruebas) |

<details>
<summary>Antes y después de cambiar una versión</summary>

**Antes** · Terminar la sesión y volver al lanzador. Mantenga la exportación anterior intacta y guarde el nuevo bajo un nombre diferente. Perfil ZIPs contienen datos personales y no están encriptados. Manténgalos privados.

**Después** · Confirme el jugador activo, el ID del título y la versión del juego. Utilice la lista de verificación de perfil para comparar un puesto de control familiar, un preset HUD y el recuento de trofeos ganado. Si el progreso se ve mal, [pausa antes de escribir un nuevo guardado](Profiles.md#progreso-perdido). · [Lista de verificación del perfil](Profiles.md#verificar-la-transferencia)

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

**¿Algo dejó de funcionar?** Si la misma acción funcionó en una versión anterior, reporte una regresión. Si la configuración nunca terminó, identifique el primer paso bloqueado. Puede informar de una observación sin reinstalar una versión anterior. · [informar de una regresión](Reports.md#funcionaba-antes) · [identificar el primer paso bloqueado](../SUPPORT.md#informes-sobre-la-configuración)

## Guía de consulta del lanzador

<details open><summary><strong>🎮 PC configuración, perfiles y el menú principal</strong></summary>

#### Configuración del PC con Windows 11 o Windows 10

<p><strong>Sistema recomendado.</strong> Usa una instalación oficial de <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 con licencia, activada y al día. Para un PC personal puedes usar Home o Pro. El lanzador no requiere una suscripción a <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a>, no solicita la clave de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ni gestiona la activación.</p>

<p>Compatibilidad con <a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>. El soporte estándar de Windows 10 Home y Pro finalizó el 14 de octubre de 2025. Las versiones LTSC y las actualizaciones de seguridad extendidas tienen sus propios calendarios. La compatibilidad depende de la compilación del sistema operativo, los controladores y los componentes del sistema. No se han probado todas las versiones de Windows 10.</p>

<p><strong>Interfaz y juego.</strong> El paquete <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 incluye.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET. Los menús requieren <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Si la ventana está en blanco, compruebe el tiempo de ejecución y repare usando el instalador de Microsoft si es necesario. El renderizador de juego necesita un piloto de <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Obtenga actualizaciones de controlador de los gráficos o fabricante de PC.</p>

#### Inicio y personalización

<p>La primera vez que uses el lanzador o al añadir un perfil, pulsa el icono del lápiz para elegir entre 27 avatares. Elige el idioma del menú. Usa 10–24 caracteres sin espacios. Solo se admiten letras del alfabeto inglés, dígitos y los símbolos <code>! ? . _ -</code>. Incluye al menos una mayúscula, un dígito y uno de esos símbolos.</p>

<p>Nueve segmentos indican el progreso. Tras elegir el nombre, configura la pantalla, los gráficos, el sonido, los controles y el HUD. Después revisa los archivos del juego, los trucos opcionales y la información.</p>

<p>Los cambios se guardan automáticamente. Usa «Atrás» y «Siguiente» para cambiar de paso. Una vez guardado el nombre, la configuración se reanuda al volver a abrir el lanzador. «Crear perfil» abre el menú principal.</p>

<p>El primer perfil es obligatorio. Para descartar un perfil adicional que aún estás configurando, selecciona «Cancelar» debajo de la barra de progreso. Espera dos segundos y selecciona «Detener». Comprueba qué perfil está activo.</p>

#### Menú principal y pasos para iniciar el juego

<p><strong>Primeros pasos.</strong> Selecciona un perfil en el menú principal. Si «Jugar» no está disponible, revisa los elementos que aparecen debajo. Primero verifica el juego y el software del sistema y luego prepara los shaders. Antes de iniciar una misión puedes configurar la pantalla, los gráficos, los controles, el HUD y el sonido.</p>

<p><strong>Cómo guardar los cambios.</strong> Los ajustes habituales se aplican al modificarlos. Elige «Guardar» para conservarlos. Si aparece un aviso al salir, elige «Guardar» o «Cancelar». Los preajustes con nombre se crean por separado.</p>

<p><a href="PLAYER.md#música-del-menú">Música de menú</a>. En la pantalla de inicio, seleccione el registro para pausar o reanudar la reproducción. Si la pista no se carga, seleccione el registro de nuevo para volver a entrar. Arrastre a través de la forma de onda con el ratón o el dedo para buscar. Con el botón de registro enfocado, presione <kbd>Tab</kbd> para llegar al cronograma. Presione la tecla de flecha izquierda o derecha para mover un segundo a la vez. En un controlador, concéntrese en el cronómetro, presione a la izquierda o a la derecha en el D-pad. Presione Confirmación o Regreso para terminar.</p>

<p><strong>Enlaces y disponibilidad.</strong> En la parte inferior de la pantalla de inicio, el código QR izquierdo abre <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. El tablero de apoyo se vincula a <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. En la parte superior de la información, los tres códigos QR abren el perfil GitHub de <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>, <a href="https://github.com/VasyanVC/Reclassified">Reclassified</a> y <a href="https://boosty.to/vasyanvc">Boosty</a>. Para abrir el repositorio Reclassified privado, accede a <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub con una cuenta que tiene acceso. El repositorio ZIP contiene documentación y recursos de apoyo. No incluye una versión jugable. Las modificaciones y Native Sync aún no están disponibles. Native Sync es la etiqueta del menú actual. La <a href="ROADMAP.md#orden-de-desarrollo-por-plataforma">hoja de ruta</a> enumera la integración Vita Sync como trabajo planificado.</p>
</details>

<details open><summary><strong>📦 Paquetes, archivos y archivos temporales</strong></summary>

#### Tu copia del juego y el software del sistema

<p><strong>Archivos de origen.</strong> En «Preparar juego», elige una carpeta o un paquete de tu propia copia. Si la ley y tu licencia lo permiten, puedes crear una imagen local de tu copia (dump). Comprueba que coincidan la región y la versión de la actualización. Los paquetes de ediciones distintas pueden ser incompatibles.</p>

<p><strong>Software del sistema.</strong> Debes obtener el software del sistema por separado. Respeta las condiciones del proveedor al descargarlo y usarlo. Consulta las instrucciones de instalación del archivo PUP en la sección sobre el software del sistema.</p>

<p><strong>Verificación.</strong> Selecciona "Check" para actualizar el estado de los archivos instalados. El estado "Ready" indica que se han superado las comprobaciones de compatibilidad técnica. Estas comprobaciones no acreditan la procedencia de los archivos ni otorgan derechos. La base de datos muestra dónde se encuentran los datos originales y los preparados.</p>

<p><strong>Partidas guardadas.</strong> Crea un perfil o importa tu propio archivo de perfil. Haz una copia de seguridad de tu progreso antes de importar datos o restablecerlo. Guarda el juego original, las actualizaciones y tus archivos personales fuera de la biblioteca de trabajo.</p>

#### Preparación del juego y verificación de versiones

<p><strong>Primeros pasos.</strong> Elija su carpeta de juego o paquete y el software del sistema en cualquier orden. La versión 1.00 es suficiente para el juego normal. La práctica requiere la actualización de 1.02 coincidente. Seleccione un idioma y elija Revisar y aplicar. Durante la configuración inicial, Next también aplica estos cambios.</p>

<p><strong>Ediciones regionales.</strong> PCSE00097 ( <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US), PCSB00213 ( <picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa), PCSB00232 ( <picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Rusia y Polonia) y PCSG00135 (<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japón) utilizan carpetas separadas. La versión 1.00 requiere un tiempo de ejecución regional coincidente. Actualización opcional 1.02 debe coincidir con la región de su juego. Los idiomas disponibles varían por edición. Algunas mejoras y trampas apuntan a 1.02.</p>

<p><strong>Cambio de edición.</strong> En Game setup, seleccione una edición instalada y un idioma disponible. Puede cambiar sin importar los mismos archivos de nuevo. Seleccione Chequear y aplicar, a continuación, verifique la preparación del tono. Su perfil activo recuerda la elección. Use perfiles separados para mantener el progreso separados.</p>

<p><strong>Carpetas y paquetes.</strong> Seleccione el directorio de juego para datos extraídos. El selector de paquetes lista PKG, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z y <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Una extensión le permite seleccionar un archivo, pero el contenido todavía necesita el diseño esperado. Una actualización no puede sustituir el juego base. Puede seleccionar los archivos en cualquier orden. Si se incluye un PUP, el lanzador lo instala primero, seguido por el juego base y luego la actualización de coincidencia.</p>

<p>Si falla la verificación. Comprueba que puedas acceder a la carpeta, que haya espacio libre en la unidad y que la versión del paquete coincida. Haz una copia de seguridad de tu progreso antes de volver a importar. Evita mezclar archivos de la instalación de otra persona con los tuyos. Consulta los idiomas disponibles para cada ID del título antes de importar otra edición. · <a href="Editions.md#buscar-un-idioma-del-juego">Compruebe los idiomas de cada ID del título</a></p>

#### Importar archivos ZIP, 7z, RAR y PKG

<p><strong>Desde el lanzador.</strong> En la configuración del juego, elija la opción del paquete. Para ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z y <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR esta versión llama a la instalación <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows de <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> en <code>C:\Program Files\7-Zip\7z.exe</code>. Un PKG independiente se puede seleccionar directamente sin ponerlo en un ZIP.</p>

<p><strong>Qué se puede importar a la vez.</strong> Incluye una sola edición por archivo comprimido. Puedes incluir el juego base con una actualización, solo el juego base o solo la actualización. El importador busca archivos PKG y carpetas que contengan sce_sys/param.sfo. Si el juego está dentro de otro ZIP, extrae primero ese ZIP por separado.</p>

<p><strong>Extracción manual.</strong> Abre tu archivo en <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, elige «Extraer» y selecciona otra carpeta vacía. Conserva la estructura de carpetas. Si obtienes un archivo PKG, selecciónalo en el lanzador. Si ya has extraído el juego, elige la carpeta que contiene directamente sce_sys. Evita combinar carpetas de ediciones distintas.</p>

#### Límites de importación y archivos temporales

<p><strong>Antes de la extracción.</strong> El importador examina la lista de entradas del archivo y rechaza las entradas cifradas, los enlaces, las rutas duplicadas y las que apuntan fuera de la carpeta de extracción. Admite un máximo de 50 000 entradas y un total de 8 GiB de datos descomprimidos.</p>

<p><strong>Espacio libre.</strong> En la unidad de archivos temporales debe caber el contenido descomprimido y quedar al menos 256 MiB libres. La biblioteca de trabajo también ocupa espacio en la unidad de destino. Comprueba el espacio de la unidad de archivos temporales de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows aunque la biblioteca esté en otro disco.</p>

<p><strong>Después de la extracción.</strong> La extracción tiene un límite de cinco minutos. Después se comprueban las rutas resultantes, los tipos de paquete y las ediciones. Al finalizar normalmente, se elimina la carpeta temporal de preparación. Estas comprobaciones no acreditan la autenticidad del contenido. Usa archivos de fuentes fiables.</p>
</details>

<details open><summary><strong>💾 Software del sistema, idiomas y almacenamiento</strong></summary>

#### Descarga e instalación del software del sistema

<p><strong>Dos métodos de instalación.</strong> Seleccione un.pup local o seleccione Descargar. Ambos caminos actualmente verifican el tamaño de archivo <a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita</a> 3.74 oficial y <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> contra valores conocidos. Los muñecos son rechazados.</p>

<p><strong>Qué hace el botón «Descargar».</strong> El lanzador solicita la página del proveedor y localiza la actualización del sistema. La disponibilidad depende del proveedor. Las direcciones, la disponibilidad y los términos regionales pueden cambiar. Si la descarga falla, puede seleccionar un archivo compatible que haya obtenido legalmente antes. El enlace PSVUPDAT.PUP abre la página de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony sobre el software del sistema. Si el lanzador sigue reportando archivos perdidos, deje la carpeta en su lugar. <a href="#4-configura-el-software-del-sistema">Reinstalar el software del sistema</a> mediante Descargar o el 3.74 PUP original. El lanzador comprueba el registro de la versión y dos módulos necesarios.</p>

<p><strong>Actualizaciones separadas.</strong> El software del sistema y las actualizaciones del juego tienen funciones distintas. Instalar uno no actualiza el otro. La descarga del software del sistema no incluye niveles, partidas guardadas ni la actualización del juego.</p>

#### Idioma del lanzador, idioma del juego y región

<p><strong>Idioma del lanzador.</strong> Aplicar un lenguaje de juego también establece el lanzador y los idiomas de superposición. A continuación, puede cambiar el lenguaje de interfaz en el menú de perfil. Esa elección se guarda para el perfil activo. Afecta las etiquetas, los mensajes, el impulso de salto y las notificaciones de trofeos locales. Deja texto en el juego, diálogo y vídeos sin cambios.</p>

<p><strong>Idioma del juego.</strong> El lanzador verifica la selección de los idiomas detectados en la instalación. Si falta un idioma, compruebe su edición y archivos. El selector no descarga traducciones ni suministra grabaciones de voz perdidas.</p>

<p><strong>Región y transferencias.</strong> Cada edición corresponde a una región. Haz una copia de seguridad antes de transferir partidas guardadas de una edición a otra. Que dos versiones compartan un idioma no garantiza que una acepte el progreso o la actualización de la otra.</p>

#### Almacenamiento, archivos de trabajo y copias de seguridad

<p><strong>Ubicación de los archivos.</strong> Abrir juego de configuración → Base de datos. Elija una edición instalada para localizar el paquete fuente, archivos extraídos, medios, activos, software del sistema, perfil, lanzador y diagnóstico. Mostrar selecciona un archivo. Abrir entra en una carpeta. Los registros dependen de los datos disponibles.</p>

<p><strong>Escritura en disco.</strong> La importación, la extracción, la preparación, los cambios de ajustes y las partidas crean o actualizan archivos locales. Guarda copias independientes de la imagen original y de la actualización del sistema. No consideres la biblioteca de trabajo un archivo que se conserva sin cambios.</p>

<p><strong>Antes de mover archivos.</strong> Cierra el juego y espera a que terminen las operaciones con archivos. Exporta por separado los perfiles que necesites. Tras el traslado, comprueba que se detecte la biblioteca, se carguen los perfiles y se conserve tu progreso antes de eliminar las copias anteriores.</p>
</details>

---

<sub>[↑ Volver al primer inicio](README.md#primer-inicio) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
