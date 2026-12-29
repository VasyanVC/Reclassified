# De PS Vita a Windows

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/TECHNOLOGY.md) **[<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](TECHNOLOGY.md)** [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/TECHNOLOGY.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primeros-pasos) › [Todas las guías](README.md) › [🧩 Documentación de referencia del proyecto](README.md#documentación-de-referencia-del-proyecto)</sub>

[Diagrama de inicio](#diagrama-de-inicio) · [Glosario](#glosario) · [Juego original](#juego-original) · [Créditos y proyectos conexos](Projects.md#créditos)

<sub>Esta página describe la versión interna <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Para futuros puertos, vea la hoja de ruta de la plataforma. · [plataforma de hoja de ruta](ROADMAP.md#orden-de-desarrollo-por-plataforma)</sub>

## Diagrama de inicio

El desarrollador traduce el código de juego y versiones el ejecutable <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows antes de tiempo. El lanzador selecciona un tiempo de ejecución que coincida con tu ID del título y la versión del juego. El objetivo del software del sistema es 3.74 o posterior. Cada versión necesita un archivo <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony original verificado. Esta versión acepta Sony's unmodified PUP para la versión 3.74 solamente. El lanzador prepara las tuberías gráficas en su PC. · [programa informático del sistema](Installation.md#4-configura-el-software-del-sistema)

```mermaid
flowchart TD
    subgraph Dev["Compilación del desarrollador"]
        A["Traducir el código de Vita a C"] --> B["Compilar para Windows x64"]
    end
    subgraph PC["Configuración del jugador"]
        C["Comprobar el juego y el parche"] --> D["Seleccionar el entorno de ejecución correspondiente"]
        D --> E["Versión actual: verificar el archivo PUP oficial de la versión 3.74"]
        E --> F["Preparar las canalizaciones gráficas"]
        F --> G["Iniciar con un perfil local"]
    end
    B --> C
```

[Consulta tu edición](Setup.md) · [Lea las etapas como una tabla](#seguir-un-inicio-paso-a-paso) · [Preparación de shaders](#preparación-de-shaders)

## Seguir un inicio paso a paso

| Etapa | ¿Qué pasa? | Qué hacer para comprobar |
| --- | --- | --- |
| Compilación del desarrollador | Las instrucciones del juego se traducen antes del tiempo y se compilan con el tiempo de ejecución. | [Componentes de construcción](Projects.md#qué-utiliza-reclassified) |
| Selección de edición | El lanzador empareja el ID del título y la versión con uno de los seis tiempos de ejecución empaquetados. | [Ocho paquetes verificados](Editions.md) |
| Preparación local | Los archivos de juego y el software del sistema se verifican por separado. | [Importación y firmware](Installation.md) |
| Preparación de gráficos | Los ajustes de gráficos seleccionados determinan qué oleoductos necesitan estar listos. | [Placa de afeitado](#preparación-de-shaders) |
| Juego | El juego de servicios de tiempo de ejecución llama y presenta trabajo de gráficos. | [Tiempos de fotograma y memoria](Performance.md) |

## ¿Qué se compila en mi PC?

El lanzador prepara tuberías gráficas para su GPU. El código de juego ya se ha compilado. Si la preparación vuelve a funcionar después de una actualización del controlador, compruebe la preparación del sombreador antes de importar el juego de nuevo. · [preparación para la sombra](Installation.md#actualizaciones)

| Pregunta | Respuesta |
| --- | --- |
| ¿Cuál es el recompilador estático? | La [herramienta en <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) que traduce las instrucciones <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita CPU en C. |
| ¿Qué es <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified? | Un puerto específico del juego construido con la recompilación estática. El lanzador selecciona un ejecutable preconstruido para su [edición y versión](Setup.md#elige-tu-copia). |
| ¿Puedo compilar el juego de este repositorio? | El repositorio sólo contiene documentación y recursos del proyecto. No incluye el kit ejecutable ni una versión de origen. |

<details><summary>🔎 Ejemplo de trabajo · ¿Qué cambios cuando instalo una actualización del juego?</summary>

Considere una copia <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US con el ID del título PCSE00097. El ID del título se mantiene igual cuando la versión del juego cambia.

| Su copia | Lo que el lanzador selecciona | Lista de verificación |
| --- | --- | --- |
| Juego de base sólo | El tiempo de ejecución para la versión PCSE00097 1.00 | [Juego base](Setup.md#pcse00097-100) |
| Juego de base con la actualización 1.02 coincidente | El tiempo de ejecución <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US para la versión 1.02 | [Actualizado juego](Setup.md#pcse00097-102) |

El desarrollador ya ha compilado ambos tiempos de ejecución. Si el lanzador te pide que prepares a los shaders de nuevo, ese paso se refiere a los gráficos en tu PC. No reconstruye el juego ejecutable. [Vea cómo las otras ediciones comparten tiempo de ejecución](Editions.md#cómo-leer-la-tabla).

</details>

## Antes de jugar

1. **Selección de entradas.** Un ID del título y la versión identifican el ejecutable del juego utilizado para una prueba particular.
2. **Traducción estática.** La cadena de herramientas traduce el código <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM y Thumb a C por delante del tiempo.
3. **Compilación de acogida.** Un compilador produce código <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 nativo. Los cheques de embalaje comparan el resultado con el ejecutable en el paquete de prueba.

## Durante el juego

[📊 Tiempos por fotograma de medición](Performance.md#elegir-una-prueba) · [💡 Compara los resultados de iluminación](Performance.md#prueba-de-iluminación-de-la-misión-1) · [🎛️ Ajuste de gráficos](PLAYER.md#gráficos-y-rendimiento)

| Componente | Responsabilidad |
| --- | --- |
| Hora de correr | Proporciona los servicios <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita las llamadas del programa traducido |
| Capa de gráficos | Mapas Los gráficos <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM funcionan al host GPU a través de <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU y <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan |
| lanzador de escritorio | Selecciona un perfil y gestiona la configuración local |
| Menú del juego | Expone la configuración en la sesión de ejecución y los comparte con el lanzador |

Un compilador exitoso prueba la traducción y la cadena de herramientas. Un cheque de paquete confirma que los archivos esperados están presentes. Una [prueba de lanzamiento](Editions.md#comprobaciones-de-inicio) comprueba el tiempo de ejecución seleccionado, la grabación de sesión y el regreso al lanzador. Una sesión de misión ejercicios de entrada y renderización durante el juego. Cada resultado responde a una pregunta diferente.

## Preparación de shaders

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ traduce programas compatibles <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP a <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V. Un oleoducto gráfico combina los shaders con el estado de renderización necesario para un sorteo. El lanzador comprueba las variantes preparadas para el juego seleccionado y la configuración de renderizado. Un cambio de conductor o caché todavía puede hacer una primera visita a una escena más lenta.

## Datos locales y acceso a la red

| Medida | Flujo de datos |
| --- | --- |
| Información de búsqueda o ver su perfil | La interfaz <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 lee contenido local. |
| Juega offline | El perfil activo almacena la configuración, guarda y los registros locales en el PC. |
| Refrescar la junta de apoyo · [panel de colaboradores](Projects.md#panel-de-colaboradores) | El lanzador lee un archivo JSON público de <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub sin registrarse. Mantiene la última lista válida localmente. |
| Descargar software del sistema | Si elige Descargar, el lanzador se pone en contacto con <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony y verifica el archivo antes de instalarlo. También puede suministrar su propio PUP original. |
| Comprobación de actualizaciones | Esta versión lee la versión instalada localmente. Con un repositorio de actualización configurado, el lanzador puede comprobar <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub para la última versión pública. El botón de descarga abre la versión en su navegador. |
| Abrir una guía externa | El navegador del sistema se conecta al sitio seleccionado. |
| Exportar un perfil | El lanzador escribe un ZIP sin cifrar al destino elegido. |

El lanzador revisa la lista la primera vez que abre la pantalla de inicio, aproximadamente una vez por hora mientras que es visible y cuando su conexión regresa. Si un cheque falla, la primera reiniciación es un minuto más tarde. Otros intentos están separados hasta 15 minutos. Comprueba la pausa mientras la pantalla de inicio está oculta.

La copia local contiene apodos, fichas de suscripción y cantidades únicas en rublos. El lanzador deja la lista que está leyendo en el lugar mientras usted busca o escanea un código QR. Cierre el código ampliado y la tabla ampliada para ver una actualización pendiente.

La solicitud no incluye su apodo local, archivos de juego, perfil o detalles de pago. El host puede ver la dirección de la red y solicitar encabezados. Una respuesta faltante o inválida no bloquea el juego.

Los perfiles locales mantienen los ajustes de cada jugador separados. Otros usuarios de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows con acceso a los archivos subyacentes pueden ser capaces de leerlos.

## Créditos y alcance

<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified versiones en [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). Vea [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) y [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) para las tecnologías de acogida. Este repositorio de documentación no distribuye ningún contenido de juego de tiempo de ejecución o de terceros.

<details>
<summary>Explorar <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ por tema</summary>

| Pregunta | <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ documentación |
| --- | --- |
| ¿Cómo se convierte el código <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita en un programa nativo? | [Arquitectura](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| ¿Qué proporciona los servicios que un juego espera de la consola? | [Hora de correr](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| ¿Cómo traduce el compilador programas gráficos? | [Shader compiler](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| ¿Cómo verifica <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ sus resultados? | [Verificación](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

Estos guías siguen la rama principal de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Para las versiones y ediciones específicas probadas aquí, vea la historia de la prueba [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../CHANGELOG.md#resultados-de-las-pruebas).

</details>

## Glosario

| Mandato | Significado en este proyecto |
| --- | --- |
| AOT | Ahead-of-time traducción y compilación del código de juego antes del lanzamiento. |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM y Thumb | Conjuntos de instrucciones utilizados por el programa CPU original. |
| ABI | Las reglas de convocatoria que determinan cómo las funciones reciben argumentos y resultados de retorno. |
| HLE | Emulación de alto nivel de un servicio de sistema necesario por el programa traducido. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | La interfaz gráfica <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita utiliza para enviar el trabajo de renderización. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | El formato del programa <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita GPU manejado por la ruta de traducción. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | Una representación intermedia para los programas de sombra utilizados con <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| ID del juego | Un identificador regional como PCSE00097. Se mantiene igual en todas las actualizaciones de juego. |
| PKG y PUP | Un paquete de juego o parche y una actualización de software del sistema, respectivamente. |

---

[Primeros pasos](../README.md#primeros-pasos) · [Resultados de referencia](Performance.md) · [Avisos sobre los componentes](../../../docs/NOTICES.txt)

## Acerca de Reclassified

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ traduce sus instrucciones <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM y Thumb a C antes de tiempo. A continuación, un compilador nativo versiones el ejecutable PC. En el lanzamiento, <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified coincide con la edición seleccionada en su tiempo de ejecución, comprueba los archivos y carga su perfil. Puede jugar localmente sin instalar un emulador <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita separado o crear una cuenta en línea.

**Lo que cambia en PC.** [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) integró el tiempo de ejecución con un lanzador de escritorio y una superposición en el juego. Utilice una instalación para varios jugadores, cada uno con sus propios archivos de guardado, controles, HUD y historia del trofeo. Cambiar de ratón a controlador, mover un elemento HUD, o comparar el tiempo del fotograma antes y después de un cambio de gráficos. Puedes comprobar el mismo perfil cuando vuelvas al lanzador.

<details open><summary><strong>🖥️ De <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita a PC</strong></summary>

#### Qué ha cambiado respecto a la versión de PlayStation Vita

<p>En <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita se usan la pantalla, los botones y las superficies táctiles de la consola. En PC, las indicaciones se adaptan al dispositivo de entrada y a los controles que hayas asignado.</p>

<p>Los perfiles guardan tus preferencias. El panel superpuesto permite cambiar ajustes durante la partida. La escala del HUD, el campo de visión y la gradación de color afectan a la imagen. Las misiones disponibles dependen de la versión del juego.</p>

#### Antes del primer inicio

<p>Crea un perfil, comprueba el idioma del menú y abre «Preparar juego». Si hay varias ediciones, comprueba que el código de región coincida con el de tu copia antes de elegir el idioma del juego.</p>

<p>Comprueba por separado los archivos del juego y el software del sistema. Si falla una comprobación, selecciona los archivos correctos en la tarjeta correspondiente y repite la comprobación. Después revisa si los shaders están listos.</p>
</details>

## Juego original

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) fue lanzado para <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita en 2012. Sus misiones cortas fueron diseñadas para jugar a mano. Operaciones contiene diez misiones, Time Trials ofrece cinco desafíos con tiempo y Hostiles prueba cuánto tiempo puede soportar las olas sucesivas. El original también contó con multijugador.

La versión actual es compatible con el juego local. [Multiplayer](ROADMAP.md#multijugador) tiene dos posibles fases de lanzamiento y ninguna fecha confirmada. El proyecto no se conecta actualmente a los servidores oficiales del juego, inicie sesión en una cuenta en línea o sincronice trofeos <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. Vea los [modos originales](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/) y la [lista de trofeos <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies).

## Guía de consulta del lanzador

<details open><summary><strong>⚙️ De las instrucciones de <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM a un fotograma renderizado</strong></summary>

#### Recompilación estática paso a paso

<p>El análisis identifica los límites de las funciones y los saltos entre ellas. El procesador de PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita admite dos codificaciones de instrucciones, <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> y Thumb. Para interpretar cada instrucción hay que conocer su dirección y el modo de ejecución.</p>

<p>El código C generado reproduce el funcionamiento de los registros, los indicadores y los saltos. Por ejemplo, un salto condicional puede depender de los indicadores que haya activado la operación anterior. La traducción conserva esa relación. No recupera los comentarios ni los nombres originales de las variables.</p>

<p>Un compilador para PC compila de antemano el código C y el entorno de ejecución en un programa para x64. Por eso se habla de recompilación estática. No es necesario traducir de nuevo todas las funciones cada vez que se inicia el juego. La preparación de shaders de la GPU es un proceso independiente.</p>

#### Memoria, llamadas al sistema y compatibilidad

<p>El entorno de ejecución asocia cada dirección de memoria del juego en PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita con una zona de memoria del PC. Al llamar a una función, sigue las reglas que indican dónde se encuentran los argumentos y dónde se escribe el resultado. Estas reglas forman parte de la interfaz binaria de aplicación (ABI).</p>

<p>Los módulos traducidos atienden algunas llamadas. Para otras, el entorno de ejecución reproduce la función del sistema mediante emulación de alto nivel (HLE). Por ejemplo, al leer un archivo, el juego espera recibir los datos y el código de resultado en un formato determinado.</p>

<p>Este método combina código compilado de antemano con la emulación de determinados servicios. Las funciones y sus vínculos están diseñados para un solo juego. En otro ejecutable pueden cambiar las direcciones, los saltos y las importaciones.</p>

#### De la llamada de dibujo al fotograma

<p>La lógica del juego determina qué mostrar y envía comandos <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM. La capa gráfica procesa esos comandos y prepara los recursos para la GPU. Los shaders realizan cálculos como la transformación de los vértices y la determinación del color de los píxeles.</p>

<p>La caché permite reutilizar los resultados preparados. Comprueba su estado en el lanzador tras cambiar la GPU o su controlador. Volver a preparar los shaders no implica que hayas perdido las partidas guardadas.</p>
</details>

<details open><summary><strong>🎨 <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM traducción, preparación para shaders y caché</strong></summary>

#### Ingeniería inversa y recompilación estática

<p>La ingeniería inversa estudia cómo interactúa un programa con su entorno de ejecución. Por ejemplo, la compatibilidad con un mando depende de cuándo lee el juego las entradas, del orden de los estados de los botones y del intervalo de valores de los ejes.</p>

<p>La descompilación expresa las instrucciones de máquina en un lenguaje de nivel superior. Pueden perderse los nombres, los comentarios y la estructura original del proyecto. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified no necesita, modifica ni distribuye los archivos de código fuente originales del desarrollador.</p>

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

<p><strong>Cuándo volver a preparar los shaders.</strong> Readiness registra información sobre los ejecutables, lista de shaders y escala de renderización. Algunas entradas locales incluyen caminos de archivo, tamaños y tiempos de modificación. Los conductores pueden desalojar las entradas de caché. Prepare los shaders en el destino PC en lugar de copiar un registro de disponibilidad. Si aparece una advertencia de versión, abra Gráficos y seleccione <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 o 2.3.4, incluso si el efecto está apagado. Guarde sus cambios y compruebe la preparación de nuevo.</p>
</details>

<details open><summary><strong>🧰 Construir herramientas, fuentes y versiones de componentes</strong></summary>

#### Procedencia del código y herramientas de desarrollo

<p>Compilación para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Los scripts de <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> y <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> coordinan la preparación y la compilación. <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> y <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> de <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> compilan el código nativo. La aplicación en <a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a> usa .<a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET 8</a> y <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> muestra la interfaz local creada con <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> y <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a>.</p>

<p><strong>Gráficos y medios.</strong> El proyecto utiliza <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> y <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> se basa en códigos y cuadros de búsqueda publicados. <a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> utiliza información de fotogramas anteriores. La versión actual admite FSR 3.1.6 y 2.3.4 sin generación de fotogramas. El inventario de <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> también enumera los coeficientes de decodificación de medios <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a>, <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> y <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG de <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream. El contenido real del paquete depende de la plataforma y la versión. · <a href="https://github.com/vgmstream/vgmstream">HE‑VAG</a></p>

<p><strong>Fuentes y avisos.</strong> El archivo <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md">THIRD_PARTY.md</a> del proyecto de origen recoge las contribuciones derivadas de <a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>, la base de datos de identificadores de <a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> y las bibliotecas auxiliares. <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL usa la licencia <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> y <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9, la licencia <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>. Consulta la versión, las condiciones y el texto de los avisos aplicables a cada componente.</p>

#### Tipografía del lanzador, del HUD y de los botones

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> La interfaz principal usa la fuente variable Onest integrada en el lanzador. Algunas interfaces superpuestas usan la misma familia tipográfica. Para las etiquetas de las teclas se preparó un conjunto de glifos a partir de Onest. © 2021 The Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>Fuentes del sistema.</strong> Los identificadores de edición y algunos valores numéricos usan fuentes monoespaciadas, como <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a> si está disponible. La interfaz puede recurrir a <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> o a una fuente genérica sin remates. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows puede aportar los glifos que falten. Usar una fuente instalada no da derecho a redistribuir su archivo.</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> y <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>. El árbol de código fuente incluye <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed con caracteres latinos y cirílicos para la interfaz nativa, y <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit entre los recursos de marca. Su presencia no implica que se usen en todas las vistas. © 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Ambas fuentes se distribuyen bajo la <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Interfaz del juego original.</strong> Para algunas muestras del HUD, la herramienta de compilación lee los contornos y los anchos de avance de los glifos del recurso fonts.gfx del juego, con el nombre interno <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed. Esta fuente no está cubierta por las licencias abiertas de las tipografías del lanzador. El uso y la publicación de esas muestras requieren una revisión independiente.</p>

#### Versiones y condiciones de uso de los componentes

<p><strong>Herramientas de compilación.</strong> El conjunto de herramientas <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> incluye <a href="https://llvm.org/">LLVM</a>/Clang, <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> y <a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. Aquí figuran los avisos de sus paquetes de desarrollo, incluida la licencia <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> con las excepciones de <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM. Para ejecutar la aplicación compilada no hace falta instalar estas herramientas por separado.</p>

<p>Interfaz del lanzador para <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. La versión x64 utiliza <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft.NET</a> 8.0.34 y <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26. El SDK conecta el shell a la interfaz. El <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> instalado actualiza por separado y puede tener una versión diferente. Vea los avisos del componente para versiones y textos de licencia. · <a href="Notices.md">avisos sobre los componentes</a></p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. Este aviso se refiere a la herramienta de compresión externa 7-Zip 26.05. La mayor parte del código se distribuye bajo la <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a> y algunas partes bajo la licencia <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. Ciertas partes del código están sujetas a la restricción de <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;un<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR, que limita, entre otras cosas, el desarrollo de un compresor compatible con RAR. Si tienes instalada otra versión, consulta su archivo License.txt.</p>

<p><strong>Imágenes, compresión y audio.</strong> El árbol de código fuente incluye <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> y <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write para leer y escribir imágenes, con la opción de usar la licencia <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> o la alternativa de dominio público. El aviso de <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 recoge las condiciones de Jean-loup Gailly y Mark Adler. Los coeficientes <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> de <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream se usan bajo la licencia <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>.</p>
</details>

---

<sub>[↑ Volver a la documentación de referencia del proyecto](README.md#documentación-de-referencia-del-proyecto) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
