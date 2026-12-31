# De PS Vita a Windows

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Selecciona un idioma</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/TECHNOLOGY.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/TECHNOLOGY.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/TECHNOLOGY.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/TECHNOLOGY.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="TECHNOLOGY.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/TECHNOLOGY.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/TECHNOLOGY.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/TECHNOLOGY.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primeros-pasos"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Todas las guías</a> › <a href="README.md#documentación-de-referencia-del-proyecto">🧩 Documentación de referencia del proyecto</a></sub></p>

**La versión 0.0.2 está en desarrollo. La última versión disponible para Windows x64 es la 0.0.1.**<br>
🛠️ [Código fuente y compilación](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Archivos y pasos de compilación</summary>

Las pruebas locales con los parámetros del SDK cubrieron las cuatro regiones, las entradas no válidas, la separación de perfiles y el inicio de PCSB00232 con la actualización 1.02. La instalación desde el catálogo aún no se ha probado.

El código fuente del lanzador, el recompilador y el entorno de ejecución está en src. La compilación completa requiere otras dependencias y archivos locales. El repositorio no incluye el juego, el firmware ni las claves.

Para compilar la versión preliminar 0.0.2 también necesitas el ZIP original de Windows de la versión 0.0.1. Contiene los recursos y los ejecutables precompilados.

En [RecompLauncher](https://recomplauncher.com/sdk), abre **Easy Setup** para Reclassified 0.0.2 y selecciona la carpeta del juego base. También puedes indicar una carpeta aparte con la actualización 1.02 de la misma región y el software oficial del sistema PS Vita 3.74, ya sea un archivo PUP original o una carpeta del sistema verificada.

Espera la confirmación de la importación. RecompLauncher importa los archivos seleccionados una sola vez durante la preparación. Pulsa **Play** para abrir Reclassified. Si omitiste el software del sistema, añádelo en Reclassified. Prepara los sombreadores e inicia el juego.

Puedes abrir Reclassified.exe directamente sin instalar RecompLauncher. Si inicias el programa directamente o eliges **Skip Easy Setup**, importa los archivos a mano en la configuración del juego. En Reclassified no tienes que seleccionar la carpeta de instalación de RecompLauncher.

Una vez confirmada la importación, el juego queda guardado en la biblioteca. Ya no necesitas la copia original para jugar. Puedes borrar los archivos de origen o la imagen del juego que estén fuera de la instalación. Guarda una copia de seguridad para reinstalar el juego.

Conserva toda la instalación de Reclassified, incluidos los datos. El inicio directo usa `Data` y el inicio desde [RecompLauncher](https://recomplauncher.com/sdk) usa `recompdata`. Los perfiles no se transfieren automáticamente entre estas carpetas.

La inclusión en el catálogo de [RecompLauncher](https://recomplauncher.com/sdk) está pendiente de confirmación.

El código original de Reclassified y las herramientas de automatización de la documentación se distribuyen bajo [GPL-3.0-only](../../../LICENSE). Los componentes de terceros conservan sus licencias. No se otorgan derechos sobre el juego, el firmware, las ilustraciones ni las marcas.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Temas relacionados del lanzador</strong></summary>

Abre la sección de información del lanzador y elige una categoría o usa los enlaces para leer los mismos temas aquí.

- 📦 **<a href="../../../docs/guide/es.md#03-configuración-e-inicio">03 Configuración e inicio</a>** — <a href="../../../docs/guide/es.md#cómo-se-compilan-los-shaders">Cómo se compilan los shaders</a>
- ⚙️ **<a href="../../../docs/guide/es.md#08-tecnología-y-datos">08 Tecnología y datos</a>** — <a href="../../../docs/guide/es.md#recompilación-estática-paso-a-paso">Recompilación estática paso a paso</a> · <a href="../../../docs/guide/es.md#memoria-llamadas-al-sistema-y-compatibilidad">Memoria, llamadas al sistema y compatibilidad</a> · <a href="../../../docs/guide/es.md#de-la-llamada-de-dibujo-al-fotograma">De la llamada de dibujo al fotograma</a> · <a href="../../../docs/guide/es.md#cómo-funciona-reclassified">Cómo funciona <picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a>

</details>

[Lenguajes y herramientas](#lenguajes-y-herramientas) · [Diagrama de inicio](#diagrama-de-inicio) · [Glosario](#glosario) · [Juego original](#juego-original) · [Créditos y proyectos relacionados](Projects.md#créditos)

<sub>Esta página describe la versión para <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Para conocer las futuras adaptaciones, consulta la [hoja de ruta por plataforma](ROADMAP.md#orden-de-desarrollo-por-plataforma).</sub>

El lanzador detecta la región y la versión de tu copia y selecciona automáticamente el ejecutable de <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> correspondiente, ya compilado. No hace falta compilar el código del juego en tu equipo.

## Lenguajes y herramientas

| Lenguaje o formato | Función |
| --- | --- |
| <picture><img src="../../../docs/marks/chip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C | Código recompilado del juego, entorno de ejecución nativo y renderizado con <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| <picture><img src="../../../docs/marks/cplusplus.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C++ | Comunicación entre el lanzador y el juego, además de la interfaz superpuesta durante la partida. |
| <picture><img src="../../../docs/marks/csharp.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C# · <picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET 8 | Aplicación de <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows e integración con <picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2. |
| <picture><img src="../../../docs/marks/html5.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;HTML · <picture><img src="../../../docs/marks/css3.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;CSS · <picture><img src="../../../docs/marks/javascript.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;JavaScript | Estructura, aspecto y comportamiento de las pantallas del lanzador. |
| <picture><img src="../../../docs/marks/gpu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GLSL | Sombreadores de efectos gráficos que se compilan a SPIR-V al generar la versión. |
| <picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python | Herramientas de recompilación estática y utilidades incluidas para importar archivos y gestionar perfiles. |
| <picture><img src="../../../docs/marks/powershell.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PowerShell | Scripts de compilación y pruebas para el desarrollo. |
| Markdown · YAML | Guías, flujos de trabajo de <picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Actions, formularios de incidencias y plantillas de debate. |

> ℹ️ La sección [Languages](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-repository-languages) refleja los archivos de la rama predeterminada. El código fuente del lanzador, el recompilador y el entorno de ejecución está en src. La compilación completa requiere otras dependencias y archivos locales. El repositorio no incluye el juego, el firmware ni las claves. El código del ZIP adjunto a la versión publicada no se incluye en esos porcentajes.

## Diagrama de inicio

El lanzador selecciona automáticamente el ejecutable ya compilado que corresponde al ID del título y a la versión del juego. El [objetivo para el software del sistema](Installation.md#4-configura-el-software-del-sistema) es admitir la versión 3.74 o posterior. Cada versión requiere verificar el archivo original de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Esta compilación solo acepta el PUP de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony sin modificar de la versión 3.74. El lanzador prepara las canalizaciones gráficas en tu PC.

```mermaid
flowchart TD
    subgraph Dev["Compilación del desarrollador"]
        A["Traducir el código de Vita a C"] --> B["Compilar para Windows x64"]
    end
    subgraph PC["Configuración del jugador"]
        C["Comprobar el juego y el parche"] --> D["Seleccionar el entorno de ejecución correspondiente"]
        D --> E["PS Vita 3.74 · Sony / PUP / 📂"]
        E --> F["Preparar las canalizaciones gráficas"]
        F --> G["Iniciar con un perfil local"]
    end
    B --> C
```

[Consulta tu edición](Setup.md) · [Consultar las etapas en una tabla](#seguir-un-inicio-paso-a-paso) · [Preparación de shaders](#preparación-de-shaders)

## Seguir un inicio paso a paso

**📦 Versión 0.0.1 · <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 · 31 de diciembre de 2026**

<a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 · <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> 3.15.2 · <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06

La versión portátil 0.0.1 usa <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 de la carpeta <code>App/WebView2</code>. Las actualizaciones del entorno de ejecución del sistema no afectan a esta copia. Consulta la licencia de la versión incluida de <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06 en <code>App/Nativ/7zip/License.txt</code>.

La versión portátil incluye <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> y <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. Si la ventana queda en blanco, comprueba que la carpeta <code>App</code> esté presente y vuelve a extraer el archivo en otra carpeta. El juego necesita un controlador compatible con <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> del fabricante de la tarjeta gráfica o del equipo.

📦 [Instalación](Installation.md) · 👤 [Transferir un perfil](Profiles.md) · 🛟 [Ayuda con el inicio](../SUPPORT.md)

| Etapa | Qué ocurre | Qué comprobar |
| --- | --- | --- |
| **Inicio rápido** | El lanzador detecta la región y la versión de tu copia y selecciona automáticamente el ejecutable de <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> correspondiente, ya compilado. No hace falta compilar el código del juego en tu equipo. | [Componentes de la compilación](Projects.md#qué-utiliza-reclassified) |
| Selección de edición | El lanzador selecciona automáticamente el ejecutable ya compilado que corresponde al ID del título y a la versión del juego. | [1.00 · 1.02](Editions.md) |
| Preparación local | Los archivos del juego y el software del sistema se verifican por separado. | [Importación y firmware](Installation.md) |
| Preparación de gráficos | Los ajustes gráficos elegidos determinan qué canalizaciones deben estar listas. | [Caché de shaders](#preparación-de-shaders) |
| Juego | El entorno de ejecución atiende las llamadas del juego y envía las tareas gráficas. | [Tiempos por fotograma y memoria](Performance.md) |

## ¿Qué se compila en mi PC?

Después de cambiar de tarjeta gráfica o actualizar el controlador, comprueba si los sombreadores están listos.

| Pregunta | Respuesta |
| --- | --- |
| ¿Qué es el recompilador estático? | La [herramienta de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) que traduce a C las instrucciones de la CPU de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. |
| ¿Qué es <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified? | El lanzador detecta la región y la versión de tu copia y selecciona automáticamente el ejecutable de <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> correspondiente, ya compilado. No hace falta compilar el código del juego en tu equipo. |
| ¿Puedo compilar el juego a partir de este repositorio? | Para compilar la versión preliminar 0.0.2 también necesitas el ZIP original de Windows de la versión 0.0.1. Contiene los recursos y los ejecutables precompilados. |

<details><summary>🔎 Ejemplo práctico · ¿Qué cambia al instalar una actualización del juego?</summary>

Tomemos como ejemplo una copia <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;estadounidense con el ID del título PCSE00097. El ID del título no cambia al actualizar la versión del juego.

| Tu copia | Qué selecciona el lanzador | Lista de comprobación |
| --- | --- | --- |
| Solo el juego base | El entorno de ejecución de PCSE00097 para la versión 1.00 | [Juego base](Setup.md#pcse00097-100) |
| Juego base con la actualización 1.02 correspondiente | El entorno de ejecución <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;estadounidense para la versión 1.02 | [Juego actualizado](Setup.md#pcse00097-102) |

Espera a que termine la importación. Si el lanzador te lo pide, prepara los sombreadores para tu tarjeta gráfica y selecciona «Jugar».

</details>

## Antes de jugar

1. **Selección de la entrada.** El ID del título y la versión identifican el ejecutable del juego usado para una prueba concreta.
2. **Traducción estática.** La cadena de herramientas traduce a C el código <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM y Thumb antes de ejecutarlo.
3. **Inicio rápido** · Después de cambiar de tarjeta gráfica o actualizar el controlador, comprueba si los sombreadores están listos.

## Durante el juego

[📊 Medir los tiempos por fotograma](Performance.md#elegir-una-prueba) · [💡 Comparar los resultados de iluminación](Performance.md#prueba-de-iluminación-de-la-misión-1) · [🎛️ Ajustar los gráficos](PLAYER.md#gráficos-y-rendimiento)

| Componente | Responsabilidad |
| --- | --- |
| Entorno de ejecución | Proporciona los servicios de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita que solicita el programa traducido |
| Capa de gráficos | Envía el trabajo gráfico de <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita a la GPU del equipo mediante <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU y <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan |
| Lanzador de escritorio | Selecciona un perfil y gestiona la configuración local |
| Menú del juego | Permite acceder a los ajustes durante la partida y los comparte con el lanzador |

Una compilación correcta pone a prueba la traducción y la cadena de herramientas. La verificación del paquete confirma que estén los archivos previstos. Una [prueba de inicio](Editions.md#comprobaciones-de-inicio) comprueba el entorno de ejecución seleccionado, el registro de la sesión y el regreso al lanzador. Una partida en una misión pone a prueba los controles y el renderizado. Cada resultado responde a una pregunta distinta.

## Preparación de shaders

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ traduce los programas <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP compatibles a <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V. Una canalización gráfica combina shaders con el estado de renderizado necesario para una operación de dibujo. El lanzador comprueba las variantes preparadas para el juego y los ajustes de renderizado seleccionados. Un cambio de controlador o caché aún puede ralentizar la primera visita a una escena.

## Datos locales y acceso a la red

| Acción | Flujo de datos |
| --- | --- |
| Buscar en Información o consultar tu perfil | La interfaz de <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 lee contenido local. |
| Jugar sin conexión | El perfil activo almacena los ajustes, las partidas guardadas y los registros locales en el PC. |
| Actualizar el [panel de colaboradores](Projects.md#panel-de-colaboradores) | El lanzador lee un archivo JSON público de <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub sin iniciar sesión. Conserva la última lista válida en el equipo. |
| Descargar software del sistema | La descarga desde <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> requiere conexión a Internet. Puedes comprobar un PUP original o una carpeta 3.74 ya preparada sin conexión. |
| Buscar actualizaciones | Esta compilación lee la versión instalada en el equipo. Si hay un repositorio de actualizaciones configurado, el lanzador puede consultar en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub la última versión pública. El botón de descarga abre la página de la versión en el navegador. |
| Abrir una guía externa | El navegador del sistema se conecta al sitio seleccionado. |
| Exportar un perfil | El lanzador guarda un ZIP sin cifrar en el destino elegido. |

El lanzador consulta la lista al abrir la pantalla de inicio por primera vez, aproximadamente cada hora mientras esté visible y cuando se restablezca la conexión. Si falla una consulta, vuelve a intentarlo al cabo de un minuto. Los siguientes intentos se espacian hasta 15 minutos. Las consultas se suspenden mientras la pantalla de inicio esté oculta.

[<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Lista oficial · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) · El lanzador solo consulta la dirección que ha fijado el desarrollador. Editar una copia local no cambia lo que ven los demás jugadores.

La copia local contiene apodos, [niveles de suscripción](https://boosty.to/vasyanvc) e importes de las [aportaciones puntuales](https://boosty.to/vasyanvc/donate) en rublos. Mientras buscas o escaneas un código QR, el lanzador mantiene visible la lista que estabas leyendo. Cierra el código ampliado y el panel desplegado para ver cualquier actualización pendiente.

La solicitud no incluye tu apodo local, archivos del juego, perfil ni datos de pago. El servidor puede ver la dirección de red y las cabeceras de la solicitud. Una respuesta ausente o no válida no impide jugar.

Los perfiles locales separan los ajustes de cada jugador. Otros usuarios de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows con acceso a los archivos correspondientes podrían leerlos.

## Créditos y alcance

<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified se basa en [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). Consulta [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) y [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) para conocer las tecnologías del sistema anfitrión. Este repositorio de documentación no distribuye entornos de ejecución ni contenido de juegos de terceros.

<details>
<summary>Explorar <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ por tema</summary>

| Pregunta | Documentación de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ |
| --- | --- |
| ¿Cómo se convierte el código de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita en un programa nativo? | [Arquitectura](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| ¿Qué proporciona los servicios que un juego espera de la consola? | [Entorno de ejecución](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| ¿Cómo traduce el compilador los programas gráficos? | [Compilador de shaders](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| ¿Cómo verifica <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ sus resultados? | [Verificación](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

Estas guías siguen la rama principal de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Para consultar las compilaciones y ediciones concretas que se probaron aquí, revisa el [historial de pruebas de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../CHANGELOG.md#resultados-de-las-pruebas).

</details>

## Glosario

| Término | Significado en este proyecto |
| --- | --- |
| AOT | Traducción y compilación del código del juego antes de iniciarlo. |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM y Thumb | Conjuntos de instrucciones que usa el programa original de la CPU. |
| ABI | Convenciones de llamada que determinan cómo reciben argumentos y devuelven resultados las funciones. |
| HLE | Emulación de alto nivel de un servicio del sistema que necesita el programa traducido. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | Interfaz gráfica de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita que se usa para enviar tareas de renderizado. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | Formato de los programas de la GPU de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita que procesa el traductor. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | Representación intermedia de programas de shaders que se usa con <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| ID del juego | Identificador regional como PCSE00097. Se mantiene al aplicar las actualizaciones correspondientes del juego. |
| PKG y PUP | Un paquete del juego o de un parche y una actualización del software del sistema, respectivamente. |

---

[Primeros pasos](../README.md#primeros-pasos) · [Resultados de las pruebas de rendimiento](Performance.md) · [Avisos sobre los componentes](../../../docs/NOTICES.txt)

## Acerca de Reclassified

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ traduce a C las instrucciones <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM y Thumb antes de la ejecución. Un compilador nativo genera después el ejecutable para PC. Al iniciar el juego, <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified selecciona el entorno de ejecución de la edición elegida, comprueba los archivos y carga tu perfil. Puedes jugar en local sin instalar un emulador de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita aparte ni crear una cuenta en línea.

**Qué cambia en PC.** [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) integró el entorno de ejecución con un lanzador de escritorio y una superposición en el juego. Una instalación sirve para varios jugadores, cada uno con sus propias partidas guardadas, controles, HUD e historial de trofeos. Puedes pasar del ratón al mando, mover un elemento del HUD o comparar el tiempo por fotograma antes y después de un cambio gráfico. Al volver al lanzador, puedes consultar el mismo perfil.

<details open><summary><strong>🖥️ De <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita a PC</strong></summary>

#### Qué ha cambiado respecto a la versión de PlayStation Vita

<p><strong>El juego original.</strong> En <picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita juegas con dos palancas, la pantalla táctil y el panel táctil trasero. La versión para PC conserva las misiones y los objetivos de los trofeos originales. El multijugador aún no está disponible. Su lanzamiento está previsto para 2027.</p>

<p><strong>Lanzador.</strong> Crea perfiles con partidas guardadas y ajustes independientes. Busca en la guía, controla la música de fondo y consulta el muro de agradecimientos. El lanzador puede buscar actualizaciones si hay una fuente configurada. Elige entre 27 avatares y consulta tu tiempo de juego. Puedes transferir tu perfil con sus ajustes y tu progreso en un archivo ZIP. El primer perfil ya incluye ajustes de pantalla, gráficos, sonido, controles y HUD.</p>

<p><strong>Configuración del juego.</strong> Importa tus propios archivos, elige la actualización que corresponda a tu edición y selecciona un idioma disponible en esa región. Abre la base de datos para localizar los archivos del juego, las partidas guardadas y los registros.</p>

<p><strong>Shaders.</strong> Prepara los shaders conocidos para tu GPU antes de iniciar el juego. Es posible que el controlador aún tenga que procesar algunos efectos la primera vez que aparezcan.</p>

<p><strong>Audio.</strong> Elige una salida de audio por cable o <picture><img src="../../../docs/marks/bluetooth.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth que <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows reconozca. Prueba los canales y ajusta el retardo del audio. Regula por separado el volumen general y el de los efectos, las voces y la música.</p>

<p><strong>Pantalla.</strong> Elige el monitor, el modo de ventana, la sincronización vertical y el campo de visión. El límite predeterminado en PC es de 60 FPS. Puedes volver al objetivo original de 30 FPS. Se están estudiando límites superiores.</p>

<p><strong>Color.</strong> Compara el mismo fotograma antes y después de la calibración. Ajusta el brillo, el contraste, la gamma, la saturación, la temperatura de color, el matiz, las sombras y las altas luces.</p>

<p><strong>Gráficos.</strong> Elige la GPU y la resolución de renderizado. Ajusta las sombras, el filtrado de texturas, los reflejos especulares, los halos y el efecto bloom. En la versión 1.02 también puedes ajustar el nivel de detalle de las texturas y los modelos.</p>

<p><strong>Calidad de imagen.</strong> Usa <picture><img src="../../../docs/marks/amd.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR para suavizar los bordes o reescalar la imagen sin generar fotogramas intermedios. Desactívalo para ajustar por separado el SMAA y la nitidez CAS.</p>

<p><strong>Supervisión.</strong> Consulta los FPS, el tiempo por fotograma, la carga de la CPU y la reproducción de audio durante la partida. La vista previa del lanzador usa datos de ejemplo.</p>

<p><strong>Controles.</strong> Personaliza el teclado, el ratón y el mando. Sustituye los gestos táctiles por teclas o botones para lanzar granadas o contener la respiración. Las indicaciones se adaptan a tu configuración.</p>

<p><strong>Mandos.</strong> Elige una distribución para el mando o asigna los botones a tu gusto. Activa el cambio automático entre el ratón y el mando. Prueba las palancas y ajusta la zona muerta. Los mandos compatibles permiten apuntar con el giroscopio y ofrecen vibración. La vibración funcionó en los mandos que probó el desarrollador.</p>

<p><strong>HUD y superposición.</strong> Previsualiza la distribución del HUD en cada modo de juego. Mueve los elementos, cambia su tamaño u ocúltalos y guarda tus preajustes. Asigna un atajo para cambiar los ajustes sin pausar la partida. En la versión 1.02, un breve destello rojo confirma que has eliminado a un enemigo. El indicador de postura muestra si estás de pie, agachado o tumbado.</p>

<p><strong>Trofeos.</strong> Filtra los 34 trofeos originales por grado o estado, consulta el progreso cuando esté disponible y abre una guía. Los trofeos obtenidos se guardan en el perfil y no se sincronizan con <picture><img src="../../../docs/marks/playstation.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.</p>

<p><strong>Entrenamiento y trucos.</strong> Omite los vídeos de las operaciones o prueba uno de los ocho modificadores de combate disponibles en la versión 1.02, como la munición infinita. Omitir los vídeos no inicia el entrenamiento. El progreso y los trofeos del entrenamiento no se transfieren al perfil principal.</p>

<p><strong>Qué se guarda.</strong> Al salir normalmente del entrenamiento se conservan los ajustes de carrera automática y subtítulos. Las puntuaciones que modifiques y los trofeos que desbloquees directamente con trucos se guardan en el perfil seleccionado.</p>

#### Antes del primer inicio

<p>Crea un perfil, comprueba el idioma del menú y abre «Preparar juego». Si hay varias ediciones, comprueba que el código de región coincida con el de tu copia antes de elegir el idioma del juego.</p>

<p>Comprueba por separado los archivos del juego y el software del sistema. Si falla una comprobación, selecciona los archivos correctos en la tarjeta correspondiente y repite la comprobación. Después revisa si los shaders están listos.</p>
</details>

## Juego original

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) salió para <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita en 2012. Sus misiones breves se diseñaron para jugar en una consola portátil. Operaciones incluye diez misiones, Contrarreloj ofrece cinco desafíos cronometrados y Enemigos mide cuánto aguantas frente a oleadas sucesivas. El original también tenía modo multijugador.

La versión actual permite jugar en local. [El multijugador está previsto para 2027.](ROADMAP.md#multijugador) Actualmente, el proyecto no se conecta a servidores oficiales del juego, no inicia sesión en ninguna cuenta en línea ni sincroniza trofeos de <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. Consulta los [modos originales](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/) y la [lista de trofeos de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies).

## Guía de consulta del lanzador

<details open><summary><strong>⚙️ De las instrucciones de <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM a un fotograma renderizado</strong></summary>

#### Recompilación estática paso a paso

<p>El análisis identifica los límites de las funciones y los saltos entre ellas. El procesador de PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita admite dos codificaciones de instrucciones, <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> y Thumb. Para interpretar cada instrucción hay que conocer su dirección y el modo de ejecución.</p>

<p>El código C generado reproduce el funcionamiento de los registros, los indicadores y los saltos. Por ejemplo, un salto condicional puede depender de los valores que la operación anterior haya asignado a los indicadores de estado. La traducción conserva esa relación. No recupera los comentarios ni los nombres originales de las variables.</p>

<p>Antes de ejecutar el juego, un compilador para PC convierte el código C y el entorno de ejecución en un programa para x64. Por eso se habla de recompilación estática. No es necesario traducir de nuevo todas las funciones cada vez que se inicia el juego. La preparación de shaders de la GPU es un proceso independiente.</p>

#### Memoria, llamadas al sistema y compatibilidad

<p>El entorno de ejecución asocia cada dirección de memoria del juego en PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita con una zona de memoria del PC. Al llamar a una función, sigue las reglas que indican dónde se encuentran los argumentos y dónde se escribe el resultado. Estas reglas forman parte de la interfaz binaria de aplicación (ABI).</p>

<p>Los módulos traducidos atienden algunas llamadas. Para otras, el entorno de ejecución reproduce la función del sistema mediante emulación de alto nivel (HLE). Por ejemplo, al leer un archivo, el juego espera recibir los datos y el código de resultado en un formato determinado.</p>

<p>Este método combina código compilado de antemano con la emulación de determinados servicios. Las funciones y sus vínculos están diseñados para un solo juego. En otro ejecutable pueden cambiar las direcciones, los saltos y las importaciones.</p>

#### De la llamada de dibujo al fotograma

<p>La lógica del juego determina qué mostrar y envía comandos <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM. La capa gráfica procesa esos comandos y prepara los recursos para la GPU. Los shaders realizan cálculos como la transformación de los vértices y la determinación del color de los píxeles.</p>

<p>La caché permite reutilizar los resultados preparados. Comprueba su estado en el lanzador tras cambiar la GPU o su controlador. Volver a preparar los shaders no implica que hayas perdido las partidas guardadas.</p>
</details>

<details open><summary><strong>🎨 Traducción de <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM, preparación de shaders y caché</strong></summary>

#### Ingeniería inversa y recompilación estática

<p>La ingeniería inversa estudia cómo interactúa un programa con su entorno de ejecución. Por ejemplo, la compatibilidad con un mando depende de cuándo lee el juego las entradas, del orden de los estados de los botones y del intervalo de valores de los ejes.</p>

<p>La descompilación expresa las instrucciones de máquina en un lenguaje de nivel superior. Pueden perderse los nombres, los comentarios y la estructura original del proyecto. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified no requiere los archivos originales del código fuente del desarrollador, ni los modifica ni los distribuye.</p>

<p><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified traduce las instrucciones <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> a C y las compila para x64 antes de la ejecución. El código resultante implementa la lógica del juego. Los derechos de reproducción, adaptación y distribución deben evaluarse por separado, incluso si el paquete no incluye el proyecto original con su código fuente.</p>

<p>Un emulador de consola de uso general está diseñado para ejecutar varios programas. Este entorno de ejecución reproduce determinados servicios del sistema para un solo juego. El lanzador comprueba las ediciones compatibles, prepara los archivos locales y transmite los ajustes del perfil. Cambiar el nombre de la carpeta de otro juego no lo hace compatible.</p>

#### Cómo funciona

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a><strong>.</strong> <a href="https://github.com/TheLostPantheon"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon</a> y los colaboradores de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ desarrollaron el recompilador estático y el entorno de ejecución.</p>

<p><strong>Recompilación.</strong> Al generar la aplicación, el recompilador traduce las instrucciones <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> a código fuente en C. Un compilador lo convierte en un ejecutable para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. La traducción no se repite en cada inicio.</p>

<p><strong>Preparación local.</strong> El lanzador comprueba y extrae los datos seleccionados, prepara la biblioteca y aplica el perfil activo. Crea archivos de trabajo, ajustes de configuración y cachés. Los niveles, las texturas y el sonido siguen dependiendo de los datos de tu copia del juego.</p>

<p><strong>Durante la ejecución.</strong> El entorno de ejecución gestiona las llamadas al sistema, la entrada y el sonido. La versión para PC utiliza <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> y la API gráfica <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Preparar los shaders reduce el trabajo durante el renderizado. El rendimiento depende de la GPU, del controlador y de la resolución.</p>

#### Shaders, caché y preparación para el inicio

<p><strong>Propósito.</strong> Los shaders indican a la GPU cómo generar la imagen. Preparar las variantes conocidas de antemano reduce el trabajo necesario cuando una escena aparece por primera vez. Esta tarea es independiente de la traducción de instrucciones de la CPU.</p>

<p><strong>Comprobación de la preparación.</strong> Tras verificar el juego y el software del sistema, inicia la compilación de shaders. El lanzador comprueba el resultado y guarda un registro local al finalizar. Espera a que se active «Jugar». Si el proceso se interrumpe, puede que tengas que repetirlo.</p>

<p><strong>Demoras en el primer inicio.</strong> Incluso después de preparar los shaders, es posible que el controlador gráfico tenga que procesar algunas escenas la primera vez que se muestran, sobre todo después de una actualización o de restablecer la caché.</p>

#### Cómo se compilan los shaders

<p><strong>Programas para la GPU.</strong> Para los programas <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP compatibles, <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> traduce las instrucciones gráficas a <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a>. En <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, el motor de renderizado <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan®</a> acepta esta representación intermedia. Los programas de procesamiento de imágenes integrados y los shaders derivados de los recursos del juego tienen orígenes distintos.</p>

<p><strong>Preparación de las canalizaciones gráficas.</strong> Para dibujar un objeto se necesitan shaders y un estado de renderizado compatible. Juntos forman una canalización gráfica. El lanzador prepara de antemano las combinaciones conocidas. Al volver a iniciar el juego, el controlador puede reutilizar parte del trabajo de compilación anterior.</p>

<p><strong>Qué significa «Shaders listos».</strong> La comprobación compara los módulos conocidos con los compilados correctamente y contabiliza por separado las variantes omitidas a la escala seleccionada. Verifica si se han preparado todas las canalizaciones gráficas, si hay errores y qué consta en el registro local warm.txt. El estado de preparación refleja el resultado de esta comprobación para una configuración concreta.</p>

<p>Cuándo repetir la preparación. El registro de preparación guarda información sobre los ejecutables, la lista de shaders y la escala de renderizado. Algunas entradas locales incluyen rutas, tamaños y fechas de modificación de archivos. Los controladores pueden eliminar entradas de la caché. Prepara los shaders en el PC de destino en lugar de copiar el registro de preparación. Si aparece un aviso de versión, abre Gráficos y selecciona <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 o 2.3.4, aunque el efecto esté desactivado. Guarda los cambios y vuelve a comprobar el estado de preparación.</p>
</details>

<details open><summary><strong>🧰 Herramientas de compilación, tipos de letra y versiones de componentes</strong></summary>

#### Procedencia del código y herramientas de desarrollo

<p>Compilación para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Los scripts de <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> y <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> coordinan la preparación y la compilación. <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> y <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> de <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> compilan el código nativo. La aplicación en <a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a> usa <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET 8</a> y <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> muestra la interfaz local creada con <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> y <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a>.</p>

<p>Gráficos y contenido multimedia. El proyecto usa <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> y <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> se basa en código de shaders y tablas de consulta publicados. <a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> usa información de fotogramas anteriores. La versión actual admite FSR 3.1.6 y 2.3.4 sin generar fotogramas. El inventario de <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> también enumera la decodificación multimedia de <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a>, <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> y coeficientes <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE‑VAG</a> de <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream. El contenido real del paquete depende de la plataforma y la compilación.</p>

<p><strong>Fuentes y avisos.</strong> El archivo <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md"><code>THIRD_PARTY.md</code></a> del proyecto de origen recoge las contribuciones derivadas de <a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>, la base de datos de identificadores de <a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> y las bibliotecas auxiliares. <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL usa la licencia <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> y <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9, la licencia <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>. Consulta la versión, las condiciones y el texto de los avisos aplicables a cada componente.</p>

#### Tipografía del lanzador, del HUD y de los botones

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> La interfaz principal usa la fuente variable <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest integrada en el lanzador. Algunas interfaces superpuestas usan la misma familia tipográfica. Para las etiquetas de las teclas se preparó un conjunto de glifos a partir de <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>Fuentes del sistema.</strong> Los identificadores de edición y algunos valores numéricos usan fuentes monoespaciadas, como <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a> si está disponible. La interfaz puede recurrir a <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> o a una fuente genérica sin remates. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows puede aportar los glifos que falten. Usar una fuente instalada no da derecho a redistribuir su archivo.</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> y <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>. El árbol de código fuente incluye <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed con caracteres latinos y cirílicos para la interfaz nativa, y <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit entre los recursos de marca. Su presencia no implica que se usen en todas las vistas. © 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Ambas fuentes se distribuyen bajo la <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Interfaz del juego original.</strong> Para algunas muestras del HUD, la herramienta de compilación lee los contornos y los anchos de avance de los glifos del recurso fonts.gfx del juego, con el nombre interno <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed. Esta fuente no está cubierta por las licencias abiertas de las tipografías del lanzador. El uso y la publicación de esas muestras requieren una revisión independiente.</p>

#### Versiones y condiciones de uso de los componentes

<p><strong>Herramientas de compilación.</strong> El conjunto de herramientas <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> incluye <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a>/Clang, <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> y <a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. Aquí figuran los avisos de sus paquetes de desarrollo, incluida la licencia <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> con las excepciones de <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM. Para ejecutar la aplicación compilada no hace falta instalar estas herramientas por separado.</p>

<p>Interfaz de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. La compilación x64 usa <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft <picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> 8.0.34 y <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26. El SDK conecta el programa anfitrión con la interfaz. <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> se actualiza por separado y su versión instalada puede ser distinta. Consulta los <a href="Notices.md">avisos sobre los componentes</a> para ver las versiones y los textos de las licencias.</p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. Este aviso se refiere a la herramienta de compresión externa <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip 26.05. La mayor parte del código se distribuye bajo la <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a> y algunas partes bajo la licencia <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. Ciertas partes del código están sujetas a la restricción de <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;unRAR, que limita, entre otras cosas, el desarrollo de un compresor compatible con <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Si tienes instalada otra versión, consulta su archivo License.txt.</p>

<p><strong>Imágenes, compresión y audio.</strong> El árbol de código fuente incluye <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> y <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write para leer y escribir imágenes, con la opción de usar la licencia <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> o la alternativa de dominio público. El aviso de <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 recoge las condiciones de Jean-loup Gailly y Mark Adler. Los coeficientes <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> de <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream se usan bajo la licencia <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>.</p>
</details>

---

<sub>[↑ Volver a la documentación de referencia del proyecto](README.md#documentación-de-referencia-del-proyecto) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
