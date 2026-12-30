# 🧭 Guías de Reclassified

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) › Guías</sub>

[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../../ru/docs/README.md) · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/README.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/README.md) · [<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../../fr/docs/README.md) · **[<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español&nbsp;✓](README.md)** · [<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../../it/docs/README.md) · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/README.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/README.md)

> [!NOTE]
> **No hay ninguna versión pública disponible.** El ZIP contiene documentación y recursos del proyecto. Estas instrucciones se refieren a la versión interna para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. [Descargas y archivos ZIP](../SUPPORT.md#preguntas-frecuentes)

| ¿Por dónde empiezas? | Siguiente paso |
| --- | --- |
| 🗺️ Quiero saber cuándo puedo jugar | [Estado de las plataformas](Installation.md#plataformas) · [Orden de las adaptaciones](ROADMAP.md#orden-de-desarrollo-por-plataforma) · [Historial de pruebas](../CHANGELOG.md) |
| 🎮 Tengo acceso a la versión para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows | [Comprobar los requisitos](Installation.md#requisitos) · [Identificar tu edición](Editions.md#buscar-un-idioma-del-juego) · [Abrir tu lista de comprobación](Setup.md#elige-tu-copia) |
| 🐞 Me encontré con un problema | [Encontrar el síntoma](../SUPPORT.md#soluciones-por-síntoma) · [Revisa los informes existentes](Reports.md#buscar-un-informe-existente) · [Elegir un formulario](../SUPPORT.md#elegir-un-formulario-de-incidencias) |

[📖 Ayuda del lanzador](Information.md) · [🎮 Instalación](#primer-inicio) · [🎛️ Jugar](#ajustes-del-jugador) · [🛟 Ayuda](#solución-de-problemas) · [📊 Pruebas](#pruebas) · [🧩 Proyecto](#documentación-de-referencia-del-proyecto)

## Primer inicio

| Tengo… | Primeros pasos | Qué consultar después |
| --- | --- | --- |
| **Una copia de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita** | [Requisitos](Installation.md#requisitos) · [Buscar el ID del título](Installation.md#1-identifica-tu-copia) | [Idiomas del juego](Editions.md#buscar-un-idioma-del-juego) |
| **Una carpeta, un PKG o un archivo comprimido** | [Elegir un método de importación](Setup.md#métodos-de-importación) | [Lista de comprobación por edición y versión](Setup.md#elige-tu-copia) |
| **Un archivo de actualización** | [¿Parche del juego o software del sistema?](Installation.md#actualizaciones) | [Verificar el PUP oficial](Installation.md#4-configura-el-software-del-sistema) |
| **Un perfil existente** | [Transferir el perfil a otro PC](Profiles.md#transferir-el-perfil-a-otro-pc) | [Comparar los archivos ZIP](Profiles.md#comprobar-el-zip-antes-de-importarlo) · [Verificar el progreso](Profiles.md#verificar-la-transferencia) |

<sub>¿Vas a trabajar sin conexión? [Prepara una lista de comprobación personal](Setup.md#crear-una-única-lista-de-comprobación) mientras tengas conexión. El flujo de trabajo usa tus selecciones y nunca necesita los archivos del juego.</sub>

## Ajustes del jugador

**Encontrar un control** · [Busca en el índice de ajustes](Settings.csv) o abre la [guía del jugador](PLAYER.md). [Busca en el lanzador](PLAYER.md#buscar-en-la-guía-del-lanzador) para consultar la ayuda en el idioma seleccionado.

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

[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../../ru/docs/README.md) · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/README.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/README.md) · [<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../../fr/docs/README.md) · **[<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español&nbsp;✓](README.md)** · [<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../../it/docs/README.md) · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/README.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/README.md)
