# Ayuda

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../SUPPORT.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/SUPPORT.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/SUPPORT.md) [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/SUPPORT.md) **[<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](SUPPORT.md)** [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/SUPPORT.md) [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/SUPPORT.md) [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/SUPPORT.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#primeros-pasos) › [Todas las guías](docs/README.md) › [🛟 Solución de problemas](docs/README.md#solución-de-problemas)</sub>

[Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Buscar informes existentes](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) · [Seguir mis informes](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [Qué incluir](docs/Reports.md#qué-incluir)

[Límites conocidos y pruebas pendientes](docs/Feedback.md#límites-conocidos-y-pruebas-pendientes) · [Mejoras recientes](docs/Feedback.md#mejoras-recientes-que-conviene-comprobar) · [Proponer una mejora](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

[Verificar una corrección anunciada](docs/Reports.md#verificar-una-corrección-anunciada) · [Preguntas frecuentes](#preguntas-frecuentes) · [Debates de la comunidad](docs/Community.md) · [Elegir un formulario de incidencias](#elegir-un-formulario-de-incidencias) · [Seguridad](SECURITY.md)

## Soluciones por síntoma

| ¿Qué salió mal? | Primeros pasos |
| --- | --- |
| No puedo seleccionar Play | [Comprobar el motivo del bloqueo](#por-qué-está-bloqueado-el-botón-jugar) · [Error de importación o de firmware](#informes-sobre-la-configuración) |
| El lanzador está en blanco o el juego no abrirá | [Comprobar la primera ventana](#problemas-de-inicio-y-pantallas-negras) |
| La imagen se ve mal. | [Imagen borrosa, contornos brillantes o recortes](#comprobaciones-visuales) · [Movimiento irregular](docs/PLAYER.md#gráficos-y-rendimiento) |
| Un botón se comporta inesperadamente | [Entradas duplicadas o cambios en las indicaciones](#entradas-duplicadas-y-cambios-en-las-indicaciones-en-pantalla) · [Detección del mando](#comprobaciones-de-los-dispositivos-de-entrada) |
| El sonido se pierde o se sale de la sincronización | [Diálogos, vídeos y cortes de sonido](#sonido-y-vídeos) · [Corrección del retardo de audio](docs/PLAYER.md#corrección-del-retardo-de-audio) |
| Parece que falta un progreso. | [Comprobar tu perfil antes de volver a guardar](docs/Profiles.md#progreso-perdido) |

## Encontrar una respuesta

| Pregunta | Guía |
| --- | --- |
| ¿Hay una descarga? | [Disponibilidad y FAQ](#preguntas-frecuentes) |
| ¿Qué edición necesito? | [Buscar tu idioma, el ID del título y la versión](docs/Editions.md#buscar-un-idioma-del-juego) |
| ¿Por qué el lanzador y el juego utilizan diferentes idiomas? | [Comprobar los dos ajustes de idioma](docs/Editions.md#qué-ajuste-de-idioma-debo-cambiar) |
| ¿Por qué el lanzador compila los shaders? | [Código de juego y preparación de gráficos](docs/TECHNOLOGY.md#qué-se-compila-en-mi-pc) |
| ¿Cómo puedo importar una copia? | [Instalación y software del sistema](docs/Installation.md) |
| La configuración paró mientras yo estaba creando un jugador | [Reanudar o cancelar la configuración del perfil](docs/Profiles.md#reanudar-la-configuración-del-perfil) |
| Mi apodo está desaparecido o un renombre falló | [Revise el nombre guardado y las herramientas de perfil](docs/Profiles.md#reanudar-la-configuración-del-perfil) · [Informar de un problema con el perfil](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) |
| ¿Necesito una versión nueva, un parche de juego o un firmware? | [Identificar la actualización y proteger tus partidas guardadas](docs/Installation.md#actualizaciones) |
| ¿Por qué la lista de partidarios está vacía o fuera de la fecha? | [Comprobar el panel de colaboradores y su conexión](#panel-de-colaboradores) |
| ¿Puedo mantener los pasos de configuración fuera de línea? | [Obtener la lista de comprobación y un informe en blanco](docs/Setup.md#crear-una-única-lista-de-comprobación) |
| ¿Cómo me mudo a otro PC? | [Transferir un jugador](docs/Profiles.md#transferir-el-perfil-a-otro-pc) · [Comprobar el ZIP](docs/Profiles.md#comprobar-el-zip-antes-de-importarlo) · [Verificar el progreso](docs/Profiles.md#verificar-la-transferencia) |
| ¿Un reinicio eliminará mi diseño HUD? | [Comparar las opciones de restablecimiento](docs/Profiles.md#antes-de-restablecer-el-progreso) |
| ¿Dónde están mis salvas y trofeos? | [Perfiles y copias de seguridad](docs/Profiles.md) |
| ¿Cómo cambio la unión de superposición? | [Superposición durante la partida](docs/PLAYER.md#superposición-durante-la-partida) |
| ¿Qué significan los números de rendimiento? | [Metodología de las pruebas de rendimiento](docs/Performance.md) |
| ¿Dónde está un escenario? | [Filtrar el índice de configuración](docs/Settings.csv) |
| ¿Qué características están planificadas? | [Hoja de ruta del desarrollo](docs/ROADMAP.md) |

## Elegir un formulario de incidencias

Buscar problemas por síntoma primero. Añada el ID del título y la versión del juego si los conoce. Seleccione Nuevo problema y elija el formulario de emparejado. Si no puede acceder a Problemas, mantenga un borrador local. Deje fuera información personal.

| ¿Qué pasó? | Formulario | Lo que más ayuda |
| --- | --- | --- |
| Falta un guardado, trofeo o perfil | [Partidas guardadas y perfiles](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) | [Comprueba antes de escribir nuevos datos](docs/Profiles.md#progreso-perdido) |
| Un accidente, congelamiento u otra falla | [Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) | [Primeros síntomas y reporte seguro](docs/Reports.md) |
| Una guía está mal o un enlace está roto | [Comentarios sobre la documentación](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) | Página, encabezamiento y corrección propuesta |
| Importación, cheques o lanzamiento no pueden terminar | [Configuración del juego y primer inicio](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) | [Primer paso sin éxito](#informes-sobre-la-configuración) y formato fuente |
| Idioma equivocado, traducción o falta de caracteres | [Problema de idioma o de texto](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) | [Revisar idioma y edición](docs/Feedback.md#informar-de-un-problema-de-idioma) |
| El sonido cae o una película se cae fuera de la sincronización | [Reproducción de audio y vídeo](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) | [Identificar la escena y la salida](#sonido-y-vídeos) |
| Un dispositivo, encuadernado o rápido se comporta incorrectamente | [Controles e informe de dispositivos](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) | Compruebe las etapas de entrada y describir la primera diferencia · [Comprobar las etapas de procesamiento de la entrada](#comprobaciones-de-los-dispositivos-de-entrada) |
| Una escena, icono o menú se ve mal | [Defecto gráfico o del HUD](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) | [Comprobaciones visuales](#comprobaciones-visuales) y escena exacta |
| Midió dos configuraciones. | [Comparación del rendimiento](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) | [Mismo escenario y condiciones de muestreo](docs/Comparison.md) |
| Una característica dejó de funcionar después de una actualización | [Regresión después de una actualización](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) | [Última versión que funciona y primera que falla](docs/Comparison.md#cuando-una-versión-presenta-una-regresión) |
| Usted está compartiendo un resultado de prueba estructurado | [Informe de prueba de versión privada](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) | Pasos y comportamiento esperado |
| Falta una tarea o es difícil | [Solicitud de una nueva función](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | [Necesidad del jugador y resultado verificable](#solicitudes-de-nuevas-funciones) |

Si un defecto gráfico es también una regresión, archiva un informe de regresión e incluye los controles visuales. Cualquier persona con acceso al repositorio puede leer problemas, comentarios y archivos adjuntos. Describir el problema sin compartir archivos de esa versión. Para informes delicados, siga la [política de seguridad](SECURITY.md).

## Informes sobre la configuración

Utilice su propio juego legalmente adquirido y el [software oficial del sistema <picture><img src="../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita sin modificar](docs/Installation.md#4-configura-el-software-del-sistema). El objetivo es 3.74 o más tarde. Esta versión acepta sólo 3.74. Si un PUP falla la verificación, reporte la versión y si el tamaño del archivo y <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 coinciden. Mantenga el archivo privado.

Comience con la [lista de verificación para su edición](docs/Setup.md). Informe el primer paso que falló, incluso si el síntoma final es un botón de juego no disponible.

### ¿Por qué está bloqueado el botón Jugar?

La cerradura se aclara cuando el lanzador reconoce tanto el software del juego como el sistema y termina la preparación de la sombra. Comprueba las dos filas debajo de Play en orden.

| ¿Qué ves? | Siguiente paso | Si todavía falla |
| --- | --- | --- |
| Juego de configuración es incompleto | Revise el juego base y el software opcional de parche y sistema por separado. Después de añadir archivos o elegir un idioma, seleccione Comprobar y aplicar. Sin cambios pendientes, use Check. · [juego base y parche opcional](docs/Installation.md#3-importa-el-juego) · [software de sistema](docs/Installation.md#4-configura-el-software-del-sistema) | Nombre el indicador fallido. Para las importaciones, incluya el formato, los IDs de título y el espacio libre en las unidades temporales y bibliotecarias. |
| El lanzador no puede confirmar el resultado | Espere a que el estado refresque. Revise el perfil activo y guarde la selección antes de repetir la acción. · [perfil activo y selección guardada](docs/Profiles.md#reanudar-la-configuración-del-perfil) | Si el mismo paso te bloquea de nuevo, reporta la última acción y el mensaje que viste. |
| La carpeta de software del sistema existe pero la configuración todavía pide un PUP | [Reinstalar desde <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony o seleccionar el 3.74 PUP original](docs/Installation.md#4-configura-el-software-del-sistema). El lanzador comprueba tres archivos requeridos dentro de la instalación. | Mantenga la carpeta existente. Reporte la versión del lanzador, qué método utilizó y el mensaje en pantalla. Omitir rutas locales. |
| La configuración es completa y la preparación de la sombra está disponible | Comience la preparación del tono. Un cambio de piloto o edición puede requerir otro pase. · [cambio de controlador o de edición](docs/Installation.md#actualizaciones) | Tenga en cuenta el GPU, conductor y el último progreso visible. |
| La preparación de Shader está funcionando y su botón está deshabilitado | Deje que el pase actual termine. El botón permanece desactivado mientras el trabajo está en progreso. | Si el progreso se detiene, incluye cuánto tiempo se mantuvo la pantalla sin cambios y si el lanzador respondió. |
| <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows reporta error 183 durante la preparación | Compruebe si una biblioteca recientemente conmovida o una unidad externa está disponible. Preserve archivos existentes y enlaces de carpetas. Un objetivo perdido para una carpeta de captura opcional ya no debe bloquear Play. | Informe el problema de configuración en preparación de Shader. Incluya el código de error y el último paso que funcionó. Redactar caminos personales. · [Informar del problema de configuración](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Ambas filas están completas pero el bloqueo permanece | Compruebe la edición y la versión activas antes de cambiar cualquier configuración. | Informe ambos estados de fila y cualquier mensaje cerca de Play. |
| El juego está desbloqueado pero el juego nunca aparece | Observe si se abre una ventana y si escucha el sonido. | Encuentra el síntoma de puesta en marcha. · [Encontrar el síntoma de inicio de juego](#problemas-de-inicio-y-pantallas-negras) |

Problemas de uso → Nueva edición → Juego de configuración y primer lanzamiento si Problemas está disponible. Si la importación se detuvo antes de la detección, elija Desconocido. No enviar archivos, caminos completos, cuentas o registros. Para un error en la lista de verificación en sí, elija la retroalimentación de la documentación.

### Problemas de inicio y pantallas negras

**¿Qué ventana viste por última vez?** Una pantalla negra sola no nos dice si el juego se estrelló. Use el partido más cercano a continuación. Si una versión anterior funcionó en las mismas condiciones, reporte una regresión en lugar de abrir dos temas. · [informar de una regresión](docs/Reports.md#funcionaba-antes)

| Lo que has observado | Qué comprobar o incluir | Dónde informarlo |
| --- | --- | --- |
| 🪟 El lanzador se abre pero sus menús nunca aparecen | Revise el requisito [<picture><img src="../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2](docs/Installation.md#requisitos). Mencione si aparecieron controles de lanzadores. | Configuración → Lanzamiento ventana o menús · [Instalación](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| 📂 <picture><img src="../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ reporta archivos perdidos, o los perfiles dejan de cargar después de un movimiento | Comienza desde la instalación original y completa. La carpeta de vista previa por sí sola no puede cargar un reproductor. Mantenga intactos sus perfiles y copias de seguridad. Mencione qué carpeta se movió, sin compartir un camino personal. | Configuración → Lanzamiento ventana o menús · [Instalación](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| ▶️ El juego estaba disponible, pero no apareció la ventana del juego | Tenga en cuenta el último mensaje bajo Play y si el lanzador se mantuvo abierto o devuelto. | Configuración → Jugar o primera ventana · [Instalación](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| 🔊 La ventana del juego se mantiene negra, pero el sonido o la retroalimentación del menú continúa | Tenga en cuenta lo que pueda oír, si alguna vez ha visto una imagen, y el modo GPU y el modo de visualización en uso. | [Gráficos](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) → Pantalla negra con sonido o retroalimentación de entrada |
| ⏳ La primera ventana permanece en blanco sin señal clara de progreso | Dale el tiempo aproximado que esperaste. Si el audio fue apagado, dilo. | Configuración → Jugar o primera ventana · [Instalación](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| 🚪 La ventana del juego se cerró inesperadamente | Identifique la última pantalla que vio y si el lanzador regresó. Incluya cualquier mensaje de error corto y redactado. | [Bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) → Crash o salida inesperada |

<sub>[Buscar informes anteriores sobre pantallas negras](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22black+screen%22+sort%3Aupdated-desc) · [Comprobar un problema durante un vídeo](#sonido-y-vídeos) · [Guardar un informe sin conexión](docs/Community.md#plantilla-de-informe)</sub>

*Ejemplo* · “He seleccionado Play. La ventana del juego se mantuvo negra durante unos 30 segundos. Podía escuchar música de menú y un sonido cuando moviera la selección. La ventana se mantuvo abierta.

Una observación es suficiente. No navegar los menús ciegamente, restablecer su perfil, o eliminar ahorra para reproducir el problema.

## Comprobaciones de los dispositivos de entrada

Utilice un perfil de prueba separado si necesita cambiar una configuración de trabajo. Grabar la versión y, si se sabe, el ID del título y la versión del juego. Elija No aplicable si no selecciona un juego o Desconocido si la detección falló. Si el formulario tiene una sola opción para ambos, seleccione y explique dónde se detuvo.

| Etapa | Qué hacer para comprobar | Qué incluir |
| --- | --- | --- |
| Detector | ¿El programa del lanzador ve el dispositivo antes de jugar? | Indica el modelo, la conexión y cualquier programa que reasigne los controles. Omite los identificadores de los dispositivos. |
| Asignación | ¿La acción guardada coincide con tu entrada? | Modo activo, acción asignada y si sobrevive a un reinicio. |
| Prompt | ¿Funciona la acción mientras aparece el símbolo equivocado? | Distribución de símbolo seleccionada, lenguaje y último dispositivo activo. |
| Superposición | ¿La pista coincide con el atajo asignado? | Revise el perfil activo y utilice una tecla o botón del controlador. Los botones del ratón y los ejes del palo no pueden cambiar la tapa. |
| Reacción | ¿Funciona una acción sin su respuesta física esperada? | Describir la vibración o el movimiento por separado. La detección por sí sola no confirma ninguno. |

Para un símbolo incorrecto con una acción de trabajo, utilice Controles e informe del dispositivo. Para un icono seleccionado correctamente que se corta o dibuja en el lugar equivocado, utilice Gráficos o defecto HUD. Si una versión anterior funciona, use una regresión después de un informe de actualización e incluya los detalles de la entrada.

[Ajustes de control](docs/PLAYER.md#controles) · [Dispositivos verificados](docs/PLAYER.md#controles-en-la-versión-de-prueba) · [Índice de configuración](docs/Settings.csv)

### Entradas duplicadas y cambios en las indicaciones en pantalla

En un menú con varias filas, toque una dirección una vez y libere. Mantenga la ventana en foco y deje el ratón quieto. Vea la selección y los símbolos del botón por separado.

| ¿Qué ves? | Siguiente cheque |
| --- | --- |
| La selección se mueve dos veces | Repita con un solo toque de teclado en el mismo menú. Tenga en cuenta qué dispositivo repite y si sucede en el lanzador, el juego o ambos. |
| Una prensa activa dos acciones diferentes | En [Controles](docs/PLAYER.md#controles), compare las dos asignaciones en el perfil activo. Si utiliza un remapper, compruebe si también envía una tecla de teclado. |
| La selección se mueve una vez, pero los símbolos cambian | En Auto, prueba el teclado y el controlador a su vez. Se espera un cambio después de cambiar los dispositivos. Tenga en cuenta si los símbolos cambian de nuevo mientras que el otro dispositivo está ocioso. |
| La acción funciona pero el símbolo permanece equivocado | Compare el diseño del símbolo seleccionado con el prompt. Deje el enlace de trabajo en su lugar. |

[Buscar informes sobre los controles](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Ainput+sort%3Aupdated-desc) · [Informar de un problema con los controles](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

<details><summary>Copiar una breve comparación en un problema o seguimiento</summary>

```text
Compilación y menú o escena:
Dispositivo, conexión y software de asignación de controles:
Una pulsación en el mando:
Una pulsación en el teclado:
Símbolos antes y después:
```

Si no pudiste realizar una comparación, indica "sin probar". Omite los nombres de los perfiles y los identificadores de los dispositivos.

</details>

### Comprobaciones del mando

**Un botón, tres observaciones.** En un menú se puede utilizar con seguridad, note el botón físico, la acción asignada en [Controles](docs/PLAYER.md#controles), y lo que realmente sucedió. Si la acción es correcta pero el icono difiere, registre el diseño del símbolo. Si una sola prensa se mueve dos veces, compruebe las entradas dobles primero. · [dobles entradas](#entradas-duplicadas-y-cambios-en-las-indicaciones-en-pantalla)

**Búsqueda de informes anteriores** · [<picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22DualSense%22+sort%3Aupdated-desc) · [<picture><img src="../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Steam Input](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Steam+Input%22+sort%3Aupdated-desc) · [<picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Bluetooth%22+sort%3Aupdated-desc) · [Vibración](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Vibration%22+sort%3Aupdated-desc)

Estas búsquedas incluyen temas cerrados. Una mención de un dispositivo en un informe no dice nada sobre el soporte oficial.

<details><summary>Mi controlador es detectado pero una característica falla</summary>

Empieza con un botón que ya usas. Comprueba si responde en el lanzador y durante el juego. Si sólo un aviso se ve mal, registre el diseño del símbolo activo antes de cambiarlo.

| Síntoma | Una comparación útil |
| --- | --- |
| Una sola prensa se mueve dos veces. | Si usas un remapper y puedes detenerlo de forma segura, compara la misma acción del menú con sólo una ruta de entrada activa. Restaurar la configuración original después. |
| No hay vibración | Con el lanzador en foco, prueba vibración de prueba una vez a una baja fuerza por encima de cero. ¿Se perdió el botón, discapacitado o disponible? Informar el tipo de conexión, luego describir un evento en el juego por separado. Deténgase si el efecto es incómodo. · [Probar la vibración](docs/PLAYER.md#mando-palancas-movimiento-y-vibración) |
| Motion está desaparecido. | Reportar movimiento por separado de los botones ordinarios. Un controlador puede exponer botones a través de una capa de mapeo sin exponer sus sensores. |
| Sólo una conexión funciona | Si ya usas USB y <picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth, compara la misma acción en la misma versión y perfil. Deje las conexiones sin probar en blanco en sus notas. |

**Ejemplo** · <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense sobre USB. El mismo botón funciona en el lanzador y en el juego. Con la ventana enfocada, la acción funciona, pero no siento vibración. No he probado <picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth.

</details>

[Informar de un problema con los controles](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [Compartir una prueba exitosa](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml)

## Sonido y vídeos

Mantenga la reproducción a un nivel cómodo. Describa el primer cambio que notó. No se necesita la grabación.

<details><summary>🎧 El sonido desapareció después de cambiar los dispositivos</summary>

Compruebe qué salida seleccionó <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Tenga en cuenta si otras aplicaciones todavía juegan a través de él y si el cambio sucedió antes o después de Play. Si el lanzador previsualiza y el juego utiliza diferentes salidas, describa cada uno por separado.

**Después de conectar o desconectar los auriculares**, abra el audio en la sobrepuesta. Refresca la lista con las flechas circulares. Auto sigue la salida predeterminada durante el juego. Seleccione un dispositivo por nombre para seguir usándolo. En Volume Mixer, compruebe la salida del juego, volumen y estado mudo para ese dispositivo. [Más acerca de la salida y el tiempo](docs/PLAYER.md#audio-muestras-y-sincronización)

*Ejemplo* · “Cambié de altavoces a un auricular <picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth durante una película. Otras aplicaciones utilizaron el auricular. La película se calló, pero el siguiente menú tenía sonido”.

[Informar de un problema de audio](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) · [Comprobar los ajustes de audio](docs/PLAYER.md#sonido-y-sincronización)

</details>

| Observación | Check before reporting |
| --- | --- |
| El diálogo es silencioso pero la música juega | Compruebe los niveles de master y diálogo por separado. Identificar el idioma de juego seleccionado y el ID del título. |
| Una muestra de menú difiere de una misión | La muestra de voz es rusa en la interfaz rusa y en inglés de otro modo. El diálogo en el juego depende de la edición y del idioma de juego seleccionado. Para texto incorrecto, utilice la retroalimentación del idioma. · [comentarios sobre el idioma](docs/Feedback.md#informar-de-un-problema-de-idioma) |
| La música de pantalla casera es silenciosa | Compruebe el registro, el altavoz y el volumen en el reproductor de menús. Si el jugador está oculto, cierre el menú de perfil y agrande la ventana. Si un dash reemplaza el porcentaje de volumen, seleccione el registro para volver a entrar. · [reproductor del menú](docs/PLAYER.md#música-del-menú) |
| Sólo una película suena diferente | Una banda sonora puede ser premixed. Tenga en cuenta si el audio de juego es normal antes y después de la película. |
| El sonido es consistentemente temprano o tarde | Pruebe la corrección de demora de audio. Si esto comenzó después de cambiar salidas, registre el tipo de salida y el valor original en ms. · [Corrección del retardo de audio](docs/PLAYER.md#corrección-del-retardo-de-audio) |
| Una película comienza en sincronía y derivas | Compare el comienzo y el final de la misma película. Observe cuando la brecha se hace evidente y si persiste cuando el juego se reanudará. |
| Grietas sonoras o cortes fuera | Mantenga el retraso sin cambios. Tenga en cuenta si el discurso, la música y los efectos se rompen juntos. Comprueba si la imagen también se tambalea en ese momento usando la vista de ajuste de fotograma. · [frame pacing view](docs/PLAYER.md#gráficos-y-rendimiento) |

[Buscar informes abiertos sobre la reproducción](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aaudio-video+sort%3Aupdated-desc) · [Ajustes de audio](docs/PLAYER.md#sonido-y-sincronización) · [Enviar un informe sobre la reproducción](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

Si una versión anterior funciona, utilice el [formulario de regresión](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) una vez e incluya los detalles de audio allí.

## Comprobaciones visuales

Revisita la misma vista en un perfil de prueba. Mantenga la cámara quieta y cambie un ajuste a la vez. Registre el valor original para que pueda restaurarlo.

| ¿Qué ves? | Una comparación para hacer |
| --- | --- |
| La escena se ve suave pero la superposición es afilada | Mantenga el tamaño de la ventana fijo. Compare dos configuraciones de resolución de Render adyacentes en un borde distante. Tenga en cuenta si el detalle cambia y comprobar los tiempos por fotograma. · [tiempos de fotograma](docs/PLAYER.md#gráficos-y-rendimiento) |
| Contornos brillantes rodean objetos | Con <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR apagado, establecer <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS afilado a cero y comparar el mismo borde. Mantener anti-aliasing sin cambios. |
| <picture><img src="../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA o afilado está bloqueado | Apaga [<picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](docs/PLAYER.md#amd-fsr) para ajustar esos controles. |
| Moving objects leave trails | Compare el mismo movimiento de cámara en Calidad, Native AA y con <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR apagado. Mantenga el tamaño de salida y la tapa de fotograma fijo. |
| El lanzador pide una versión <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR | Elija 3.1.6 o 2.3.4 en Gráficos incluso si <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR está apagado. Ahorre y verifique la preparación del tono. |
| Una etiqueta HUD se ejecuta fuera de la pantalla | En el [editor HUD](docs/PLAYER.md#editor-hud), seleccione el modo y la escena de juego. Compare la vista previa con el mismo evento en juego. Tenga en cuenta el borde recortado, el lenguaje y el diseño de símbolos. |
| Sólo la superposición se corta. | Haga doble clic en el borde derecho de la capa superior para restaurar su ancho al 100%. El monitor de rendimiento tiene su propio ajuste de tamaño. · [borde derecho de la superposición](docs/PLAYER.md#superposición-durante-la-partida) |
| Toda la foto está rota. | Mantenga la resolución fija y compare las vistas de pantalla completa y ventana. Grabar la resolución de salida y qué bordes faltan en cada vista. |

Informe un número de gráficos o HUD con la versión, versión de juego, GPU, controlador y los dos valores que comparó. Si un botón funciona pero muestra el símbolo equivocado, siga los [cheques de entrada](#comprobaciones-de-los-dispositivos-de-entrada). · [Informar de un problema gráfico o del HUD](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml)

## Panel de colaboradores

Open Supporter board en la pantalla de inicio. En una ventana más grande, la tabla ya es visible. Puedes jugar sin una cuenta <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty o una contribución.

| ¿Qué ves? | Qué hacer |
| --- | --- |
| Carga de partidarios... | El lanzador todavía está esperando la primera lista. Usted puede continuar usándolo. |
| La junta no tiene nombres | Una lista vacía es válida. Una vez que aparecen los nombres, expanda la tabla para buscar o selecciona una ficha. |
| La lista no está disponible | Revise su conexión y vuelva a la pantalla de inicio. El lanzador se reinicia automáticamente. El juego local todavía funciona. · [retrase automáticamente](docs/TECHNOLOGY.md#datos-locales-y-acceso-a-la-red) |
| Una lista anterior es visible | Cierre el código QR ampliado, luego cierre la tabla ampliada para ver cualquier actualización pendiente. Revise la [lista pública](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) si necesita compararla. |
| Parece que falta un apodo. | Borrar la búsqueda y comprobar el grupo correcto. <picture><img src="../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC añade las entradas manualmente. Un pago por sí solo no actualiza el tablero. |

<sub>[Cómo se organiza la lista](docs/Projects.md#panel-de-colaboradores) · [Qué descarga el lanzador](docs/TECHNOLOGY.md#datos-locales-y-acceso-a-la-red)</sub>

Mantenga los recibos, los datos de pago y la información de contacto personal de los informes <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub.

## Solicitudes de nuevas funciones

Lea la [hoja de ruta](docs/ROADMAP.md) y los [controles actuales](docs/PLAYER.md#controles) primero. Explicar la tarea y una manera de comprobar el éxito. Una solicitud de accesibilidad útil puede describir una barrera sin revelar información médica.

**Solicitud de ejemplo**: Un jugador que usa una pantalla distante necesita texto más grande en un menú. Una prueba útil es si la etiqueta más larga sigue siendo visible después de aplicar la nueva escala y la reapertura de ese menú. Este ejemplo no implica una característica planificada.

## Elegir un canal

Use Discusiones para preguntas e ideas. Para un error en las guías, identifique la página, encabezamiento y corrección sugerida. Sólo los testadores con acceso a la versión nombrada deben presentar un informe de la versión. · [Debates](docs/Community.md#elegir-un-canal)

Escribe en inglés. Excluya información privada, archivos de juego, claves y firmware. Siga la [política de seguridad](SECURITY.md) de los informes confidenciales.

[Pautas para contribuir](CONTRIBUTING.md) · [Volver al README](README.md#primeros-pasos)

## Preguntas frecuentes

[Cuentas y privacidad](#cuentas-privacidad-y-datos-locales) · [Actualizaciones y verificación de archivos](#actualizaciones-firmas-y-archivos-publicados)

**¿Puedo descargarlo o versión de la fuente?**
Este repositorio contiene documentación y recursos del proyecto. No incluye una versión jugable, un instalador o el código fuente completo. <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified es un proyecto independiente y no comercial. No se ha anunciado fecha de liberación.

<details><summary>📦 Tengo un archivo ZIP. ¿Qué contiene?</summary>

| De donde vino | Lo que contiene | Qué hacer con él |
| --- | --- | --- |
| **Código → Descargar ZIP** | Una instantánea de este repositorio | Abrir el índice guía. No hay instalador de juegos. · [índice de guías](docs/README.md) |
| Artefacto de **Actions** llamado `Reclassified-setup-…` | Una lista de verificación fuera de línea, índice de configuración, informe borrado, y checksum manifiesto | Verifique los archivos de la lista de verificación antes de editarlos. · [Verificar los archivos de la lista de verificación](docs/Setup.md#crear-una-única-lista-de-comprobación) |
| **Exportación de perfiles** en el lanzador | Datos personales del reproductor | Manténgalo privado. Vea [cómo transferir un perfil](docs/Profiles.md#transferir-el-perfil-a-otro-pc). |

Ninguno de estos archivos es una versión jugable. Si no puede identificar un ZIP, no lo importa como un juego o un perfil.

</details>

**¿Puedo ejecutarlo en mi dispositivo?**<br>
La versión interna se ejecuta en <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Los [puertos previstos](docs/Installation.md#plataformas) comienzan con <picture><img src="../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux y <picture><img src="../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android junto con mods, seguidos por <picture><img src="../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS con Vita Sync y luego el <picture><img src="../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch original. Un puerto <picture><img src="../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U sigue siendo provisional. [Vea la secuencia de desarrollo](docs/ROADMAP.md#orden-de-desarrollo-por-plataforma). Para comparar su PC con las pruebas grabadas, comience con [hardware y modo de potencia](docs/Installation.md#comparar-tu-pc).

**¿Puedo usar <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified con otro juego <picture><img src="../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita?**<br>
<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified funciona sólo <picture><img src="../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified. Revise las [ediciones compatibles](docs/Editions.md) para este juego. Para otros títulos, vea [<picture><img src="../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ).

**¿Necesita una cuenta o una conexión constante?**
El lanzador utiliza perfiles locales. Una vez que la configuración está completa, puede jugar sin conexión sin una cuenta de proyecto. El tablero de soporte, cheques de liberación configurados, descargas de software del sistema y páginas externas utilizan la red. · [panel de colaboradores](#panel-de-colaboradores)

**¿Puedo cambiar el idioma del menú sin cambiar las voces?**
Sí. La vista previa de voz utiliza el ruso para la interfaz rusa y el inglés para los otros siete idiomas. La edición de juego seleccionada y el lenguaje de juego determinan el diálogo que escuchas en el juego. Aplicar un lenguaje de juego en la configuración del juego también establece el lanzador y los idiomas de superposición. Luego puede cambiar el idioma de lanzamiento compartido y superposición en el menú de perfil sin cambiar el idioma de juego.

**¿Por qué hay seis versiones para ocho combinaciones?**
Las cuatro ediciones 1.00 cada una utiliza un ejecutable separado. En 1.02 la edición <picture><img src="../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US tiene su propio ejecutable. Los otros tres utilizan un ejecutable compartido con sus respectivos datos regionales.

**¿Cambiar el HUD afecta mis archivos de guardado?**
Un preset cambia el diseño. Elegir otra escena en el editor no inicia una misión ni cambia qué misiones están desbloqueadas.

**¿Pueden dos personas compartir la misma instalación?**
Sí. Dale a cada jugador un perfil separado. Puede exportar un perfil sin exportar el juego ni la configuración de otro jugador.

**¿Por qué desapareció mi práctica?**

La práctica sin conexión en 1.02 utiliza un guardado temporal y trofeos separados. Exit the session, disable all combat modifiers and launch again to return to your main save. Persisten las ediciones directas a los resultados del perfil. Si falta progreso normal, compruebe el perfil activo y los filtros antes de importar una copia de seguridad. · [Entrenamiento sin conexión](docs/Profiles.md#práctica-sin-conexión-y-registros-locales) · [comprobar el perfil activo y los filtros](docs/Profiles.md#progreso-perdido)

## Cuentas, privacidad y datos locales

[Cuentas](#acceso-a-internet-registro-y-suscripciones) · [Transferencia de datos](#datos-privacidad-y-redes) · [Acceso local](#dónde-se-procesan-los-datos-y-quién-tiene-acceso)

### Acceso a Internet, registro y suscripciones

**Uso local.** Una vez que el juego y los componentes necesarios se establecen, el juego de un solo jugador y la visualización de los datos locales no requieren conexión continua. El software de sistema de descarga, refrescando el tablero de soporte, comprobando las versiones y visitando páginas externas utilizan su conexión a Internet. Usted puede continuar utilizando archivos preparados durante los outages del sitio.

**Cuentas.** <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified no requiere registro, correo electrónico, verificación por teléfono, suscripción ni tarjeta de pago. El lanzador no mantiene listas de distribución ni recopila direcciones de correo. Cada jugador elige el nombre de su perfil local. Si vas a compartir capturas de pantalla, evita incluir datos de contacto.

### Datos, privacidad y redes

**En tu PC.** El lanzador lee los archivos seleccionados y la información del dispositivo. Guarda en local los ajustes, el apodo, el avatar, el progreso, los trofeos, el tiempo de juego y los contadores de la partida. La supervisión utiliza mediciones de rendimiento. Los registros de diagnóstico pueden incluir rutas de archivos, versiones y errores.

**Transferencias de datos.** El lanzador no envía estadísticas de juego, guarda o archivos de perfil al autor. El juego local no requiere subir el juego a un servidor de proyecto. Vea [Actualizaciones, descargas y sitios externos](#actualizaciones-descargas-y-sitios-externos) para obtener detalles sobre solicitudes externas.

**Servicios del juego.** Multiplayer no está disponible actualmente. Puede lanzarse durante el trabajo en los puertos <picture><img src="../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux y <picture><img src="../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android y mods, o durante la fase <picture><img src="../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. No se ha fijado fecha. [Plan multijugador](docs/ROADMAP.md#multijugador)

La versión actual no se conecta a los servidores oficiales del juego, ingrese a una cuenta en línea o sincronice trofeos <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. Los trofeos de perfil y los resultados reflejan el juego local.

Antes de compartir una grabación, revisa la cabecera de la superposición y las notificaciones. Podrían verse tu apodo, tu avatar y tus trofeos. Si vas a informar de un error, recorta la imagen para mostrar solo la zona relevante.

### Dónde se procesan los datos y quién tiene acceso

**Metadatos.** La verificación de archivos usa rutas locales, identificadores de edición, tamaños de archivo, fechas de modificación y sumas de comprobación. El juego procesa las entradas, las lecturas de los sensores y los tiempos por fotograma en tu PC.

**Acceso y conservación de los datos.** Los permisos de <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows controlan el acceso a los archivos. Cada perfil de jugador mantiene sus ajustes por separado, pero no ofrece protección con contraseña ni cifrado. Las ubicaciones de red y las carpetas sincronizadas con la nube pueden transferir copias mediante sus propios servicios, independientemente del lanzador.

## Actualizaciones, firmas y archivos publicados

[Solicitudes de red](#actualizaciones-descargas-y-sitios-externos) · [Verificar un archivo](#certificados-firmas-digitales-y-verificación-de-archivos) · [Archivos de la versión publicada](#versiones-publicadas-código-fuente-y-lanzadores-de-terceros)

### Actualizaciones, descargas y sitios externos

**Interfaz de la aplicación.** [<picture><img src="../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2](https://developer.microsoft.com/microsoft-edge/webview2/) mapea la dirección virtual reclasificada.local al directorio local `LauncherWeb`. La lectura de ayuda, la visualización de logotipos y la búsqueda del texto no requieren descarga del sitio web. Escaneando un código QR le permite abrir la página <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub o <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty correspondiente en su dispositivo. · `reclassified.local`

**Junta de apoyo.** El lanzador comprueba una lista pública en <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist cuando llegue a la pantalla de inicio. Mientras que esta pantalla es visible, el lanzador revisa de nuevo una vez por hora y cuando la conexión regresa. Si un cheque falla, se vuelve después de un minuto y aumenta gradualmente el retraso a 15 minutos. Cache la última lista válida localmente y no envía ningún perfil, guardar o pagar datos con la solicitud. Vea la [solución de problemas de la junta](#panel-de-colaboradores).

**<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Búsqueda de nuevas versiones.** Si el paquete indica un repositorio de versiones, el lanzador puede consultar [`api.github.com`](https://docs.github.com/en/rest) al iniciarse para buscar la última versión publicada. La comparación de versiones se realiza en local. La solicitud no incluye archivos de perfil, el archivo del juego ni estadísticas de juego. Si no hay un repositorio configurado, el lanzador usa la información de versión local.

**Descarga bajo demanda.** Descargar contactos El sitio web de <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony y el servidor de actualización. El lanzador comprueba el tamaño completo y [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final) de la actualización descargada 3.74 antes de la instalación y rechaza un desajuste. Usted puede verificar su propio PUP compatible sin conexión.

**Servicios de terceros.** Las guías externas y las páginas del proyecto se abren en el navegador cuando lo solicitas. El sitio puede recibir tu dirección de red y las cabeceras técnicas de la solicitud. Sus políticas se aplican a ese tráfico. Estos datos son independientes de las estadísticas locales de combate.

El menú de perfil muestra la versión instalada. Esta versión no tiene fuente de actualización configurada. El [repositorio del proyecto](https://github.com/VasyanVC/Reclassified) contiene documentación y recursos de apoyo. Para abrirlo, inicie sesión en una cuenta <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub con el acceso a este repositorio privado. Su ZIP no incluye una versión jugable. En versiones vinculadas a [GitHub Releases](https://github.com/VasyanVC/Reclassified/releases), seleccione Comprobar las actualizaciones junto a la versión. Si hay una versión más reciente, ¿Qué hay de nuevo? muestra sus notas y Download abre la versión en GitHub. Nada se instala automáticamente.

### Certificados, firmas digitales y verificación de archivos

**Firma del editor.** `Launcher.exe`, `LauncherShell.exe` y `game_cascade.exe` en la versión inspeccionada no tenían firma [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Authenticode](https://learn.microsoft.com/en-us/windows-hardware/drivers/install/authenticode). <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows puede mostrar un editor desconocido. Un nombre de archivo, logo o versión por sí solo no puede establecer la procedencia.

**Próximas versiones.** Si una versión futura lleva firma digital, abre las propiedades del archivo en <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows y comprueba el firmante y la validez de la firma en la pestaña Firmas digitales. Si se publica un hash [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final), compáralo con el del archivo descargado para esa versión exacta. Detén la instalación si no coinciden.

**Seguridad de la conexión.** El certificado [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTTPS](https://developer.mozilla.org/en-US/docs/Glossary/HTTPS) autentica la conexión con el sitio de descarga, pero no identifica al autor del archivo. Si aparece una advertencia sobre el certificado, comprueba el reloj de <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows y la dirección del sitio. El lanzador no requiere instalar un certificado personal del autor ni desactivar la validación de certificados.

### Versiones publicadas, código fuente y lanzadores de terceros

**Elegir un archivo.** Cuando se publica una versión, compruebe la etiqueta, las notas y los activos en la página de lanzamientos [<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](https://github.com/VasyanVC/Reclassified/releases). Los archivos fuente corresponden a una etiqueta de repositorio. Una versión <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows es una descarga separada si el autor proporciona uno. Un listado <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub por sí solo no establece derechos de procedencia o redistribución. · [fuente de archivos](https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases)

**Cómo verificar una descarga.** Compara el hash [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final) del archivo descargado con una referencia fiable ajena al sitio de réplica, como las notas de publicación del autor. Si la versión es inmutable y admite la verificación de versiones de [<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://docs.github.com/en/code-security/how-tos/secure-your-supply-chain/secure-your-dependencies/verify-release-integrity), sigue el procedimiento enlazado. La coincidencia de los hashes confirma la identidad del archivo, pero no su seguridad ni su situación legal.

**Catálogos y lanzadores.** Un lanzador de terceros puede abrir la página de versiones del autor. La redistribución de archivos se rige por sus licencias respectivas. Indica quién proporciona las actualizaciones y la asistencia. Detalla por separado los componentes adicionales, las solicitudes de red y las prácticas de tratamiento de datos. La información de privacidad de <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified se refiere a la propia aplicación.

**Versiones modificadas.** Antes de reutilizar código, revisa la licencia del repositorio y las condiciones de cada archivo. Indica los cambios, las fechas y los autores. Si distribuyes binarios bajo la [<picture><img src="../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU GPL v2](https://choosealicense.com/licenses/gpl-2.0/), cumple lo dispuesto en la sección 3 sobre el código fuente correspondiente. Un archivo del proyecto original que no incluya tus cambios podría ser insuficiente. No presentes una modificación como una versión publicada por [<picture><img src="../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC). · [licencias de depósito](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/licensing-a-repository)
