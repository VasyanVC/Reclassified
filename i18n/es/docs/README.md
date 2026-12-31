# 🧭 Guías de Reclassified

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Selecciona un idioma</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/README.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/README.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/README.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/README.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="README.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/README.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/README.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/README.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › 🧭&nbsp;Guías</sub></p>

**La versión 0.0.2 está en desarrollo. La última versión disponible para Windows x64 es la 0.0.1.**<br>
🛠️ [Código fuente y compilación](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Archivos y pasos de compilación</summary>

El código fuente del lanzador, el recompilador y el entorno de ejecución está en src. La compilación completa requiere otras dependencias y archivos locales. El repositorio no incluye el juego, el firmware ni las claves.

Para compilar la versión preliminar 0.0.2 también necesitas el ZIP original de Windows de la versión 0.0.1. Contiene los recursos y los ejecutables precompilados.

En [RecompLauncher](https://recomplauncher.com/sdk), abre **Easy Setup** para Reclassified 0.0.2 y selecciona la carpeta del juego base. También puedes indicar una carpeta aparte con la actualización 1.02 de la misma región y el software oficial del sistema PS Vita 3.74, ya sea un archivo PUP original o una carpeta del sistema verificada.

Espera la confirmación de la importación. RecompLauncher importa los archivos seleccionados una sola vez durante la preparación. Pulsa **Play** para abrir Reclassified. Si omitiste el software del sistema, añádelo en Reclassified. Prepara los sombreadores e inicia el juego.

Puedes abrir Reclassified.exe directamente sin instalar RecompLauncher. Si inicias el programa directamente o eliges **Skip Easy Setup**, importa los archivos a mano en la configuración del juego. En Reclassified no tienes que seleccionar la carpeta de instalación de RecompLauncher.

Una vez confirmada la importación, el juego queda guardado en la biblioteca. Ya no necesitas la copia original para jugar. Puedes borrar los archivos de origen o la imagen del juego que estén fuera de la instalación. Guarda una copia de seguridad para reinstalar el juego.

Conserva toda la instalación de Reclassified, incluidos los datos. El inicio directo usa `Data` y el inicio desde [RecompLauncher](https://recomplauncher.com/sdk) usa `recompdata`. Los perfiles no se transfieren automáticamente entre estas carpetas.

La inclusión en el catálogo de [RecompLauncher](https://recomplauncher.com/sdk) está pendiente de confirmación.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

> [!NOTE]
> **<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1, la primera versión para <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64, se publicó el 31 de diciembre de 2026.** Puedes crear un perfil sin el juego. Para jugar, prepara tu copia del juego, el software del sistema y los sombreadores. · [Versiones](https://github.com/VasyanVC/Reclassified/releases) · [Primeros pasos](Installation.md)<br>El archivo del repositorio contiene el código fuente y la documentación. Descarga el lanzador listo para usar desde [Releases](https://github.com/VasyanVC/Reclassified/releases).

| ¿Por dónde empiezas? | Siguiente paso |
| --- | --- |
| 🗺️ Quiero saber cuándo puedo jugar | [Estado de las plataformas](Installation.md#plataformas) · [Orden de las adaptaciones](ROADMAP.md#orden-de-desarrollo-por-plataforma) · [Historial de pruebas](../CHANGELOG.md) |
| 🎮 <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 | [Comprobar los requisitos](Installation.md#requisitos) · [Identificar tu edición](Editions.md#buscar-un-idioma-del-juego) · [Abrir tu lista de comprobación](Setup.md#elige-tu-copia) |
| 🐞 Me encontré con un problema | [Encontrar el síntoma](../SUPPORT.md#soluciones-por-síntoma) · [Revisa los informes existentes](Reports.md#buscar-un-informe-existente) · [Elegir un formulario](../SUPPORT.md#elegir-un-formulario-de-incidencias) |

[📖 Ayuda del lanzador](Information.md) · [🎮 Instalación](#primer-inicio) · [🎛️ Jugar](#ajustes-del-jugador) · [🛟 Ayuda](#solución-de-problemas) · [📊 Pruebas](#pruebas) · [🧩 Proyecto](#documentación-de-referencia-del-proyecto)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Temas relacionados del lanzador</strong></summary>

Abre la sección de información del lanzador y elige una categoría o usa los enlaces para leer los mismos temas aquí.

| Sección del lanzador | Guías prácticas |
| --- | --- |
| 🚀 <a href="../../../docs/guide/es.md#01-resumen-y-primeros-pasos">01 Resumen y primeros pasos</a> | <a href="Installation.md">De tu copia de <picture><img src="../../../docs/marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita al primer inicio</a> · <a href="../SUPPORT.md">Ayuda</a> |
| 🖥️ <a href="../../../docs/guide/es.md#02-compatibilidad-y-rendimiento">02 Compatibilidad y rendimiento</a> | <a href="Performance.md">Rendimiento y uso de recursos</a> · <a href="ROADMAP.md">Hoja de ruta del desarrollo</a> |
| 📦 <a href="../../../docs/guide/es.md#03-configuración-e-inicio">03 Configuración e inicio</a> | <a href="Editions.md">Guía de ediciones</a> · <a href="Setup.md">Primer inicio por edición</a> |
| 🎮 <a href="../../../docs/guide/es.md#04-ajustes-del-juego-en-pc">04 Ajustes del juego en PC</a> | <a href="PLAYER.md">Guía del jugador</a> · <a href="Comparison.md">Pruebas de rendimiento y regresión</a> |
| 🎛️ <a href="../../../docs/guide/es.md#05-interfaz-y-ajustes-en-el-juego">05 Interfaz y ajustes en el juego</a> | <a href="PLAYER.md">Guía del jugador</a> · <a href="../SUPPORT.md">Ayuda</a> |
| 👤 <a href="../../../docs/guide/es.md#06-perfil-y-progreso">06 Perfil y progreso</a> | <a href="Profiles.md">Perfiles, partidas guardadas y trofeos</a> · <a href="Reports.md">Informar de un problema</a> |
| 🛠️ <a href="../../../docs/guide/es.md#07-mi-trabajo-en-el-proyecto">07 Mi trabajo en el proyecto</a> | <a href="Projects.md">Guía del proyecto</a> · <a href="AI.md">Uso de IA</a> |
| ⚙️ <a href="../../../docs/guide/es.md#08-tecnología-y-datos">08 Tecnología y datos</a> | <a href="TECHNOLOGY.md">De <picture><img src="../../../docs/marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita a <picture><img src="../../../docs/windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> · <a href="../SECURITY.md">Política de seguridad</a> |
| ⚖️ <a href="../../../docs/guide/es.md#09-derechos-y-condiciones">09 Derechos y condiciones</a> | <a href="Rights.md">Derechos y distribución</a> · <a href="../CONTRIBUTING.md">Comentarios sobre la documentación</a> |
| 📜 <a href="../../../docs/guide/es.md#10-textos-y-avisos-de-licencia">10 Textos y avisos de licencia</a> | <a href="Notices.md">Avisos sobre los componentes</a> · <a href="Rights.md">Derechos y distribución</a> |

</details>

## Primer inicio

**Versión portátil 0.0.1** · Extrae todo el archivo en una carpeta con permisos de escritura. Abre <code>Reclassified.exe</code> junto a la carpeta <code>App</code>. El ZIP del código fuente de <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> no incluye el lanzador.

📦 [Instalación](Installation.md) · 👤 [Transferir un perfil](Profiles.md) · 🛟 [Ayuda con el inicio](../SUPPORT.md) · [Requisitos](Installation.md#requisitos) · [¿No puedes jugar?](../SUPPORT.md#por-qué-está-bloqueado-el-botón-jugar)

| Tengo… | Primeros pasos | Qué consultar después |
| --- | --- | --- |
| **Una copia de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita** | [Requisitos](Installation.md#requisitos) · [Buscar el ID del título](Installation.md#1-identifica-tu-copia) | [Idiomas del juego](Editions.md#buscar-un-idioma-del-juego) |
| **Una carpeta, un PKG o un archivo comprimido** | [Elegir un método de importación](Setup.md#métodos-de-importación) | [Lista de comprobación por edición y versión](Setup.md#elige-tu-copia) |
| **Un archivo de actualización** | [¿Parche del juego o software del sistema?](Installation.md#actualizaciones) | [Software del sistema](Installation.md#4-configura-el-software-del-sistema) |
| **Un perfil existente** | [Transferir el perfil a otro PC](Profiles.md#transferir-el-perfil-a-otro-pc) | [Comparar los archivos ZIP](Profiles.md#comprobar-el-zip-antes-de-importarlo) · [Verificar el progreso](Profiles.md#verificar-la-transferencia) |

<sub>¿Vas a trabajar sin conexión? [Prepara una lista de comprobación personal](Setup.md#crear-una-única-lista-de-comprobación) mientras tengas conexión. El flujo de trabajo usa tus selecciones y nunca necesita los archivos del juego.</sub>

## Ajustes del jugador

**Encontrar un control** · [Busca en el índice de ajustes](Settings.csv) o abre la [guía del jugador](PLAYER.md). [Busca en el lanzador](PLAYER.md#buscar-en-la-guía-del-lanzador) para consultar la ayuda en el idioma seleccionado.

🔎 [Buscar en el lanzador](PLAYER.md#buscar-en-la-guía-del-lanzador) · [Pantalla](PLAYER.md#pantalla-frecuencia-de-fotogramas-y-campo-de-visión) · [Sonido](PLAYER.md#audio-muestras-y-sincronización) · [Controles](PLAYER.md#controles)

| Área | Ajustar | Si algo se ve mal |
| --- | --- | --- |
| 🎮 Entrada | [Controles](PLAYER.md#controles) · [Atajo de la superposición](PLAYER.md#superposición-durante-la-partida) | [Entradas duplicadas o símbolos incorrectos](../SUPPORT.md#entradas-duplicadas-y-cambios-en-las-indicaciones-en-pantalla) |
| 🖥️ Imagen | [Gráficos](PLAYER.md#gráficos-y-rendimiento) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](PLAYER.md#amd-fsr) · [Editor del HUD](PLAYER.md#editor-del-hud) | [Imagen borrosa o bordes recortados](../SUPPORT.md#comprobaciones-visuales) |
| 🔊 Sonido | [Volumen](PLAYER.md#sonido-y-sincronización) · [Música del menú](PLAYER.md#música-del-menú) · [Corrección del retardo](PLAYER.md#corrección-del-retardo-de-audio) | [Diálogos, vídeos y cortes de sonido](../SUPPORT.md#sonido-y-vídeos) |
| 🏆 Progreso | [Trofeos locales](Profiles.md#trofeos-locales) · [Estadísticas](PLAYER.md#por-qué-faltan-estadísticas) | [Progreso perdido](Profiles.md#progreso-perdido) |

## Solución de problemas

> [!IMPORTANT]
> **¿Falta una partida guardada?** Conserva intacta la última copia de seguridad que funcione. [Comprueba el jugador y la edición](Profiles.md#progreso-perdido) antes de importar, restablecer o empezar una partida nueva.

- **El botón Jugar está bloqueado** → [Comprueba los dos pasos de preparación](../SUPPORT.md#por-qué-está-bloqueado-el-botón-jugar).
- **¿Lanzador en blanco o pantalla negra?** → [Elige la última ventana que viste](../SUPPORT.md#problemas-de-inicio-y-pantallas-negras).
- **Algo salió mal** → [Elige un síntoma](../SUPPORT.md#soluciones-por-síntoma) · [Limitaciones conocidas](Feedback.md#límites-conocidos-y-pruebas-pendientes) · [Buscar un informe existente](Reports.md#buscar-un-informe-existente).
- **¿Ya puedes informar del problema?** → [Elegir un formulario de incidencias](../SUPPORT.md#elegir-un-formulario-de-incidencias) · [Comprobar una corrección](Reports.md#verificar-una-corrección-anunciada).
- **¿Tienes una pregunta o una idea?** → [Elige un debate](Community.md#elegir-un-canal) · [Sugerir un cambio](Feedback.md#proponer-una-mejora).

## Pruebas

*Las comprobaciones de paquetes, las [pruebas de inicio](Editions.md#comprobaciones-de-inicio), las muestras breves de misiones y las partidas completas responden a preguntas distintas.*

| Pregunta | Pruebas | Pruébalo tú mismo |
| --- | --- | --- |
| **¿Qué ediciones se comprobaron?** | [Registros de compatibilidad](Compatibility.csv) · [Cómo leerlos](Editions.md#cómo-leer-los-resultados) | [Compartir un resultado de prueba](Community.md#compartir-un-resultado-de-compatibilidad) |
| **¿Qué rendimiento se obtuvo?** | [Resultados de las pruebas por escenario](Performance.md#elegir-una-prueba) · [Datos de fotogramas](Campaign.csv) · [Gráfico de tiempos por fotograma](Campaign.svg) | [Comparar dos pruebas en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Comparison.md#calcular-en-github) |
| **¿Qué cambió?** | [Historial de pruebas](../CHANGELOG.md) · [Cambios pendientes de verificación](Feedback.md#mejoras-recientes-que-conviene-comprobar) | [Comprobar si hay una regresión](Comparison.md#cuando-una-versión-presenta-una-regresión) |

## Documentación de referencia del proyecto

- **Desarrollo** · [Hoja de ruta](ROADMAP.md) · [Cómo contribuir](../CONTRIBUTING.md) · [Política de seguridad](../SECURITY.md)
- **Tecnología** · [Diagrama de inicio](TECHNOLOGY.md#diagrama-de-inicio) · [Entorno de ejecución y gráficos](TECHNOLOGY.md#durante-el-juego) · [Glosario](TECHNOLOGY.md#glosario)
- **Personas y herramientas** · [Desarrollador](Projects.md#desarrollador) · [Créditos](Projects.md#créditos) · [Panel de colaboradores](Projects.md#panel-de-colaboradores) · [Proyectos relacionados](Projects.md#cómo-abordan-el-problema-otros-proyectos) · [Uso de IA](AI.md)
- **Distribución** · [Derechos y licencias](Rights.md) · [Avisos sobre los componentes](Notices.md) · [Datos locales y acceso a la red](TECHNOLOGY.md#datos-locales-y-acceso-a-la-red)
- **Privacidad y actualizaciones** · [Cuentas y datos locales](../SUPPORT.md#cuentas-privacidad-y-datos-locales) · [Solicitudes externas](../SUPPORT.md#actualizaciones-descargas-y-sitios-externos) · [Verificar un archivo](../SUPPORT.md#certificados-firmas-digitales-y-verificación-de-archivos)

<sub>[↑ Volver al primer inicio](#primer-inicio) · [Avisar de un error en la documentación](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · [Resumen del repositorio](../README.md#primeros-pasos)</sub>
