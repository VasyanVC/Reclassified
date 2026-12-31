# Perfiles, partidas guardadas y trofeos

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Selecciona un idioma</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Profiles.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Profiles.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Profiles.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Profiles.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Profiles.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Profiles.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Profiles.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Profiles.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primeros-pasos"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Todas las guías</a> › <a href="README.md#ajustes-del-jugador">🎛️ Ajustes del jugador</a></sub></p>

**La versión 0.0.2 está en desarrollo. La última versión disponible para Windows x64 es la 0.0.1.**<br>
🛠️ [Código fuente y compilación](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

Conserva toda la instalación de Reclassified, incluidos los datos. El inicio directo usa `Data` y el inicio desde [RecompLauncher](https://recomplauncher.com/sdk) usa `recompdata`. Los perfiles no se transfieren automáticamente entre estas carpetas.

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Temas relacionados del lanzador</strong></summary>

Abre la sección de información del lanzador y elige una categoría o usa los enlaces para leer los mismos temas aquí.

- 👤 **<a href="../../../docs/guide/es.md#06-perfil-y-progreso">06 Perfil y progreso</a>** — <a href="../../../docs/guide/es.md#perfiles-archivos-y-restablecimiento">Perfiles, archivos y restablecimiento</a> · <a href="../../../docs/guide/es.md#contenido-de-un-archivo-de-perfil">Contenido de un archivo de perfil</a> · <a href="../../../docs/guide/es.md#qué-ocurre-al-restablecer-el-progreso">Qué ocurre al restablecer el progreso</a> · <a href="../../../docs/guide/es.md#colección-de-trofeos-y-estado-de-cada-uno">Colección de trofeos y estado de cada uno</a> · <a href="../../../docs/guide/es.md#trucos-entrenamiento-y-cambios-en-el-progreso">Trucos, entrenamiento y cambios en el progreso</a>

</details>

<sub>Estos pasos explican cómo transferir perfiles en <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Los [planes para otras plataformas](ROADMAP.md#orden-de-desarrollo-por-plataforma) no implican que se puedan transferir partidas guardadas entre ellas.</sub>

> [!WARNING]
> **¿Te falta progreso?** Comprueba el jugador seleccionado y el ID del título antes de restablecer, eliminar o importar datos. Guarda aparte la última copia de seguridad que funcione. Nunca la sobrescribas para reproducir un error.

[Reanudar la configuración](#reanudar-la-configuración-del-perfil) · [Cambiar de versión](Installation.md#actualizaciones) · [Transferir el perfil a otro PC](#transferir-el-perfil-a-otro-pc) · [Comprobar una transferencia](#verificar-la-transferencia) · [Comparar las opciones de restablecimiento](#antes-de-restablecer-el-progreso) · [Informar de una pérdida de progreso](#progreso-perdido)

[Entrenamiento sin conexión](#práctica-sin-conexión-y-registros-locales) · [Trofeos locales](#trofeos-locales) · [Estadísticas](PLAYER.md#por-qué-faltan-estadísticas)

## Reanudar la configuración del perfil

En el [primer inicio](Installation.md#primer-inicio), escribe un apodo y pulsa Siguiente. Una vez guardado el nombre, el lanzador puede reanudar la configuración desde el último paso guardado. Comprueba qué perfil está activo antes de continuar.

**¿Ves un nombre de perfil genérico?** Un jugador antiguo puede tener progreso guardado sin apodo. Si ya hay un ID online, el lanzador lo muestra. Si no, muestra Perfil en el idioma seleccionado. Cambiar de idioma o de retrato no altera el nombre guardado. Comprueba tu tiempo de juego y tus trofeos antes de elegir un apodo.

| Situación | Qué hacer |
| --- | --- |
| Creación del primer jugador | Completa los pasos para este perfil. No hay un jugador anterior al que volver. El primer perfil ya incluye ajustes de pantalla, gráficos, sonido, controles y HUD. La casilla «<strong>Ir a la preparación del juego</strong>» solo aparece en el primer perfil y está desmarcada de forma predeterminada. Pulsa «Siguiente» para revisar o cambiar los ajustes de los pasos 2 a 6. Si prefieres ir directamente al paso 7 con esos mismos ajustes, marca primero la casilla. |
| Creación de otro jugador | Escribir un nombre no basta para crear el perfil. Pulsa Siguiente para guardarlo. Para salir de la configuración, pulsa Cancelar. Continuar te devuelve a la configuración. Tras dos segundos se habilita Detener, que descarta el perfil sin terminar. Al volver, comprueba qué jugador está activo. |
| Volver al HUD desde Preparar juego | Cierra primero la lista de idiomas o la Base de datos. Cuando el paso esté listo, pulsa Atrás para volver al HUD. Si aún se está guardando un cambio, espera al resultado antes de volver. |
| No sabes si terminó la importación | Comprueba el jugador seleccionado y la lista de perfiles antes de volver a importar. Importar dos veces el mismo ZIP puede crear otra copia. |
| El lanzador no pudo confirmar una selección de archivos | Quédate en el mismo paso. Cuando se actualice la configuración, comprueba la [edición, el idioma y el estado](Installation.md#5-verifica-y-juega). Si faltan archivos, vuelve a conectar la unidad o a seleccionarlos. Si los ajustes ya son correctos, continúa. |
| No se guardó un ajuste | Comprueba el perfil seleccionado, vuelve a pulsar Guardar y verifica el valor tras abrir de nuevo el lanzador. Si se repite el error, [notifícalo](../SUPPORT.md#soluciones-por-síntoma) sin adjuntar tu perfil. |
| No se guardó mi apodo | Conserva el perfil actual. Si el editor muestra un error, vuelve a abrir el lanzador y comprueba el jugador seleccionado y el nombre que aparece. Si también fallan otros cambios del perfil, verifica que la [instalación interna](Installation.md#primer-inicio) incluya el intérprete de <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python y los scripts auxiliares. No restablezcas el perfil para solucionar un cambio de nombre fallido. |

## ¿Qué archivos necesito?

| Elemento | Cómo moverlo | Qué esperar |
| --- | --- | --- |
| Jugador local | Exportar el perfil seleccionado como un ZIP privado | La exportación puede incluir partidas guardadas, ajustes, preajustes del HUD, tiempo de juego, estadísticas y trofeos locales. |
| Juego y actualización opcional | Prepara [tu edición](Setup.md) por separado | Usa el mismo ID del título y la misma versión que en el PC de origen. Un ZIP del juego y uno del perfil tienen finalidades distintas. |
| Software del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita | Usa [Preparar juego](Installation.md#4-configura-el-software-del-sistema) en el PC de destino | El perfil no incluye el instalador de firmware. |
| Preparación de gráficos | Comprobar si los shaders están listos en el PC de destino | Al cambiar el controlador gráfico o la edición puede hacer falta actualizar la caché. |

<details><summary>💾 Al importar un perfil, ¿se reanuda la partida en el punto exacto en que lo exporté?</summary>

El ZIP de un perfil es una copia de seguridad de los datos guardados. No captura el juego en ejecución. Compara el último punto de control guardado con el del PC de destino. La última escena que viste podría ser posterior.

| Lo que recuerdas | Qué comparar |
| --- | --- |
| Una escena a la que llegaste | El último punto de control que sabes que se guardó |
| Una notificación de trofeo | La entrada en la [lista de trofeos locales](#trofeos-locales) del mismo jugador |
| Un cambio en el HUD | El preajuste guardado para el mismo modo y la misma escena |

Si falta un punto de control que habías guardado, [protege el perfil original](#progreso-perdido) antes de continuar. No repitas una misión para demostrar la pérdida.

</details>

## Transferir el perfil a otro PC

**Versión portátil 0.0.1 · 31 de diciembre de 2026** · De forma predeterminada, los perfiles, las partidas guardadas, los ajustes, la biblioteca y la caché de sombreadores se guardan en la carpeta <code>Data</code>. Cierra el juego y el lanzador antes del traslado. Copia la carpeta Reclassified completa y conserva la original hasta comprobar tu progreso en la nueva ubicación.

📦 [Instalación](Installation.md) · 🛟 [Ayuda con el inicio](../SUPPORT.md)

**Qué probamos.** En un mismo PC, el lanzador exportó un perfil de prueba, rechazó sobrescribir el ZIP, lo importó como jugador independiente y mantuvo a ese jugador seleccionado tras reiniciar. Al pasar a otro PC, [compara tus partidas guardadas y trofeos](#verificar-la-transferencia) antes de eliminar el perfil original.

### En el PC original

1. Termina la sesión actual y vuelve al lanzador. Confirma el jugador seleccionado, el ID del título y la versión del juego.
2. Anota una partida guardada que reconozcas, un preajuste del HUD y el número de trofeos obtenidos. Mantén las notas en privado.
3. Exporta el perfil activo a un ZIP nuevo. El lanzador propone un nombre de archivo con fecha y hora. Si ya existe, elige otro. Separa las exportaciones de cada jugador. Conserva una copia fuera de la biblioteca de destino.
4. Trata el archivo como dato personal. No está cifrado y puede incluir el nombre del jugador. Transfiérelo en privado. No lo subas a <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues, Discussions ni Actions.

### En el PC de destino

1. Confirma los [requisitos de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Installation.md#requisitos). Prepara la edición correspondiente del juego, el parche si lo usas y el software del sistema. Si en el equipo de destino ya hay progreso, haz primero una copia de seguridad de esos perfiles.
2. [Comprueba el ZIP transferido](#comprobar-el-zip-antes-de-importarlo) si tienes el original. Importa tu propio ZIP de perfil sin modificar desde los controles del perfil. Preparar juego gestiona por separado los paquetes del juego.
3. Comprueba que esté seleccionado el perfil importado. Confirma la edición antes de pulsar Jugar y completa los pasos de preparación pendientes.

**Es normal que aparezca un número después del nombre.** La importación crea un jugador independiente. Por ejemplo, un perfil antiguo sin apodo guardado figura como `Default` en el archivo y puede aparecer como `Default (2)` después de la importación. El perfil original conserva el nombre y el progreso.

### Comprobar el ZIP antes de importarlo

<details>
<summary>¿Cambió el archivo al pasar de un PC a otro? Compara las dos copias sin abrirlas.</summary>

Compara la exportación original con la copia transferida. Dos exportaciones distintas pueden diferir aunque el jugador no haya avanzado.

1. En el PC de origen, abre <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell en la carpeta de la exportación. Sustituye `Profile.zip` por el nombre real del archivo.
2. Ejecuta el mismo comando en el PC de destino desde la carpeta que contiene la copia transferida.
3. Compara los resultados completos en privado. El comando lee el archivo sin extraerlo ni enviarlo a ningún sitio.

```powershell
(Get-FileHash -LiteralPath '.\Profile.zip' -Algorithm SHA256 -ErrorAction Stop).Hash
```

| Resultado | Siguiente paso |
| --- | --- |
| Ambos valores coinciden | El contenido de los archivos coincide. Confirma que elegiste la exportación del jugador correcto y [verifica el progreso importado](#verificar-la-transferencia). |
| Los valores difieren | No importes todavía. Conserva el original, vuelve a copiarlo con otro nombre y compara la nueva copia con el original. |
| No hay resultado o aparece un error | Comprueba el nombre del archivo y la carpeta y espera a que termine la transferencia. La ausencia de resultados no indica nada sobre la integridad del archivo. |

Que los valores coincidan no indica si la exportación original estaba completa ni si procedía de una fuente de confianza. Si el lanzador rechaza una copia idéntica, [comprueba los requisitos del archivo](#si-se-rechaza-el-archivo). En el informe indica solo si los valores coincidían, eran distintos o no se comprobaron. Mantén en privado el ZIP, los nombres de archivo, las rutas y los hashes.

</details>

## Verificar la transferencia

Usa el PC de origen como referencia. No lo modifiques hasta superar todas las comprobaciones pertinentes.

| Comprobar | Comparar | Si algo difiere |
| --- | --- | --- |
| Identidad | Jugador activo e ID del título | Selecciona el perfil correcto antes de cambiar archivos. |
| Progreso | Una partida guardada o un punto de control que reconozcas | Detente antes de sobrescribir una partida guardada. Comprueba la edición y la versión originales. |
| Diseño | Tu preajuste del HUD guardado en el mismo modo | [Compara el mismo modo y la misma escena en el editor HUD](PLAYER.md#editor-del-hud). |
| Trofeos | Número de trofeos obtenidos y una entrada conocida | Comprueba los filtros de categoría y estado. Los registros locales pertenecen al jugador seleccionado. |
| Preferencias | Volumen, modo de pantalla y una asignación de controles | Comprueba el dispositivo seleccionado y si se guardó el cambio. |

### Si se rechaza el archivo

El manifiesto registra la versión del formato, el ID del título, el nombre del perfil, los tamaños y los hashes <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. El importador comprueba los archivos necesarios y rechaza las entradas duplicadas o inesperadas. Las sumas de verificación no demuestran quién creó el archivo.

Mantén la copia rechazada aparte. [Compárala con el ZIP original](#comprobar-el-zip-antes-de-importarlo) antes de volver a exportar. Si ambas copias coinciden y el jugador original conserva el progreso esperado, crea una nueva exportación con otro nombre. Deja el manifiesto intacto. Si persiste el fallo, anota el primer error con tus propias palabras.

## Antes de restablecer el progreso

| Acción | Alcance | Qué hacer primero |
| --- | --- | --- |
| Restablecer un ajuste | El panel de ajustes seleccionado | Usa esta opción para los cambios de gráficos, audio o controles. Anota el valor actual. |
| Restablecer el progreso | Partidas guardadas, trofeos locales, tiempo de juego, contadores e instantáneas de modificadores | Exporta primero el jugador activo. Las preferencias del lanzador y los diseños del HUD se mantienen aparte. |
| Eliminar un perfil | Todos los datos del jugador local seleccionado | Verifica una copia de seguridad independiente. El lanzador exige que haya otro perfil para poder eliminar el último. |

Las exportaciones anteriores son archivos independientes. Restablecer el progreso no las actualiza. Conserva la copia que hiciste antes del restablecimiento.

## Progreso perdido

**Detente antes de guardar más datos.** Si el juego aún está guardando, espera a que termine. Conserva intactos el PC de origen y las exportaciones anteriores. Omite cualquier comprobación que pueda sustituir datos.

| Qué parece incorrecto | Comprobar sin guardar otra partida |
| --- | --- |
| El punto de control parece anterior | Compara el jugador seleccionado, el ID del título y la versión del juego con los de tu última sesión. Evita empezar una partida nueva en ese espacio. |
| Se detuvo una transferencia | Conserva el ZIP rechazado sin modificar. Anota si el fallo ocurrió antes o después de seleccionar al jugador. [Revisa la lista de comprobación de la transferencia](#verificar-la-transferencia). |
| El número de trofeos no coincide | Quita los filtros de categoría y estado. Compara el total de trofeos obtenidos con el número visible en la lista. [Revisa los trofeos locales](#trofeos-locales). |
| Cambió un diseño del HUD | Comprueba el perfil, el [preajuste con nombre](PLAYER.md#editor-del-hud-favoritos-y-preajustes) y el modo de juego. Si se interrumpió el guardado, vuelve a abrir el editor y comprueba el nombre del preajuste, los favoritos y la ubicación del panel antes de sobrescribir nada. |

[Buscar informes abiertos](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) · [Informar de un problema con una partida guardada o un perfil](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml)

<details><summary>Ejemplo de informe sin archivos adjuntos</summary>

> Tras importar un perfil en otro PC, aparece el mismo punto de control en ambos equipos. El original muestra 12 trofeos obtenidos y el jugador importado muestra 9 sin ninguno de los dos filtros activos. Me detuve antes de iniciar otra sesión. La exportación original está intacta.

Incluye solo lo que ya hayas observado. Un informe no puede recuperar una partida guardada.

</details>

Una marca de tiempo en blanco puede indicar que no se registró la hora. Una partida antigua puede ser anterior a un contador. [Consulta la información sobre las estadísticas que faltan](PLAYER.md#por-qué-faltan-estadísticas) antes de concluir que se ha perdido un registro.

Si tienes una pregunta, usa [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) cuando esté disponible.

Indica la compilación del lanzador, el ID del título, la versión del juego, el último paso que funcionó y el tipo de registro afectado. Omite los nombres de jugadores, las rutas privadas, las exportaciones, las partidas guardadas, las claves y los registros completos.

[Guía de la comunidad](Community.md) · [Guía para enviar informes](Reports.md) · [Volver al README](../README.md#primeros-pasos)

## Encontrar archivos en la base de datos

Abre Preparar juego → Base de datos para localizar los archivos de una edición instalada. Elige Mostrar para un archivo o Abrir para una carpeta.

En una ventana pequeña, los botones de edición y los enlaces de sección tienen desplazamiento horizontal independiente. Usa las barras de desplazamiento o pulsa Tab y Shift+Tab para pasar de un control a otro. La sección resaltada corresponde al archivo o carpeta que tiene el foco.

## Progreso y trofeos

### Práctica sin conexión y registros locales

**La práctica requiere la actualización 1.02 del juego.** En Trucos, activa al menos un modificador de combate y pulsa Jugar. La práctica usa una partida guardada temporal y registros de trofeos independientes. Desactiva todos los modificadores de combate antes de volver a jugar en modo normal. Si solo omites las escenas cinematográficas, el modo normal sigue activo.

Los cambios directos de nivel, acceso a las misiones, estrellas, puntuaciones, tiempos o trofeos se conservan en el perfil seleccionado. Expórtalo antes de editar los registros. Un trofeo local refleja el estado del perfil actual y no demuestra que la partida se haya jugado sin modificaciones.

### Trofeos locales

Si una tarjeta de trofeo muestra 3 / 5, faltan dos pasos. Comprueba el candado para saber si has obtenido el trofeo. El platino depende de los otros 33 trofeos. La flecha bajo un trofeo bloqueado abre su guía.

El lanzador lee el catálogo de trofeos de la edición que aparece en Preparar juego. El progreso pertenece al perfil activo. Si la lista parece incorrecta, [confirma la edición y el idioma](Installation.md#5-verifica-y-juega) y comprueba el perfil antes de informar de que falta un trofeo.

[<picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege](https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies) · [<picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies](https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/)

Los 34 trofeos de <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita incluyen 18 de bronce, 11 de plata, cuatro de oro y uno de platino. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified mantiene un registro independiente para cada jugador local. Abre Trofeos, filtra por categoría o estado de obtención y elige una entrada para ver sus requisitos. Las notificaciones aparecen en el idioma del lanzador. Si hay una marca de tiempo, el lanzador la muestra según tu zona horaria de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.

Para comprobar el progreso tras una transferencia, cambia al perfil importado y quita ambos filtros. Si falta la fecha, queda en blanco. La edición manual de registros puede afectar a la lista. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified no envía estos registros a <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.

## Guía de consulta del lanzador

<details open><summary><strong>🏆 Cómo interpretar el progreso de los trofeos y comparar sesiones</strong></summary>

#### Progreso y guías de trofeos

<p>«Trofeos» muestra los 34 trofeos. Abre el contador para elegir un grado. Los filtros de trofeos bloqueados y obtenidos cambian la lista sin borrar registros.</p>

<p>La tarjeta muestra el progreso hacia el objetivo. Por ejemplo, 3 / 5 significa que faltan dos pasos. El candado indica si has conseguido el trofeo. Para el platino cuentan los otros 33 trofeos.</p>

<p>La flecha situada bajo la copa abre la guía del trofeo bloqueado y desaparece al conseguirlo. «Guías» abre la lista completa. La superposición utiliza las guías de <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>.</p>

<p><strong>¿Te falta un trofeo?</strong> Desplázate por las tarjetas. Pasa el puntero sobre el contador de categorías y selecciona la primera fila para verlas todas. Vuelve a pulsar el filtro de estado activo para quitarlo. Al cambiar un filtro, la lista vuelve al principio.</p>

#### Cuando los resultados difieren

<p>¿Faltan asignaciones o trofeos? Comprueba el apodo del perfil, la región del juego y la distribución de controles activa. Haz una copia de seguridad del perfil antes de importar o restablecer los datos. El restablecimiento podría modificar datos útiles para el diagnóstico.</p>

<p>Si el juego da tirones, repite la misma escena tras preparar los shaders. Anota la resolución, el límite de FPS y cuándo ocurre el tirón. Comprueba si pasa solo la primera vez o en cada intento. Si puedes hacerlo sin riesgo, comprueba si se repite tras reiniciar. En tu <a href="Reports.md#qué-incluir">informe de error</a>, incluye la versión del lanzador, el ID del título, la versión del juego, los pasos, el resultado esperado y lo que ocurrió. No incluyas partidas guardadas, archivos de perfil ni archivos del juego.</p>
</details>

<details open><summary><strong>💾 Exportaciones, restablecimientos y estadísticas</strong></summary>

#### Perfiles, archivos y restablecimiento

<p><strong>Perfil activo.</strong> Elige uno de los 27 avatares. Comprueba el nombre y el retrato del jugador en el lanzador y la superposición. Sal del juego antes de cambiar de perfil. Los controles, la imagen, el audio, los diseños del HUD, los resultados y las partidas guardadas pertenecen al perfil seleccionado. Los perfiles del mismo PC pueden compartir los archivos preparados del juego. Los ajustes iniciales solo se aplican al crear el primer perfil. Los cambios guardados se conservan al reiniciar. Los perfiles adicionales y los importados mantienen sus propios ajustes.</p>

<p>Pulsa el icono del engranaje para abrir «Ajustes del perfil». Selecciona «Editar», cambia tu apodo o avatar y pulsa «Guardar». Aquí también puedes consultar tu tiempo de juego y las estadísticas del juego.</p>

<p><a href="#reanudar-la-configuración-del-perfil">Reanudar la configuración</a>. Al añadir otro perfil, pulsa Siguiente para guardar el nombre. Si después se interrumpe la configuración, el lanzador la reanuda en el último paso guardado. Pulsa Cancelar y luego Continuar para reanudar la configuración o Detener para descartar el perfil sin terminar. Tras importar un perfil, comprueba la lista de jugadores antes de abrir otra vez el mismo archivo.</p>

<p>Exportación e importación. Exportar crea un ZIP del perfil. Elige un nombre de archivo nuevo. Los archivos existentes se conservan intactos. El ZIP puede incluir preferencias personales, el nombre y el progreso. Consérvalo como copia de seguridad privada. Verifica la procedencia del archivo antes de importarlo y comprueba después que tus partidas y preajustes sigan disponibles.</p>

<p>Al importar un archivo ZIP en «Transferencia», el lanzador crea un perfil independiente y lo activa. Si el apodo ya está en uso, el lanzador le añade un número. Los perfiles existentes conservan sus ajustes.</p>

<p><strong>Restablecimiento y eliminación.</strong> Al restablecer el progreso se borran los resultados del juego y los trofeos. Restablece cada ajuste desde su propio menú. Si eliminas el perfil seleccionado, se borrará todo su contenido. Si solo tienes un perfil, no podrás eliminarlo hasta que crees otro.</p>

#### Contenido de un archivo de perfil

<p><strong>Selección de archivos.</strong> Al exportar, se reúnen los archivos transferibles definidos por el formato del perfil. Pueden incluir partidas guardadas, trofeos locales, ajustes, preajustes del HUD y estadísticas. El archivo del perfil no incluye la biblioteca del juego ni el instalador del software del sistema.</p>

<p>El archivo ZIP también incluye la selección de avatar, las asignaciones de botones, los preajustes gráficos guardados y el tiempo de juego, si están disponibles. Tras la importación, comprueba qué monitor, dispositivo de salida de audio y mando están seleccionados.</p>

<p><strong>Comprobaciones de importación.</strong> El ZIP contiene un manifiesto con la versión del formato, el ID del título, el nombre del perfil, los tamaños y los valores hash <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a>. Durante la importación se verifican la estructura, las entradas obligatorias y la correspondencia con el manifiesto. Se rechazan las entradas duplicadas o inesperadas.</p>

<p><strong>Privacidad del archivo.</strong> Los hashes permiten detectar diferencias respecto al manifiesto. No autentican al autor ni ocultan el contenido. El ZIP exportado no está cifrado. Antes de transferir un perfil, comprueba quién puede acceder al destino y a sus copias de seguridad.</p>

#### Qué ocurre al restablecer el progreso

<p><strong>Datos afectados.</strong> El restablecimiento afecta a las partidas guardadas, los registros de trofeos, las instantáneas locales de trucos, el tiempo de juego y los contadores de combate del perfil activo. Confirma primero el jugador seleccionado.</p>

<p><strong>Datos que se conservan.</strong> Restablecer el progreso no afecta a los archivos de configuración del lanzador ni a los de distribución del HUD. Para restablecer los gráficos, el sonido o los controles, usa el panel de ajustes correspondiente.</p>

<p><strong>Datos restantes.</strong> Al restablecer el progreso, los registros anteriores pueden trasladarse a una carpeta interna de copias de seguridad del perfil. Esta función no borra los datos del disco de forma segura. Los archivos exportados por separado se conservan en las ubicaciones elegidas.</p>

#### Tiempo de juego y estadísticas

<p><strong>Historial de inicios del juego.</strong> El lanzador muestra el tiempo total de juego y el primer y el último inicio registrados. Es posible que no se contabilice el tiempo que jugaste en otro dispositivo o antes de que comenzara el registro.</p>

<p><strong>Total combinado.</strong> Las estadísticas de combate combinan eventos registrados en distintos modos, como eliminaciones, disparos a la cabeza, uso de equipo y desplazamientos. Un total y su desglose pueden contar los mismos eventos. No los sumes.</p>

<p><strong>Límites.</strong> Algunos valores solo se actualizan cuando se producen nuevos eventos en el juego. Las partidas guardadas antiguas pueden carecer de los contadores necesarios para reconstruir todo el historial. Los restablecimientos y los resultados modificados pueden afectar a las comparaciones.</p>
</details>

<details open><summary><strong>📅 Fechas de los trofeos y guías externas</strong></summary>

#### Colección de trofeos y estado de cada uno

<p>A la derecha de la notificación aparece el atajo actual de la superposición. Úsalo para abrir el panel y selecciona Trofeos para consultar el trofeo.</p>

<p><strong>Colección.</strong> Abre Trofeos con el perfil activo y filtra por estado y grado. Si no encuentras un trofeo, comprueba primero los filtros y el perfil.</p>

<p><strong>Registros locales.</strong> El estado de desbloqueo y las fechas y horas corresponden al perfil actual. Los trucos pueden modificar la lista. Un trofeo local no demuestra que se haya completado el objetivo sin modificaciones y no se sincroniza con ninguna cuenta oficial.</p>

<p>En el perfil, despliega «Trofeos» y selecciona «Todos los trofeos» debajo de los grados. El número naranja de la derecha indica el objetivo. El de la izquierda se vuelve naranja cuando lo alcanzas.</p>

#### Cómo interpretar las fechas de los trofeos y el tiempo de juego

<p><strong>Fecha de obtención de un trofeo.</strong> Las fechas y horas usan la zona horaria de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows y el idioma elegido en el lanzador. Si cambias de zona horaria, un trofeo obtenido cerca de medianoche puede mostrar una fecha distinta.</p>

<p><strong>Fechas no disponibles.</strong> Si falta la fecha de obtención o no es válida, el campo queda en blanco. El lanzador no la sustituye por la fecha actual, la de importación del perfil ni la de publicación de una guía. Un trofeo puede figurar como obtenido sin una fecha exacta.</p>

<p><strong>Duración.</strong> Durante el primer minuto, el contador muestra los segundos. Después indica minutos y segundos y, a partir de una hora, horas y minutos completos. Un guion indica que no hay un valor válido. El intervalo entre el primer inicio y el último incluye las pausas y no mide el tiempo de juego.</p>

<p><strong>Cómo usar una guía.</strong> Compara el nombre y el requisito del trofeo con los que aparecen en el lanzador. Si sigues una guía para consola, identifica la acción y busca su asignación actual en Controles. Un enlace roto no cambia el estado local del trofeo.</p>

#### Enlaces sobre trofeos y guías de terceros

<p><strong>Guías de trofeos.</strong> Si el lanzador está en ruso, los enlaces abren <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>. En los otros siete idiomas abren la guía en inglés de <a href="https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/"><picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies</a>. Si se abre al principio de la página, busca el nombre del trofeo en inglés. La superposición del juego enlaza a <picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege en todos los idiomas.</p>

<p><strong>Condiciones de inclusión de los enlaces.</strong> Estos enlaces son informativos. El <a href="https://github.com/VasyanVC">autor de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> no tiene acuerdos publicitarios con estos sitios, no recibe comisiones por las visitas y no representa a sus responsables.</p>

<p><strong>Qué incluye el enlace.</strong> El lanzador solo abre la dirección en el navegador del sistema cuando tú lo solicitas. El enlace puede identificar un trofeo concreto, pero no incluye tu apodo, el estado de desbloqueo, la fecha y la hora, las partidas guardadas ni tus estadísticas. Puedes consultar los trofeos en local sin visitar sitios de guías.</p>

<p><strong>Políticas de sitios externos.</strong> Al abrir un enlace, el navegador se conecta al sitio elegido. Su responsable establece las condiciones de uso y las políticas de tratamiento de solicitudes y de cookies. Los autores de las guías y los demás titulares conservan los derechos sobre sus materiales. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified no controla las publicaciones, la publicidad, la disponibilidad ni la exactitud de los consejos.</p>
</details>

<details open><summary><strong>🎯 Práctica, progreso y mods previstos</strong></summary>

#### Trucos, entrenamiento y cambios en el progreso

<p>Partida. En la versión 1.02, activa un modificador de combate en Trucos y pulsa Jugar para iniciar una práctica con una partida guardada temporal y trofeos independientes. El progreso de esa sesión no se transfiere a tu partida principal. Omitir las escenas cinematográficas por sí solo no activa la práctica.</p>

<p><strong>Resultados.</strong> El nivel, el acceso a las misiones, las estrellas, las puntuaciones, los tiempos y los trofeos se guardan en el perfil seleccionado. Comprueba qué perfil está activo antes de confirmar. Usa otro perfil para hacer pruebas.</p>

<p><strong>Restablecimiento de un resultado.</strong> Si los valores anteriores se guardaron antes de la activación, el restablecimiento los recupera. Sin una instantánea, el resultado seleccionado puede volver al valor predeterminado. Restaurar una instantánea puede sustituir un resultado más reciente. Exporta antes una copia de seguridad.</p>

<p><strong>Entrenamiento.</strong> Con «Ofrecer siempre el entrenamiento» se te propondrá entrenar cada vez que entres en el menú correspondiente. Desactiva la opción para volver al comportamiento habitual. Puedes repetir el entrenamiento sin borrar tu perfil.</p>

#### Cómo se aplican los modificadores locales

<p><strong>Sin retroceso ni dispersión.</strong> En las prácticas sin conexión, usa el panel superpuesto para activar o desactivar el retroceso y la dispersión tanto al disparar desde la cadera como al apuntar con la mira.</p>

<p><strong>Operaciones.</strong> Aliados invulnerables está pensado para proteger a los aliados del daño normal. Su efecto en combate sigue sin verificarse. Los eventos programados pueden retirar personajes. Saltar vídeos se aplica a los diez vídeos de Operaciones. Las secuencias dentro del juego y los resultados de las misiones siguen visibles.</p>

<p><strong>Interruptores.</strong> El lanzador guarda los valores de los modificadores de juego en los ajustes del perfil. Al iniciar el juego, el entorno de ejecución aplica esos ajustes para cambiar su comportamiento. El efecto puede variar según el modo y según si la escena usa la mecánica correspondiente.</p>

<p><strong>Volver al modo normal.</strong> Sal de la práctica y desactiva todos los modificadores de combate, incluido Aliados invulnerables, antes de volver a pulsar Jugar. Los cambios directos en los registros del perfil se conservan. Revisa los resultados y restaura registros individuales o usa una exportación anterior si hace falta. Las operaciones de perfil no están diseñadas para modificar registros de servicios oficiales en línea.</p>

#### Modificaciones y optimización

<p><strong>Funciones disponibles actualmente.</strong> Los ajustes gráficos, el editor del HUD y los modificadores de juego integrados funcionan independientemente del futuro menú «Modificaciones». Elige un perfil y abre el panel correspondiente para cambiar los ajustes. Aún no puedes instalar complementos de terceros desde «Modificaciones».</p>

<p><strong>Qué modifican los ajustes.</strong> Los ajustes del perfil determinan cómo procesa los fotogramas el entorno de ejecución y dónde coloca el HUD. La preparación de shaders crea una caché local. Para cambiar la gamma, la escala del HUD o el suavizado de bordes, el lanzador no necesita sobrescribir los archivos del juego que has proporcionado.</p>

<p><strong>Planes para mods creados por el autor.</strong> Tengo previsto ofrecer mis mods gratis, sin exigir aportaciones. Mi intención es guardar los complementos por separado y aplicar los cambios al iniciar el juego, conservando los archivos originales que aporta el usuario. Antes de publicar los mods, documentaré los formatos de los paquetes, los pasos para activarlos y las versiones compatibles.</p>

<p>Entre las ideas para los mods figuran modos de campaña nuevos y escenas cinematográficas mejoradas. La selección definitiva sigue abierta. Tenemos previsto desarrollar los mods en paralelo con las adaptaciones a <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux y <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android. <a href="ROADMAP.md#orden-de-desarrollo-por-plataforma">Fases de desarrollo</a></p>

<p><strong>Campaña.</strong> Una idea es repetir una misión contrarreloj o con una selección limitada de armas. Antes de elegir un modo tendremos que revisar los objetivos, los puntos de control y cómo se guardan los resultados en cada perfil.</p>

<p><strong>Cinemáticas.</strong> Al mejorar la calidad del vídeo habrá que mantener sincronizados los diálogos y los subtítulos, permitir que se omitan las escenas y ofrecer la opción de volver a los vídeos originales. Ambas propuestas siguen en estudio.</p>

<p><strong>Compatibilidad y progreso.</strong> Las mejoras de rendimiento dependen de la escena, el hardware y el controlador. Haz una copia de seguridad de tu perfil antes de hacer pruebas. Desactivar un ajuste no revierte los resultados registrados, los cambios en las partidas guardadas ni los trofeos obtenidos.</p>

<p>La participación en el desarrollo y las pruebas de mis complementos es voluntaria. En el caso de estos complementos, no tengo previsto venderlos, cobrar por activarlos, ofrecer suscripciones ni conceder privilegios a quienes hagan donaciones. Para publicar un complemento de terceros en nombre del proyecto se necesita una autorización específica del autor de Reclassified.</p>
</details>

---

<sub>[↑ Volver a los ajustes del jugador](README.md#ajustes-del-jugador) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
