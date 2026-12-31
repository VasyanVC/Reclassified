# Guía de ediciones

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Selecciona un idioma</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Editions.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Editions.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Editions.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Editions.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Editions.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Editions.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Editions.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Editions.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primeros-pasos"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Todas las guías</a> › <a href="README.md#primer-inicio">🎮 Primer inicio</a></sub></p>

**La versión 0.0.2 está en desarrollo. La última versión disponible para Windows x64 es la 0.0.1.**<br>
🛠️ [Código fuente y compilación](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Temas relacionados del lanzador</strong></summary>

Abre la sección de información del lanzador y elige una categoría o usa los enlaces para leer los mismos temas aquí.

- 📦 **<a href="../../../docs/guide/es.md#03-configuración-e-inicio">03 Configuración e inicio</a>** — <a href="../../../docs/guide/es.md#tu-copia-del-juego-y-el-software-del-sistema">Tu copia del juego y el software del sistema</a> · <a href="../../../docs/guide/es.md#preparación-del-juego-y-verificación-de-versiones">Preparación del juego y verificación de versiones</a> · <a href="../../../docs/guide/es.md#idioma-del-lanzador-idioma-del-juego-y-región">Idioma del lanzador, idioma del juego y región</a>

</details>

Busca el ID del título en la tarjeta del juego o en los metadatos de la aplicación. Empieza con tu propia copia del juego original 1.00 adquirida legalmente. Para la versión 1.02, añade la actualización con el mismo ID del título. La [práctica sin conexión](Profiles.md#práctica-sin-conexión-y-registros-locales) requiere esa actualización. Ambas versiones necesitan el [software oficial del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita sin modificar](Installation.md#4-configura-el-software-del-sistema). El objetivo es admitir la versión 3.74 o posterior. Esta compilación solo acepta la 3.74.

> 💡 **¿Ya tienes la versión 1.02?** Al volver a importar `app0`, se conserva la actualización de ese ID de título. Para probar la versión 1.00 por separado, extrae el ZIP en una carpeta nueva y vacía e importa allí solo `app0`. No modifiques tu biblioteca original.

> 📂 En la versión 0.0.2, elige Carpeta en la configuración del juego y selecciona la carpeta que contiene una sola edición. El lanzador lee los archivos `sce_sys/param.sfo` de las subcarpetas para identificar el juego, la actualización, la región y las versiones. Para la versión 1.00 basta con el juego base.

[PCSB00232](#pcsb00232) · [PCSE00097](#pcse00097) · [PCSB00213](#pcsb00213) · [PCSG00135](#pcsg00135)

[Empezar por la lista de comprobación de la versión exacta](Setup.md) · [Por qué cambia el entorno de ejecución](TECHNOLOGY.md#diagrama-de-inicio)

## Buscar un idioma del juego

Elige un idioma, confirma el ID del título de tu copia y abre la lista de comprobación de tu versión. El parche debe corresponder al juego base aunque dos ediciones compartan un idioma.

| Idiomas del juego | ID del juego | Configuración por versión |
| --- | --- | --- |
| <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Inglés</kbd> <kbd><picture><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Francés</kbd> <kbd><picture><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Alemán</kbd> <kbd><picture><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Italiano</kbd> <kbd><picture><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Español</kbd> | [PCSB00213](#pcsb00213) | [1.00](Setup.md#pcsb00213-100) · [1.02](Setup.md#pcsb00213-102) |
| <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Inglés</kbd> | [PCSE00097](#pcse00097) | [1.00](Setup.md#pcse00097-100) · [1.02](Setup.md#pcse00097-102) |
| <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japonés</kbd> | [PCSG00135](#pcsg00135) | [1.00](Setup.md#pcsg00135-100) · [1.02](Setup.md#pcsg00135-102) |
| <kbd><picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polaco</kbd> <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Ruso</kbd> | [PCSB00232](#pcsb00232) | [1.00](Setup.md#pcsb00232-100) · [1.02](Setup.md#pcsb00232-102) |

### ¿Qué ajuste de idioma debo cambiar?

| Lo que quieres cambiar | Dónde buscar | Qué esperar |
| --- | --- | --- |
| 🌐 Menús y mensajes del lanzador | Selector de idioma del menú del perfil | La indicación para omitir vídeos y las notificaciones de trofeos locales usan este ajuste. La [muestra de voz](PLAYER.md#sonido-y-sincronización) está en ruso si la interfaz está en ruso y en inglés en los demás casos. |
| 🎮 Menús, diálogos o vídeos del juego | **Preparar juego** → edición e idioma del juego → Comprobar y aplicar | Los archivos de tu copia determinan los idiomas disponibles. Al aplicar un idioma al juego, también cambian el lanzador y la superposición. Después puedes cambiar el idioma de la interfaz. |

<details><summary>🌐 Mi copia incluye inglés. ¿Qué actualización necesito?</summary>

Usa la actualización que corresponda al ID del título de tu copia. [PCSE00097](#pcse00097) y [PCSB00213](#pcsb00213) incluyen inglés, pero sus actualizaciones no son intercambiables. [Haz una copia de seguridad de tu perfil](Profiles.md#en-el-pc-original) antes de cambiar de edición.

*Ejemplo* · Elige la edición <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;estadounidense en Preparar juego, aplica el inglés y cambia el idioma del lanzador a alemán. Los menús aparecerán en alemán. La muestra de voz y los diálogos de las misiones estarán en inglés. Si no oyes los diálogos, [comprueba los ajustes de audio](../SUPPORT.md#sonido-y-vídeos).

</details>

**Idiomas del lanzador** · Inglés, ruso, alemán, francés, español, italiano, polaco y japonés.

[Informar de un problema de idioma](Feedback.md#informar-de-un-problema-de-idioma) · [Solicitar otro idioma](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

## Buscar en los registros de pruebas

Abre [Compatibility.csv](Compatibility.csv). Busca Inglés para localizar las dos ediciones que lo incluyen, 1.02 para las ediciones actualizadas u Operación 1 para la misión documentada. El grupo de entorno de ejecución identifica el ejecutable que usa el paquete. Las ediciones marcadas como Actualización compartida siguen necesitando el parche de su propia región. El lanzador selecciona automáticamente el ejecutable ya compilado que corresponde al ID del título y a la versión del juego.

Selecciona una versión en la [lista de comprobación de la edición](Setup.md#elige-tu-copia) para ver los enlaces a informes específicos de tu copia. Para citar una fila de la tabla, selecciona su número en <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub y copia la dirección. Incluye también el ID del título y la versión, ya que las filas pueden cambiar de posición.

## Cómo leer los resultados

✅ **El desarrollador confirma que se puede completar la campaña en las cuatro ediciones, tanto en la versión 1.00 como en la 1.02.** El desarrollador completó todas las misiones y volvió a jugarlas sin encontrar errores que impidieran avanzar.

Estas comprobaciones se refieren a la versión para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. El ID del título identifica una edición del juego, no una plataforma compatible. [Consulta el estado de las plataformas](Installation.md#plataformas).

[Comparar todas las ediciones y versiones](Setup.md#elige-tu-copia) · [Encontrar informes por etapa de prueba](Community.md#qué-etapa-de-prueba-debería-elegir)

| Qué indica el registro | Qué se confirmó en la prueba |
| --- | --- |
| 📦 **Paquete verificado** | El paquete incluía el ejecutable previsto para ese ID del título y esa versión. |
| 🚀 **Inicio y regreso verificados** | El lanzador inició el entorno de ejecución previsto, registró una sesión y volvió al mismo perfil de prueba. |
| 🎮 **Se alcanzó la operación 1** | En otra prueba se llegó a jugar la primera operación en la edición indicada. |

### Comprobaciones de inicio

<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** · 29 de diciembre de 2026. El juego se inició y volvió al mismo perfil de jugador en 30 sesiones.

- **18** con un idioma seleccionado, abarcando todos los idiomas indicados tanto en 1.00 como en 1.02
- **8** con la selección inicial, una vez por edición y versión
- **4** de práctica sin conexión con la versión 1.02, una por edición

| ID del juego | Idiomas del juego seleccionados en 1.00 y 1.02 | Selección inicial | Práctica en la versión 1.02 | Inicios |
| --- | --- | --- | --- | ---: |
| PCSB00232 | <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Ruso</kbd> <kbd><picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polaco</kbd> | Ambas versiones | <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Ruso</kbd> | 7 |
| PCSE00097 | <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Inglés (EE. UU.)</kbd> | Ambas versiones | <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Inglés (EE. UU.)</kbd> | 5 |
| PCSB00213 | <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Inglés (Reino Unido)</kbd> <kbd><picture><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Alemán</kbd> <kbd><picture><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Francés</kbd> <kbd><picture><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Italiano</kbd> <kbd><picture><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Español</kbd> | Ambas versiones | <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Inglés (Reino Unido)</kbd> | 13 |
| PCSG00135 | <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japonés</kbd> | Ambas versiones | <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japonés</kbd> | 5 |

<details>
<summary>🔍 Cómo comprobamos cada inicio</summary>

<sub>Resultados de una compilación anterior. Las pruebas de inicio de esta versión se registran por separado.</sub>

Cada prueba usó un jugador desechable, una copia preparada de la edición elegida y el software oficial del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita 3.74. El lanzador detectó el ID del título, cargó su catálogo de trofeos, preparó los shaders y se recargó antes de pulsar Jugar. Se confirmó que el entorno de ejecución previsto montó la edición correcta, llegó al fotograma 489 y registró una nueva sesión. El lanzador volvió al mismo perfil sin pedir que se prepararan de nuevo los shaders.

Cada prueba usó una carpeta de trabajo independiente, teclado y ratón, sonido silenciado y la ventana del juego oculta. Comprobamos el idioma seleccionado en el lanzador y si el juego se iniciaba. Estas pruebas no confirman el idioma que se oye en el juego, la fidelidad de los subtítulos, la calidad visual, el progreso en las misiones ni que se pueda completar la campaña. Se usaron archivos preparados para las ocho combinaciones, así que los resultados no cubren todos los formatos de importación.

</details>

[Cómo comunicar el resultado de una partida](Community.md#qué-etapa-de-prueba-debería-elegir)

[Probar otra compilación de esta edición](Comparison.md) · [Consultar el historial de pruebas](../CHANGELOG.md)

## PCSB00232

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Rusia y <picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polonia · Ruso, polaco

| Versión del juego | Archivos del juego necesarios | Cobertura de pruebas |
| --- | --- | --- |
| 1.00 | Juego base PCSB00232 | Paquete verificado. Inicio y regreso al lanzador verificados |
| 1.02 | Juego base PCSB00232 y parche PCSB00232 | Paquete verificado. Inicio y regreso al lanzador verificados. Se observó la Operación 1 |

Elige esta edición para jugar en ruso o polaco. El [registro de la Operación 1](../CHANGELOG.md#resultados-de-las-pruebas) corresponde a la versión 1.02.

[Preparar esta copia](Installation.md) · [Cifras de almacenamiento](Performance.md#almacenamiento-local) · [Enviar el resultado de una prueba](Community.md#plantilla-de-informe)

## PCSE00097

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Estados Unidos · Inglés

| Versión del juego | Archivos del juego necesarios | Cobertura de pruebas |
| --- | --- | --- |
| 1.00 | Juego base PCSE00097 | Paquete verificado. Inicio y regreso al lanzador verificados |
| 1.02 | Juego base PCSE00097 y parche PCSE00097 | Paquete verificado. Inicio y regreso al lanzador verificados |

La actualización <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;estadounidense tiene su propio entorno de ejecución. El parche europeo no puede sustituirla.

[Preparar esta copia](Installation.md) · [Cifras de almacenamiento](Performance.md#almacenamiento-local) · [Enviar el resultado de una prueba](Community.md#plantilla-de-informe)

## PCSB00213

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa · Inglés, alemán, francés, italiano, español

| Versión del juego | Archivos del juego necesarios | Cobertura de pruebas |
| --- | --- | --- |
| 1.00 | Juego base PCSB00213 | Paquete verificado. Inicio y regreso al lanzador verificados |
| 1.02 | Juego base PCSB00213 y parche PCSB00213 | Paquete verificado. Inicio y regreso al lanzador verificados |

La otra edición europea, [PCSB00232](#pcsb00232), usa archivos de idioma distintos. Mantén separadas las dos instalaciones.

[Preparar esta copia](Installation.md) · [Cifras de almacenamiento](Performance.md#almacenamiento-local) · [Enviar el resultado de una prueba](Community.md#plantilla-de-informe)

## PCSG00135

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japón · Japonés

| Versión del juego | Archivos del juego necesarios | Cobertura de pruebas |
| --- | --- | --- |
| 1.00 | Juego base PCSG00135 | Paquete verificado. Inicio y regreso al lanzador verificados |
| 1.02 | Juego base PCSG00135 y parche PCSG00135 | Paquete verificado. Inicio y regreso al lanzador verificados |

El lanzador puede mostrarse en inglés mientras el juego sigue en japonés. El idioma de la interfaz no sustituye los diálogos ni los vídeos.

[Preparar esta copia](Installation.md) · [Cifras de almacenamiento](Performance.md#almacenamiento-local) · [Enviar el resultado de una prueba](Community.md#plantilla-de-informe)

## Cambiar de edición

> [!TIP]
> [Haz una copia de seguridad del perfil activo](Profiles.md#en-el-pc-original) antes de cambiar de edición. Compartir un idioma no hace que las actualizaciones sean intercambiables.

Haz una copia de seguridad del perfil activo antes de cambiar de edición. Selecciona el nuevo ID del título, verifica los archivos y comprueba que los shaders estén listos. Usa perfiles separados para tener partidas independientes. Mantén en privado los paquetes originales y las copias de seguridad de los perfiles.

[Primeros pasos](../README.md#primeros-pasos) · [¿Por qué hay seis ejecutables?](#cómo-leer-la-tabla)

## Cómo leer la tabla

El lanzador detecta la región y la versión de tu copia y selecciona automáticamente el ejecutable de <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> correspondiente, ya compilado. No hace falta compilar el código del juego en tu equipo.

**Por qué seis ejecutables cubren ocho combinaciones.** Cada edición 1.00 tiene su propio ejecutable. En la versión 1.02, la edición <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;estadounidense usa uno y las otras tres comparten otro con archivos específicos de cada región. Ambas versiones superaron las comprobaciones del paquete para los cuatro ID de título. Usa la actualización que corresponda exactamente a tu ID del título. Después de cambiar de tarjeta gráfica o actualizar el controlador, comprueba si los sombreadores están listos.

[Ver un ejemplo de selección del entorno de ejecución](TECHNOLOGY.md#qué-se-compila-en-mi-pc) · [Volver a la compatibilidad](../README.md#compatibilidad)

---

<sub>[↑ Volver al primer inicio](README.md#primer-inicio) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
