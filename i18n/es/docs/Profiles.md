# Perfiles, partidas guardadas y trofeos

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Profiles.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Profiles.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Profiles.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Profiles.md) **[<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](Profiles.md)** [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Profiles.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Profiles.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Profiles.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primeros-pasos) › [Todas las guías](README.md) › [🎛️ Ajustes del jugador](README.md#ajustes-del-jugador)</sub>

<sub>Estos pasos cubren las transferencias de perfil <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Los planes futuros de la plataforma no implican que los archivos de guardado se transferirán entre plataformas. · [Planes de plataforma futuros](ROADMAP.md#orden-de-desarrollo-por-plataforma)</sub>

> [!WARNING]
> **¿Perdiendo progreso?** Compruebe el jugador seleccionado y el ID del título antes de restablecer, borrar o importar cualquier cosa. Mantenga su última copia de seguridad de trabajo separada. Nunca sobreescribirlo para reproducir un bicho.

[Reanudar la configuración](#reanudar-la-configuración-del-perfil) · [Versión de conmutación](Installation.md#actualizaciones) · [Transferir el perfil a otro PC](#transferir-el-perfil-a-otro-pc) · [Compruebe la transferencia](#verificar-la-transferencia) · [Comparar las opciones de restablecimiento](#antes-de-restablecer-el-progreso) · [Informe sobre los progresos desaparecidos](#progreso-perdido)

[Entrenamiento sin conexión](#práctica-sin-conexión-y-registros-locales) · [Trofeos locales](#trofeos-locales) · [Estadísticas](PLAYER.md#por-qué-faltan-estadísticas)

## Reanudar la configuración del perfil

Durante el [primer lanzamiento](Installation.md#primer-inicio), introduzca un apodo y seleccione Siguiente. Después de que el lanzador guarde el nombre, puede reanudar la configuración desde el último paso guardado. Compruebe qué perfil está activo antes de continuar.

**¿Ver un nombre de perfil genérico?** Un jugador mayor puede haber ahorrado el progreso sin un apodo. El lanzador muestra el ID existente en línea si uno está disponible. De lo contrario, muestra Perfil en el idioma seleccionado. Cambiar el idioma o el retrato deja solo el nombre salvado. Compruebe su tiempo de juego y trofeos antes de elegir un apodo.

| Situación | Qué hacer |
| --- | --- |
| Creando tu primer jugador | Completa los pasos para este perfil. No hay ningún jugador anterior para volver a. |
| Creando otro jugador | El escribir un nombre por sí solo no crea un perfil. Seleccione Siguiente para guardarlo. Para dejar la configuración, elija Cancelar. Continuar te lleva de vuelta a la configuración. Después de dos segundos, Stop estará disponible. Descarta el perfil inacabado. Compruebe qué jugador está activo cuando regrese. |
| Volviendo a la HUD de la configuración del juego | Cerrar la lista de idiomas o Base de Datos primero. Una vez que el paso esté listo, seleccione Volver a la HUD. Si un cambio sigue siendo salvado, espera el resultado antes de regresar. |
| Inseguro si una importación terminada | Compruebe el jugador seleccionado y la lista de perfiles antes de importar de nuevo. Importar el mismo ZIP dos veces puede crear una segunda copia. |
| El lanzador no pudo confirmar una selección de archivos | Mantente en el mismo paso. Compruebe la edición, el idioma y el estado después de la configuración refresca. Si faltan los archivos, vuelva a conectar la unidad o seleccionelos de nuevo. Si los ajustes correctos ya están allí, continúe. · [edición, idioma y estado](Installation.md#5-verifica-y-juega) |
| Un entorno no ahorraba | Revisa el perfil seleccionado, prueba Guardar de nuevo y verificar el valor después de la reapertura del lanzador. Si el error regresa, informe sin adjuntar su perfil. · [reportarlo](../SUPPORT.md#soluciones-por-síntoma) |
| Mi apodo no salvó | Mantenga el perfil actual. Si el editor muestra un error, compruebe el reproductor seleccionado y el nombre mostrado después de la reapertura del lanzador. Si otros cambios de perfil también fallan, compruebe que la [instalación interna](Installation.md#primer-inicio) incluye el intérprete <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python y scripts de soporte. No reajuste el perfil para corregir un renombre fallido. |

## ¿Qué archivos necesito?

| Tema | Cómo moverlo | Qué esperar |
| --- | --- | --- |
| Jugador local | Exportar el perfil seleccionado como un ZIP privado | La exportación puede incluir archivos de guardado, ajustes, presets HUD, tiempo de juego, estadísticas y trofeos locales. |
| Juego y actualización opcional | Prepare [su edición](Setup.md) por separado | Coincide con el ID del título y la versión utilizada en el PC original. Un juego ZIP y un perfil ZIP tienen diferentes propósitos. |
| Software del sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita | Use Juego de configuración en el destino · [Configuración del juego](Installation.md#4-configura-el-software-del-sistema) | El perfil no incluye el instalador de firmware. |
| Preparación de gráficos | Comprobar la preparación de la sombra en el destino PC | Un conductor o edición de gráficos cambiado puede requerir un refresco de caché. |

<details><summary>💾 Al importar un perfil, ¿se reanuda la partida en el punto exacto en que lo exporté?</summary>

Un perfil ZIP es una copia de seguridad de los datos almacenados. No captura el juego de correr. Compare el último puesto de control guardado con el puesto de control en el destino PC. La última escena que viste pudo haber sido más tarde.

| Lo que recuerdas | Qué comparar |
| --- | --- |
| Una escena que llegaste | El último punto de control que sabes fue salvado |
| A trophy notification | La entrada en la [lista de trofeos locales](#trofeos-locales) del mismo jugador |
| Un cambio HUD | El preset guardado para el mismo modo y escena |

Si falta un puesto de control previamente guardado, proteja el perfil original antes de continuar. No vuelvas a jugar una misión para probar la pérdida. · [proteger el perfil original](#progreso-perdido)

</details>

## Transferir el perfil a otro PC

**Lo que probamos.** En un PC, el lanzador exportó un perfil de prueba, se negó a sobreescribir el ZIP, lo importó como un jugador separado y mantuvo a ese jugador seleccionado después de un reinicio. Cuando se mueve a un PC diferente, compare sus archivos de guardado y trofeos antes de eliminar el perfil original. · [compara tus archivos de guardado y trofeos](#verificar-la-transferencia)

### En el PC original

1. Terminar la sesión actual y volver al lanzador. Confirme el jugador seleccionado, ID del título y versión del juego.
2. Tenga en cuenta que puede reconocer, un preset HUD y el recuento de trofeos ganado. Mantenga las notas privadas.
3. Exportar el perfil activo a un nuevo ZIP. El lanzador sugiere un nombre de archivo atemporal. Si ese nombre de archivo ya está en uso, elija uno diferente. Mantenga las exportaciones de cada jugador separadas. Mantenga una copia lejos de la biblioteca de destino.
4. Tratar el archivo como datos personales. No está encriptado y puede incluir el nombre del jugador. Transfieralo en privado. No lo suba a <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues, Discusiones o Acciones.

### En el PC de destino

1. Confirme los requisitos de [<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Installation.md#requisitos). Prepare la edición de juego, parche si se utiliza y el software del sistema. Si el destino ya tiene progreso, vuelva primero a subir esos perfiles.
2. [Compruebe el ZIP transferido](#comprobar-el-zip-antes-de-importarlo) si tiene el original. Importe su propio perfil sin modificar ZIP a través de los controles de perfil. Juego de configuración maneja paquetes de juego por separado.
3. Compruebe que se selecciona el perfil importado. Confirme la edición antes de pulsar Play y complete cualquier preparación pendiente.

**Es normal que aparezca un número después del nombre.** La importación crea un jugador independiente. Por ejemplo, un perfil antiguo sin apodo guardado figura como `Default` en el archivo y puede aparecer como `Default (2)` después de la importación. El perfil original conserva el nombre y el progreso.

### Comprobar el ZIP antes de importarlo

<details>
<summary>¿Cambió el archivo entre PCs? Compare las dos copias sin abrirlas.</summary>

Compare la exportación original con la copia que transfirió. Dos exportaciones separadas pueden diferir incluso cuando el jugador no haya progresado.

1. En el PC original, abra <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell en la carpeta que contiene la exportación. Reemplazar `Profile.zip` con el nombre de archivo real.
2. Ejecute el mismo comando en el destino PC en la carpeta que contiene la copia transferida.
3. Compare los resultados completos en privado. El comando lee el archivo sin extraerlo o enviarlo a cualquier lugar.

```powershell
(Get-FileHash -LiteralPath '.\Profile.zip' -Algorithm SHA256 -ErrorAction Stop).Hash
```

| Resultado | Siguiente paso |
| --- | --- |
| Ambos valores coinciden | El contenido del archivo coincide. Confirme que eligió la exportación del jugador adecuado, y luego verifique el progreso importado. · [verificar el progreso importado](#verificar-la-transferencia) |
| Los valores difieren | Parar antes de importar. Mantener el original y copiarlo de nuevo bajo un nuevo nombre. Compare la nueva copia con el original. |
| Sin resultado o error | Compruebe el nombre de archivo y la carpeta y esperar a que la transferencia a terminar. Un resultado perdido no le dice nada acerca de la integridad del archivo. |

Un partido no puede decirle si la exportación original estaba completa o provenía de una fuente de confianza. Si el lanzador rechaza una copia coincidente, compruebe los requisitos de archivo. En un informe, compartir sólo coincide, difiere o no se verifica. Mantenga el ZIP, nombres de archivo, caminos y hashes privados. · [comprobar los requisitos del archivo](#si-se-rechaza-el-archivo)

</details>

## Verificar la transferencia

Utilice el PC original como referencia. Mantenlo intacto hasta que pasen todos los cheques relevantes.

| Check | Compare | Si algo difiere |
| --- | --- | --- |
| Identidad | Reproductor activo y ID del título | Seleccione el perfil esperado antes de cambiar archivos. |
| Progresos | Un guardado familiar o un puesto de control | Pare antes de crear un guardado de reemplazo. Revise la edición original y la versión. |
| - ¿Qué? | Su preset HUD guardado en el mismo modo | Compare el mismo modo y escena en el [editor HUD](PLAYER.md#editor-hud). |
| Trofeos | Cuenta ganada y una entrada conocida | Compruebe los filtros de grado y estado. Los registros locales pertenecen al jugador seleccionado. |
| Preferencias | Volumen, modo de pantalla y una unión de entrada | Compruebe el dispositivo seleccionado y si el cambio fue guardado. |

### Si se rechaza el archivo

El manifiesto registra la versión de formato, ID del título, nombre de perfil, tamaños y hashes <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. El importador revisa los archivos requeridos y rechaza las entradas duplicadas o inesperadas. Checksums no puede establecer quién creó un archivo.

Mantenga la copia rechazada separada. Compare con el ZIP original antes de exportar de nuevo. Si ambas copias coinciden y el jugador original todavía tiene el progreso esperado, hacer una exportación fresca bajo un nombre diferente. Deja el manifiesto intacto. Registre el primer error en sus propias palabras si el fallo persiste. · [Compare con el original ZIP](#comprobar-el-zip-antes-de-importarlo)

## Antes de restablecer el progreso

| Medida | Ámbito | Qué hacer primero |
| --- | --- | --- |
| Restaurar un entorno | El panel de configuración seleccionado | Utilice esto para gráficos, audio o cambios de entrada. Grabar el valor actual. |
| Reasentar los progresos realizados | Ahorra, trofeos locales, tiempo de juego, contadores y instantáneas de modificador | Exportar el jugador activo primero. Las preferencias del lanzador y los diseños HUD permanecen separados. |
| Eliminar un perfil | Todo el jugador local seleccionado | Verifique una copia de seguridad independiente. El lanzador requiere otro perfil antes de que el último pueda ser eliminado. |

Las exportaciones anteriores son archivos separados. Un reajuste de progreso no los actualizará. Mantenga la copia hecha antes del restablecimiento.

## Progreso perdido

**Pausa antes de la siguiente escritura.** Si el juego sigue ahorrando, déjalo terminar. Mantenga intacta la PC original y cualquier exportación anterior. Skip any check that could replace data.

| ¿Qué se ve mal? | Compruébalo sin escribir un nuevo guardado |
| --- | --- |
| Un puesto de control parece más antiguo. | Compare el jugador seleccionado, el ID del título y la versión del juego con su última sesión. Evite iniciar un nuevo juego en esa ranura. |
| Se detuvo una transferencia | Mantenga la ZIP rechazada sin cambios. Tenga en cuenta si el fallo ocurrió antes o después de la selección del jugador. Revisa la lista de verificación de transferencia. · [Revisar la lista de verificación de transferencia](#verificar-la-transferencia) |
| El recuento del trofeo difiere | Limpiar los filtros de grado y estatus. Compare el total ganado con el número visible en la lista. Revisar trofeos locales. · [Revise los trofeos locales](#trofeos-locales) |
| Un diseño HUD cambió | Revise el perfil, [llamado preset](PLAYER.md#editor-del-hud-favoritos-y-preajustes) y modo de juego. Si se interrumpió un guardado, vuelva a abrir el editor y compruebe el nombre del preset, los favoritos y la ubicación del panel antes de sobreescribir cualquier cosa. |

[Búsqueda de informes abiertos](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) · [Informar de un problema con una partida guardada o un perfil](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml)

<details><summary>Ejemplo de un informe que no necesita apegos</summary>

> Después de importar un perfil en un segundo PC, el mismo punto de control aparece en ambas máquinas. El original muestra 12 trofeos ganados y el jugador importado muestra 9 con ambos filtros despejados. Me detuve antes de comenzar otra sesión. La exportación original está intacta.

Incluya sólo lo que ya ha observado. Un informe no puede restaurar un guardado.

</details>

Un timetamp en blanco puede significar que no se grabó tiempo. Los archivos de guardado más antiguos pueden prefender un contador. [Lea acerca de las estadísticas desaparecidas](PLAYER.md#por-qué-faltan-estadísticas) antes de concluir que un registro desapareció.

Para una pregunta, utilice [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) cuando esté disponible.

Incluye la versión del lanzador, el ID del título, la versión del juego, el último paso exitoso y el tipo de registro afectado. Dejar los nombres de los jugadores, rutas privadas, exportaciones, archivos de guardado, claves y registros completos.

[Guía comunitaria](Community.md) · [Guía para enviar informes](Reports.md) · [Volver al README](../README.md#primeros-pasos)

## Encontrar archivos en la base de datos

Abrir juego Configuración → Base de datos para localizar archivos para una edición instalada. Elija Mostrar para un archivo o Abrir para una carpeta.

En una pequeña ventana, los botones de edición y sección vincula cada desplazamiento horizontalmente. Utilice las barras de desplazamiento o pulse Tab y Shift+Tab para moverse entre los controles. La sección resaltada sigue la carpeta o archivo enfocado.

## Progreso y trofeos

### Práctica sin conexión y registros locales

**Practicar requiere actualización de juego 1.02.** En Cheats, active al menos un modificador de combate y seleccione Play. La práctica utiliza un guardado temporal y registros de trofeos separados. Apaga cada modificador de combate antes de volver a jugar normal. Omitir los cutscenos solos deja el juego normal activo.

Las ediciones directas a su nivel, acceso a la misión, estrellas, puntajes, tiempos o trofeos persisten en el perfil seleccionado. Exporte su perfil antes de editar los registros. Un trofeo local refleja el perfil actual y no establece que un logro no fue modificado.

### Trofeos locales

Una tarjeta de trofeo que muestra 3 / 5 necesita dos pasos más. Compruebe la cerradura para ver si se ha ganado. El platino rastrea los otros 33 trofeos. La flecha bajo un trofeo bloqueado abre su guía.

El lanzador lee el catálogo de trofeos para la edición mostrada en Game setup. El progreso pertenece al perfil activo. Si la lista se ve mal, confirme la edición y el idioma y compruebe el perfil antes de reportar un trofeo perdido. · [confirmar la edición y el idioma](Installation.md#5-verifica-y-juega)

[<picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege](https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies) · [<picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies](https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/)

Los 34 trofeos <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita incluyen 18 bronce, 11 plata, cuatro oro y un platino. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified mantiene un registro separado para cada jugador local. Open Trophies, filtrar por grado o estado ganado, y luego seleccionar una entrada para sus requisitos. Una notificación aparece en el lenguaje de la interfaz. Donde hay un temporizador disponible, el lanzador lo muestra en su zona horaria <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.

Para comprobar el progreso después de una transferencia, cambiar al perfil importado y limpiar ambos filtros. Una cita perdida permanece en blanco. Los registros editados manualmente pueden afectar a la lista. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified no envía estos registros a <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.

## Guía de consulta del lanzador

<details open><summary><strong>🏆 Leyendo el progreso del trofeo y comparando las sesiones</strong></summary>

#### Progreso y guías de trofeos

<p>«Trofeos» muestra los 34 trofeos. Abre el contador para elegir un grado. Los filtros de trofeos bloqueados y obtenidos cambian la lista sin borrar registros.</p>

<p>La tarjeta muestra el progreso hacia el objetivo. Por ejemplo, 3 / 5 significa que faltan dos pasos. El candado indica si has conseguido el trofeo. Para el platino cuentan los otros 33 trofeos.</p>

<p>La flecha situada bajo la copa abre la guía del trofeo bloqueado y desaparece al conseguirlo. «Guías» abre la lista completa. La superposición utiliza las guías de <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>.</p>

<p><strong>¿Perdiendo un premio?</strong> Desplazarse sobre las cartas. Revise el mostrador de grado y seleccione la primera fila para mostrar todos los grados. Haga clic otra vez en el filtro de estado activo para aclararlo. Cambiar un filtro devuelve la lista a la parte superior.</p>

#### Cuando los resultados difieren

<p>¿Faltan asignaciones o trofeos? Comprueba el apodo del perfil, la región del juego y la distribución de controles activa. Haz una copia de seguridad del perfil antes de importar o restablecer los datos. El restablecimiento podría modificar datos útiles para el diagnóstico.</p>

<p>Si el juego salta, vuelva a reproducir la misma escena después de preparar a los shaders. Tenga en cuenta la resolución, la gorra FPS y cuando se produce la tarta. Compruebe si sucede sólo la primera vez o en cada paso. Si es seguro, compruebe si el problema sucede de nuevo después de reiniciar. En su informe de fallos, incluye la versión del lanzador, ID del título, versión de juego, pasos, resultado esperado y lo que pasó. Salir guarda, archivos de perfil y archivos de juego. · <a href="Reports.md#qué-incluir">informe de error</a></p>
</details>

<details open><summary><strong>💾 Exportaciones, reajustes y estadísticas</strong></summary>

#### Perfiles, archivos y restablecimiento

<p><strong>Perfil activo.</strong> Elige entre 27 avatares. Revise el nombre del jugador y el retrato en el lanzador y superposición. Salir del juego antes de cambiar los perfiles. Controles, imagen, audio, HUD diseños, resultados y archivos de guardado pertenecen al perfil seleccionado. Los perfiles en el mismo PC pueden utilizar archivos de juego preparados compartidos.</p>

<p><a href="#reanudar-la-configuración-del-perfil">Reanuda la configuración</a>. Al añadir otro perfil, seleccione Siguiente para guardar el nombre. Si la configuración se interrumpe después de eso, el lanzador se reanudará en el último paso guardado. Seleccione Cancelar, luego elija Continuar para reanudar la configuración o Parar para descartar el perfil inacabado. Después de importar un perfil, compruebe la lista de jugadores antes de abrir el mismo archivo nuevamente.</p>

<p><strong>Exportar e importar.</strong> Exportar crea un perfil ZIP. Elige un nuevo nombre de archivo. Los archivos existentes son dejados intactos. Puede contener preferencias personales, nombre y progreso. Mantenlo como un respaldo privado. Verifique la fuente de un archivo antes de importar y comprobar que sus archivos de guardado y presets todavía están disponibles después.</p>

<p><strong>Restablecimiento y eliminación.</strong> Al restablecer el progreso se borran los resultados del juego y los trofeos. Restablece cada ajuste desde su propio menú. Si eliminas el perfil seleccionado, se borrará todo su contenido. Crea otro perfil antes de eliminar el último.</p>

#### Contenido de un archivo de perfil

<p><strong>Selección de archivos.</strong> Al exportar, se reúnen los archivos transferibles definidos por el formato del perfil. Pueden incluir partidas guardadas, trofeos locales, ajustes, preajustes del HUD y estadísticas. El archivo del perfil no incluye la biblioteca del juego ni el instalador del software del sistema.</p>

<p><strong>Comprobaciones de importación.</strong> El ZIP contiene un manifiesto con la versión del formato, el ID del título, el nombre del perfil, los tamaños y los valores hash <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a>. Durante la importación se verifican la estructura, las entradas obligatorias y la correspondencia con el manifiesto. Se rechazan las entradas duplicadas o inesperadas.</p>

<p><strong>Privacidad del archivo.</strong> Los hashes permiten detectar diferencias respecto al manifiesto. No autentican al autor ni ocultan el contenido. El ZIP exportado no está cifrado. Antes de transferir un perfil, comprueba quién puede acceder al destino y a sus copias de seguridad.</p>

#### Qué ocurre al restablecer el progreso

<p><strong>Datos afectados.</strong> Un reinicio afecta a los archivos de guardado, registros de trofeos, instantáneas locales de trampa, tiempo de juego y mostradores de combate para el perfil activo. Confirme el jugador seleccionado primero.</p>

<p><strong>Datos que se conservan.</strong> Restablecer el progreso no afecta a los archivos de configuración del lanzador ni a los de distribución del HUD. Para restablecer los gráficos, el sonido o los controles, usa el panel de ajustes correspondiente.</p>

<p><strong>Datos restantes.</strong> Al restablecer el progreso, los registros anteriores pueden trasladarse a una carpeta interna de copias de seguridad del perfil. Esta función no borra los datos del disco de forma segura. Los archivos exportados por separado se conservan en las ubicaciones elegidas.</p>

#### Tiempo de juego y estadísticas

<p><strong>Historial de inicios del juego.</strong> El lanzador muestra el tiempo total de juego y el primer y el último inicio registrados. Es posible que no se contabilice el tiempo que jugaste en otro dispositivo o antes de que comenzara el registro.</p>

<p><strong>Total combinado.</strong> Las estadísticas de combate combinan eventos registrados en distintos modos, como eliminaciones, disparos a la cabeza, uso de equipo y desplazamientos. Un total y su desglose pueden contar los mismos eventos. No los sumes.</p>

<p><strong>Límites.</strong> Algunos valores solo se actualizan cuando se producen nuevos eventos en el juego. Las partidas guardadas antiguas pueden carecer de los contadores necesarios para reconstruir todo el historial. Los restablecimientos y los resultados modificados pueden afectar a las comparaciones.</p>
</details>

<details open><summary><strong>📅 Fechas de los trofeos y guías externos</strong></summary>

#### Colección de trofeos y estado de cada uno

<p>La notificación muestra su atajo de superposición actual a la derecha. Úsalo para abrir el panel, luego selecciona Trophies para revisar el premio.</p>

<p><strong>Colección.</strong> Abre Trofeos con el perfil activo y filtra por estado y grado. Si no encuentras un trofeo, comprueba primero los filtros y el perfil.</p>

<p><strong>Registros locales.</strong> El estado de desbloqueo y las fechas y horas corresponden al perfil actual. Los trucos pueden modificar la lista. Un trofeo local no demuestra que se haya completado el objetivo sin modificaciones y no se sincroniza con ninguna cuenta oficial.</p>

<p>En el perfil, despliega «Trofeos» y selecciona «Todos los trofeos» debajo de los grados. El número naranja de la derecha indica el objetivo. El de la izquierda se vuelve naranja cuando lo alcanzas.</p>

#### Cómo interpretar las fechas de los trofeos y el tiempo de juego

<p><strong>Cuando te ganaste un trofeo.</strong> Las fechas y los tiempos utilizan la zona horaria <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows y el idioma que seleccionó en el lanzador. Si cambia las zonas horarias, un trofeo ganado cerca de la medianoche puede mostrar una fecha diferente.</p>

<p><strong>Fechas no disponibles.</strong> Si falta la fecha de obtención o no es válida, el campo queda en blanco. El lanzador no la sustituye por la fecha actual, la de importación del perfil ni la de publicación de una guía. Un trofeo puede figurar como obtenido sin una fecha exacta.</p>

<p><strong>Duración.</strong> Durante el primer minuto, el contador muestra los segundos. Después indica minutos y segundos y, a partir de una hora, horas y minutos completos. Un guion indica que no hay un valor válido. El intervalo entre el primer inicio y el último incluye las pausas y no mide el tiempo de juego.</p>

<p><strong>Cómo usar una guía.</strong> Compara el nombre y el requisito del trofeo con los que aparecen en el lanzador. Si sigues una guía para consola, identifica la acción y busca su asignación actual en Controles. Un enlace roto no cambia el estado local del trofeo.</p>

#### Enlaces sobre trofeos y guías de terceros

<p><strong>Guías de trofeos.</strong> En el lanzador, los enlaces rusos abren <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>. Los otros siete idiomas abren la guía inglesa en <a href="https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/"><picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies</a>. Si el guía se abre en la parte superior, busque el nombre del trofeo inglés. La superposición en el juego se vincula a <picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege en todos los idiomas.</p>

<p><strong>Condiciones de inclusión de los enlaces.</strong> Estos enlaces son informativos. El autor de <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> no tiene acuerdos publicitarios con estos sitios, no recibe comisiones por las visitas y no representa a sus responsables.</p>

<p><strong>Qué incluye el enlace.</strong> El lanzador solo abre la dirección en el navegador del sistema cuando tú lo solicitas. El enlace puede identificar un trofeo concreto, pero no incluye tu apodo, el estado de desbloqueo, la fecha y la hora, las partidas guardadas ni tus estadísticas. Puedes consultar los trofeos en local sin visitar sitios de guías.</p>

<p><strong>Políticas de sitios externos.</strong> Al abrir un enlace, el navegador se conecta al sitio elegido. Su responsable establece las condiciones de uso y las políticas de tratamiento de solicitudes y de cookies. Los autores de las guías y los demás titulares conservan los derechos sobre sus materiales. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified no controla las publicaciones, la publicidad, la disponibilidad ni la exactitud de los consejos.</p>
</details>

<details open><summary><strong>🎯 Práctica, progreso y modalidades planificadas</strong></summary>

#### Trucos, entrenamiento y cambios en el progreso

<p><strong>Jugabilidad.</strong> En 1.02, active un modificador de combate en Cheats y seleccione Play para empezar a practicar con un guardado temporal y trofeos separados. El progreso de esa sesión no se transfiere a su guardado principal. Omitir los recortes por sí solos no comienza una sesión de práctica.</p>

<p><strong>Resultados.</strong> El nivel, el acceso a las misiones, las estrellas, las puntuaciones, los tiempos y los trofeos se guardan en el perfil seleccionado. Comprueba qué perfil está activo antes de confirmar. Usa otro perfil para hacer pruebas.</p>

<p><strong>Restablecimiento de un resultado.</strong> Si los valores anteriores se guardaron antes de la activación, el restablecimiento los recupera. Sin una instantánea, el resultado seleccionado puede volver al valor predeterminado. Restaurar una instantánea puede sustituir un resultado más reciente. Exporta antes una copia de seguridad.</p>

<p><strong>Entrenamiento.</strong> Con «Ofrecer siempre el entrenamiento» se te propondrá entrenar cada vez que entres en el menú correspondiente. Desactiva la opción para volver al comportamiento habitual. Puedes repetir el entrenamiento sin borrar tu perfil.</p>

#### Cómo se aplican los modificadores locales

<p><strong>Sin retroceso ni dispersión.</strong> En las prácticas sin conexión, usa el panel superpuesto para activar o desactivar el retroceso y la dispersión tanto al disparar desde la cadera como al apuntar con la mira.</p>

<p><strong>Operaciones.</strong> Los aliados invulnerables están destinados a proteger a los aliados de los daños comunes. Su efecto en el combate todavía necesita verificación. Los eventos con scripts pueden eliminar caracteres. Skip videos se aplica a los diez videos de Operaciones. Las secuencias del juego y los resultados de la misión siguen siendo visibles.</p>

<p><strong>Interruptores.</strong> El lanzador guarda los valores de los modificadores de juego en los ajustes del perfil. Al iniciar el juego, el entorno de ejecución aplica esos ajustes para cambiar su comportamiento. El efecto puede variar según el modo y según si la escena usa la mecánica correspondiente.</p>

<p><strong>Volviendo a la obra normal.</strong> Exit practice and turn off all combat modifiers, including Invulnerable allies, before selecting Play again. Continúan las ediciones directas a los registros de perfiles. Revisar los resultados y restaurar los registros individuales o utilizar una exportación anterior según sea necesario. Las operaciones de perfil no están destinadas a modificar los registros oficiales de servicio en línea.</p>

#### Modificaciones y optimización

<p><strong>Funciones disponibles actualmente.</strong> Los ajustes gráficos, el editor del HUD y los modificadores de juego integrados funcionan independientemente del futuro menú de modificaciones. Elige un perfil y abre el panel correspondiente. Este menú todavía no permite instalar complementos de terceros.</p>

<p><strong>Qué modifican los ajustes.</strong> Los ajustes del perfil determinan cómo procesa los fotogramas el entorno de ejecución y dónde coloca el HUD. La preparación de shaders crea una caché local. Para cambiar la gamma, la escala del HUD o el suavizado de bordes, el lanzador no necesita sobrescribir los archivos del juego que has proporcionado.</p>

<p><strong>Planes para mods creados por el autor.</strong> Tengo previsto ofrecer mis mods gratis, sin exigir aportaciones. Mi intención es guardar los complementos por separado y aplicar los cambios al iniciar el juego, conservando los archivos originales que aporta el usuario. Antes de publicar los mods, documentaré los formatos de los paquetes, los pasos para activarlos y las versiones compatibles.</p>

<p>Las ideas para mods incluyen nuevos modos de campaña y mejores recortes. La selección final sigue abierta. Planeamos desarrollar mods junto a los puertos <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux y <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android. <a href="ROADMAP.md#orden-de-desarrollo-por-plataforma">Fases de desarrollo</a></p>

<p><strong>Compatibilidad y progreso.</strong> Las mejoras de rendimiento dependen de la escena, el hardware y el controlador. Haz una copia de seguridad de tu perfil antes de hacer pruebas. Desactivar un ajuste no revierte los resultados registrados, los cambios en las partidas guardadas ni los trofeos obtenidos.</p>

<p>La participación en el desarrollo y las pruebas es voluntaria. No tengo previsto vender mis complementos, cobrar por activarlos, ofrecer suscripciones ni conceder privilegios a quienes hagan donaciones. Para publicar un complemento de terceros en nombre del proyecto se necesita una autorización específica del autor de Reclassified.</p>
</details>

---

<sub>[↑ Volver a los ajustes del jugador](README.md#ajustes-del-jugador) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
