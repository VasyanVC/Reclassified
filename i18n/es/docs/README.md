# 🧭 Guías de Reclassified

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) › Guías</sub>

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/README.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/README.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/README.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/README.md) **[<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](README.md)** [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/README.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/README.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/README.md)

> [!NOTE]
> **No hay versión pública disponible.** El ZIP contiene documentación y recursos del proyecto. Estas instrucciones cubren la versión interna <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. [Descargas y archivos ZIP](../SUPPORT.md#preguntas-frecuentes)

| ¿A dónde empiezas? | Siguiente paso |
| --- | --- |
| 🗺️ Quiero saber cuándo puedo jugar | [Situación de la plataforma](Installation.md#plataformas) · [Secuencia de puerto](ROADMAP.md#orden-de-desarrollo-por-plataforma) · [Historial de pruebas](../CHANGELOG.md) |
| 🎮 Tengo acceso a la versión <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows | [Compruebe los requisitos](Installation.md#requisitos) · [Identifique su edición](Editions.md#buscar-un-idioma-del-juego) · [Abra su lista de verificación](Setup.md#elige-tu-copia) |
| 🐞 Me encontré con un problema | [Encontrar el síntoma](../SUPPORT.md#soluciones-por-síntoma) · [Revisar los informes existentes](Reports.md#buscar-un-informe-existente) · [Elegir un formulario](../SUPPORT.md#elegir-un-formulario-de-incidencias) |

[📖 Ayuda del lanzador](Information.md) · [🎮 Instalación](#primer-inicio) · [🎛️ Jugar](#ajustes-del-jugador) · [🛟 Ayuda](#solución-de-problemas) · [📊 Pruebas](#pruebas) · [🧩 Proyecto](#documentación-de-referencia-del-proyecto)

## Primer inicio

| Tengo... | Primeros pasos | Entonces compruébalo. |
| --- | --- | --- |
| **Una copia <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita** | [Requisitos](Installation.md#requisitos) · [Encuentra tu ID del título](Installation.md#1-identifica-tu-copia) | [Idiomas del juego](Editions.md#buscar-un-idioma-del-juego) |
| **Una carpeta, PKG o archivo** | [Elegir un método de importación](Setup.md#métodos-de-importación) | [Lista de verificación por edición y versión](Setup.md#elige-tu-copia) |
| **Un archivo de actualización** | [¿Paquete de juego o software del sistema?](Installation.md#actualizaciones) | [Verificar el PUP oficial](Installation.md#4-configura-el-software-del-sistema) |
| **Un perfil existente** | [Transferir el perfil a otro PC](Profiles.md#transferir-el-perfil-a-otro-pc) | [Compare los archivos ZIP](Profiles.md#comprobar-el-zip-antes-de-importarlo) · [Verificar el progreso](Profiles.md#verificar-la-transferencia) |

<sub>¿Trabajando fuera de línea? [Prepare una lista de verificación personal](Setup.md#crear-una-única-lista-de-comprobación) mientras esté conectada. El flujo de trabajo utiliza tus selecciones y nunca necesita tus archivos de juego.</sub>

## Ajustes del jugador

**Encontrar un control** · Busque el índice de configuración o abra la guía del reproductor. Busque en el programa del lanzador para obtener ayuda en su idioma seleccionado. · [Buscar el índice de configuración](Settings.csv) · [guía de jugador](PLAYER.md) · [Búsqueda dentro del lanzador](PLAYER.md#buscar-en-la-guía-del-lanzador)

| Zona | Ajuste | Si algo se ve mal |
| --- | --- | --- |
| 🎮 Input | [Controles](PLAYER.md#controles) · [Atajo de la superposición](PLAYER.md#superposición-durante-la-partida) | [Entradas dobles o símbolos incorrectos](../SUPPORT.md#entradas-duplicadas-y-cambios-en-las-indicaciones-en-pantalla) |
| 🖥️ Imagen | [Gráficos](PLAYER.md#gráficos-y-rendimiento) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](PLAYER.md#amd-fsr) · [Editor HUD](PLAYER.md#editor-hud) | [Borde o bordes cortados](../SUPPORT.md#comprobaciones-visuales) |
| 🔊 Sonido | [Volumen](PLAYER.md#sonido-y-sincronización) · [Música del menú](PLAYER.md#música-del-menú) · [Corrección de demoras](PLAYER.md#corrección-del-retardo-de-audio) | [Diálogos, vídeos y cortes de sonido](../SUPPORT.md#sonido-y-vídeos) |
| 🏆 Progresos | [Trofeos locales](Profiles.md#trofeos-locales) · [Estadísticas](PLAYER.md#por-qué-faltan-estadísticas) | [Progreso perdido](Profiles.md#progreso-perdido) |

## Solución de problemas

> [!IMPORTANT]
> **¿Perdiendo un guardado?** Mantenga intacta la última copia de seguridad de trabajo. Revise el jugador y la edición antes de importar, restablecer o comenzar un nuevo juego. · [Compruebe el jugador y la edición](Profiles.md#progreso-perdido)

- Juega está bloqueado → Revisa los dos pasos de preparación. · [Compruebe los dos pasos de preparación](../SUPPORT.md#por-qué-está-bloqueado-el-botón-jugar)
- ¿Blanco lanzador o pantalla negra? → [Elige la última ventana que viste](../SUPPORT.md#problemas-de-inicio-y-pantallas-negras).
- Algo salió mal → Elige un síntoma · [Elija un síntoma](../SUPPORT.md#soluciones-por-síntoma) · [Limitaciones conocidas](Feedback.md#límites-conocidos-y-pruebas-pendientes) · Encuentre un informe existente. · [Buscar un informe existente](Reports.md#buscar-un-informe-existente)
- ¿Listo para informarlo? → Elija un formulario de incidencias · [Elegir un formulario de incidencias](../SUPPORT.md#elegir-un-formulario-de-incidencias) · Sigue una solución. · [Seguimiento de una solución](Reports.md#verificar-una-corrección-anunciada)
- **¿Tiene alguna pregunta o idea?** → Elige una discusión · [Elija una discusión](Community.md#elegir-un-canal) · [Sugerir un cambio](Feedback.md#proponer-una-mejora).

## Pruebas

*Comprobaciones de paquetes, [pruebas de lanzamiento](Editions.md#comprobaciones-de-inicio), muestras de misión cortas y medios de juego completos responden a diferentes preguntas.*

| Pregunta | Pruebas | Pruébalo tú mismo. |
| --- | --- | --- |
| **¿Qué ediciones fueron comprobadas?** | [Registros de compatibilidad](Compatibility.csv) · [Cómo leerlos](Editions.md#cómo-leer-los-resultados) | [Compartir un resultado de prueba](Community.md#compartir-un-resultado-de-compatibilidad) |
| **¿Qué tan rápido corrió?** | [Resultados de prueba por escenario](Performance.md#elegir-una-prueba) · [Datos del fotograma](Campaign.csv) · [Gráfico de tiempo-frame](Campaign.svg) | [Compare dos pruebas en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Comparison.md#calcular-en-github) |
| **¿Qué cambió?** | [Historial de pruebas](../CHANGELOG.md) · [Cambios para verificar](Feedback.md#mejoras-recientes-que-conviene-comprobar) | [Comprobación para una regresión](Comparison.md#cuando-una-versión-presenta-una-regresión) |

## Documentación de referencia del proyecto

- **Desarrollo** · [Hoja de ruta](ROADMAP.md) · [Cómo contribuir](../CONTRIBUTING.md) · [Política de seguridad](../SECURITY.md)
- **Tecnología** · [Diagrama de inicio](TECHNOLOGY.md#diagrama-de-inicio) · [Tiempo de ejecución y gráficos](TECHNOLOGY.md#durante-el-juego) · [Glosario](TECHNOLOGY.md#glosario)
- **Personas y herramientas** · [Desarrollador](Projects.md#desarrollador) · [Créditos](Projects.md#créditos) · [Panel de colaboradores](Projects.md#panel-de-colaboradores) · [Proyectos relacionados](Projects.md#cómo-abordan-el-problema-otros-proyectos) · [Uso de IA](AI.md)
- **Distribución** · [Derechos y licencias](Rights.md) · [Avisos sobre los componentes](Notices.md) · [Datos locales y acceso a la red](TECHNOLOGY.md#datos-locales-y-acceso-a-la-red)
- **Privacidad y actualizaciones** · [Cuentas y datos locales](../SUPPORT.md#cuentas-privacidad-y-datos-locales) · [Solicitudes externas](../SUPPORT.md#actualizaciones-descargas-y-sitios-externos) · [Verificar un archivo](../SUPPORT.md#certificados-firmas-digitales-y-verificación-de-archivos)

<sub>[↑ Volver al primer inicio](#primer-inicio) · [Avisar de un error en la documentación](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · [Resumen del repositorio](../README.md#primeros-pasos)</sub>
