# Primer inicio por edición

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Setup.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Setup.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Setup.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Setup.md) **[<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](Setup.md)** [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Setup.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Setup.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Setup.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primeros-pasos) › [Todas las guías](README.md) › [🎮 Primer inicio](README.md#primer-inicio)</sub>

**Versión interna <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.** No hay juego público ejecutable disponible. Utilice su propio juego legalmente comprado y un <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP sin modificar. Meta 3.74 o más tarde. Esta versión acepta sólo 3.74. Mantenga todos los archivos en su PC.

[📦 Métodos de importación](#métodos-de-importación) · [📋 Lista de comprobación de cuentas](#crear-una-única-lista-de-comprobación) · [🛟 Ayuda para la configuración](../SUPPORT.md#informes-sobre-la-configuración)

## Elige tu copia

El juego normal funciona en 1.00. La práctica sin conexión requiere la actualización de 1.02. Coincide con su ID del título y seleccione la celda bajo su versión de juego para abrir su lista de verificación. Seleccione el ID para [idiomas de juego](Editions.md#buscar-un-idioma-del-juego) y requisitos de archivo.

| ID del juego | Edición | Base 1.00 | Actualizado 1.02 |
| --- | --- | --- | --- |
| [PCSB00232](Editions.md#pcsb00232) | <picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Rusia y Polonia | [🚀 Lanzamiento](#pcsb00232-100) | [🎮 Misión](#pcsb00232-102) |
| [PCSE00097](Editions.md#pcse00097) | <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Estados Unidos | [🚀 Lanzamiento](#pcse00097-100) | [🚀 Lanzamiento](#pcse00097-102) |
| [PCSB00213](Editions.md#pcsb00213) | <picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa | [🚀 Lanzamiento](#pcsb00213-100) | [🚀 Lanzamiento](#pcsb00213-102) |
| [PCSG00135](Editions.md#pcsg00135) | <picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japón | [🚀 Lanzamiento](#pcsg00135-100) | [🚀 Lanzamiento](#pcsg00135-102) |

🚀 **Lanzamiento** · El juego comenzó y regresó al lanzador. La cobertura de la misión es desconocida.<br>
🎮 **Misión** · Un probador alcanzó el juego. Los completos playthroughs siguen sin ser verificados.

<sub>[Ver los registros de prueba](Compatibility.csv) · [Lea la evidencia](Editions.md#cómo-leer-los-resultados) · [Compartir un resultado](Community.md#compartir-un-resultado-de-compatibilidad)</sub>

## Métodos de importación

- **Carpeta** — elige la carpeta del juego que contiene directamente `sce_sys`. Conserva su estructura y guarda el parche en otra carpeta.
- **PKG** — Select Package to import a supported PKG file. Puede seleccionar la base y la actualización de emparejamiento en cualquier orden. El lanzador instala la base antes de la actualización. No hay necesidad de envolver el PKG en un ZIP.
- **Archivo comprimido** — esta versión abre los archivos ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z y <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR con <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip en `C:/Program Files/7-Zip/7z.exe`. Cada archivo debe contener una sola edición con un máximo de 50 000 entradas y 8 GiB de datos descomprimidos. Además del espacio de la biblioteca, reserva en la unidad temporal el tamaño de los datos descomprimidos más 256 MiB. Extrae por separado los archivos anidados antes de importar. El límite de tiempo para la extracción es de cinco minutos.

Una copia de seguridad de Content Manager es para la recuperación. Un parche independiente no puede reemplazar el juego base. [Revise los diseños compatibles](Installation.md#2-haz-una-copia-privada).

## Crear una única lista de comprobación

Con acceso a la escritura, abra [Prepare una lista de verificación de configuración](https://github.com/VasyanVC/Reclassified/actions/workflows/setup.yml) y seleccione Ejecute el flujo de trabajo en la rama predeterminada. Elija el ID del título, versión y formato de importación. Las listas de verificación a continuación también funcionan sin acceso a Acciones.

**Archivo sólo** · Opcionalmente introduzca el [tamaño no comprimido en bytes](Installation.md#comprobar-el-espacio-necesario-para-el-archivo). Ingrese un entero positivo con hasta 19 dígitos, sin ceros líderes y sin separadores. Por ejemplo, introduzca `3221225472` para 3 GiB. Si el tamaño excede 8 GiB, el sumario y la lista de verificación offline muestran una advertencia en lugar de una estimación espacial. Deja el campo en blanco para la Carpeta y PKG. El valor es visible en la carrera. Nunca entres caminos o subes archivos.

**¿Denunciar un resultado?** Busquen primero. Los enlaces de abajo sugieren un título con su edición y versión. Confirme ambos en el formulario y agregue el síntoma o la escena de prueba. Mantenga archivos y registros privados. Cómo reportar. · [Cómo informar](Reports.md)

<details><summary>Descargue y verifique los archivos offline</summary>

Cuando una carrera tiene éxito, los lectores firmados con acceso al repositorio pueden abrir Acciones → Preparar una lista de verificación de configuración, elegir la carrera para su ID del título, versión y formato, y descargar el ZIP bajo Artifacts antes de que expire. El nombre del artefacto incluye las tres opciones. No se incluye ninguna versión jugable.

Extraiga el ZIP. Abrir Checklist.md en un editor de texto, buscar Settings.csv para un ajuste y mantener Bug-report.txt para sus propias notas. Revise los archivos antes de editarlos. En <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, desde el directorio extraído, ejecute el siguiente comando.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\Checklist.md, .\Bug-report.txt, .\Settings.csv
```

Compare cada valor con el mismo nombre de archivo en el resumen de ejecución. El caso de la carta no importa. El SHA256SUMS.txt local es una copia de conveniencia. Un partido solo controla la integridad del archivo. Si los valores difieren antes de editar, confirma la ejecución y descarga de nuevo. Nunca suba archivos de juego, firmware, registros o archivos de perfil a este flujo de trabajo.

</details>

## PCSB00232 1.00

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Rusia y Polonia · Ruso, polaco

**Archivos del juego necesarios** · Juego base PCSB00232

El **juego normal** funciona en 1.00. La práctica sin conexión requiere la actualización 1.02.

**Pruebas** · Paquete verificado. Lanzamiento y vuelta verificados. Juego para esta combinación sigue sin confirmar.

1. En el lanzador interno <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, crear o seleccionar un perfil local y la configuración de Juego abierto.
2. Importe su propio juego base PCSB00232 1.00 legalmente comprado. Elija un método de importación. · [Elegir un método de importación](#métodos-de-importación)
3. Para ejecutar la versión 1.00, deje la actualización sin selección.
4. Utilice Descargar o seleccione un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP oficial sin modificar desde <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si incluye un PUP, el lanzador lo instala primero. El proyecto se dirige a 3.74 o más tarde, pero esta versión acepta sólo 3.74.
5. Verifica el PCSB00232 1.00 detectado. Elija un idioma de juego y seleccione Comprobar y aplicar. Durante la configuración inicial, Next también aplica cambios. Si nada ha cambiado, seleccione Check. Prepare los shaders si se solicita y revise cualquier paso debajo de Play.

Buscar informes · [Esta versión](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+%221.00%22) · [Todas las versiones](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+sort%3Aupdated-desc) · [Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00232+1.00+%E2%80%94+) · [Compartir un resultado de prueba](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00232+1.00+%E2%80%94+)

[Detalles de las ediciones](Editions.md#pcsb00232) · [Verificar el PUP](Installation.md#4-configura-el-software-del-sistema) · [Versión de cambio](#elige-tu-copia) · [Informar de un problema de configuración](../SUPPORT.md#informes-sobre-la-configuración)

<details><summary>Copiar un informe de error para esta versión</summary>

```text
[Bug] PCSB00232 1.00 — describe brevemente el problema

Compilación o fecha aproximada:
Escena o menú y última acción:
Resultado esperado:
Resultado real:
Frecuencia o número de intentos:
Versión de Windows, dispositivo y controlador (si procede):
Compilación anterior en la que funcionaba, si se conoce:

Basta con que ocurra una vez. Nunca repitas un paso que ponga en riesgo tus partidas guardadas.
Omite los nombres de cuenta, las rutas privadas, los perfiles, los registros, los archivos del juego y el firmware.
Revisa tus notas antes de copiarlas en el formulario de incidencias.
```

</details>

## PCSB00232 1.02

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Rusia y Polonia · Ruso, polaco

**Archivos del juego necesarios** · Juego base PCSB00232 y parche PCSB00232

La práctica sin conexión requiere esta actualización de 1.02 coincidente.

**Pruebas** · Paquete verificado. Lanzamiento y retorno verificados. La prueba llegó a la Operación 1. No verificó la campaña completa.

1. En el lanzador interno <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, crear o seleccionar un perfil local y la configuración de Juego abierto.
2. Importe su propio juego base PCSB00232 1.00 legalmente comprado. Elija un método de importación. · [Elegir un método de importación](#métodos-de-importación)
3. Añada la actualización PCSB00232 1.02. Incluso si dos ediciones comparten un ejecutable, utilice la actualización que coincida con su ID del título.
4. Utilice Descargar o seleccione un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP oficial sin modificar desde <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si incluye un PUP, el lanzador lo instala primero. El proyecto se dirige a 3.74 o más tarde, pero esta versión acepta sólo 3.74.
5. Verifica el PCSB00232 1.02 detectado. Elija un idioma de juego y seleccione Comprobar y aplicar. Durante la configuración inicial, Next también aplica cambios. Si nada ha cambiado, seleccione Check. Prepare los shaders si se solicita y revise cualquier paso debajo de Play.

Buscar informes · [Esta versión](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+%221.02%22) · [Todas las versiones](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+sort%3Aupdated-desc) · [Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00232+1.02+%E2%80%94+) · [Compartir un resultado de prueba](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00232+1.02+%E2%80%94+)

[Detalles de las ediciones](Editions.md#pcsb00232) · [Verificar el PUP](Installation.md#4-configura-el-software-del-sistema) · [Versión de cambio](#elige-tu-copia) · [Informar de un problema de configuración](../SUPPORT.md#informes-sobre-la-configuración)

<details><summary>Copiar un informe de error para esta versión</summary>

```text
[Bug] PCSB00232 1.02 — describe brevemente el problema

Compilación o fecha aproximada:
Escena o menú y última acción:
Resultado esperado:
Resultado real:
Frecuencia o número de intentos:
Versión de Windows, dispositivo y controlador (si procede):
Compilación anterior en la que funcionaba, si se conoce:

Basta con que ocurra una vez. Nunca repitas un paso que ponga en riesgo tus partidas guardadas.
Omite los nombres de cuenta, las rutas privadas, los perfiles, los registros, los archivos del juego y el firmware.
Revisa tus notas antes de copiarlas en el formulario de incidencias.
```

</details>

## PCSE00097 1.00

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Estados Unidos · Inglés

**Archivos del juego necesarios** · Juego base PCSE00097

El **juego normal** funciona en 1.00. La práctica sin conexión requiere la actualización 1.02.

**Pruebas** · Paquete verificado. Lanzamiento y vuelta verificados. Juego para esta combinación sigue sin confirmar.

1. En el lanzador interno <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, crear o seleccionar un perfil local y la configuración de Juego abierto.
2. Importe su propio juego base PCSE00097 1.00 legalmente comprado. Elija un método de importación. · [Elegir un método de importación](#métodos-de-importación)
3. Para ejecutar la versión 1.00, deje la actualización sin selección.
4. Utilice Descargar o seleccione un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP oficial sin modificar desde <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si incluye un PUP, el lanzador lo instala primero. El proyecto se dirige a 3.74 o más tarde, pero esta versión acepta sólo 3.74.
5. Verifica el PCSE00097 1.00 detectado. Elija un idioma de juego y seleccione Comprobar y aplicar. Durante la configuración inicial, Next también aplica cambios. Si nada ha cambiado, seleccione Check. Prepare los shaders si se solicita y revise cualquier paso debajo de Play.

Buscar informes · [Esta versión](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+%221.00%22) · [Todas las versiones](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+sort%3Aupdated-desc) · [Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSE00097+1.00+%E2%80%94+) · [Compartir un resultado de prueba](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSE00097+1.00+%E2%80%94+)

[Detalles de las ediciones](Editions.md#pcse00097) · [Verificar el PUP](Installation.md#4-configura-el-software-del-sistema) · [Versión de cambio](#elige-tu-copia) · [Informar de un problema de configuración](../SUPPORT.md#informes-sobre-la-configuración)

<details><summary>Copiar un informe de error para esta versión</summary>

```text
[Bug] PCSE00097 1.00 — describe brevemente el problema

Compilación o fecha aproximada:
Escena o menú y última acción:
Resultado esperado:
Resultado real:
Frecuencia o número de intentos:
Versión de Windows, dispositivo y controlador (si procede):
Compilación anterior en la que funcionaba, si se conoce:

Basta con que ocurra una vez. Nunca repitas un paso que ponga en riesgo tus partidas guardadas.
Omite los nombres de cuenta, las rutas privadas, los perfiles, los registros, los archivos del juego y el firmware.
Revisa tus notas antes de copiarlas en el formulario de incidencias.
```

</details>

## PCSE00097 1.02

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Estados Unidos · Inglés

**Archivos del juego necesarios** · Juego base PCSE00097 y parche PCSE00097

La práctica sin conexión requiere esta actualización de 1.02 coincidente.

**Pruebas** · Paquete verificado. Lanzamiento y vuelta verificados. Juego para esta combinación sigue sin confirmar.

1. En el lanzador interno <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, crear o seleccionar un perfil local y la configuración de Juego abierto.
2. Importe su propio juego base PCSE00097 1.00 legalmente comprado. Elija un método de importación. · [Elegir un método de importación](#métodos-de-importación)
3. Añada la actualización PCSE00097 1.02. Utilice la actualización <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US para esta edición.
4. Utilice Descargar o seleccione un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP oficial sin modificar desde <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si incluye un PUP, el lanzador lo instala primero. El proyecto se dirige a 3.74 o más tarde, pero esta versión acepta sólo 3.74.
5. Verifica el PCSE00097 1.02 detectado. Elija un idioma de juego y seleccione Comprobar y aplicar. Durante la configuración inicial, Next también aplica cambios. Si nada ha cambiado, seleccione Check. Prepare los shaders si se solicita y revise cualquier paso debajo de Play.

Buscar informes · [Esta versión](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+%221.02%22) · [Todas las versiones](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+sort%3Aupdated-desc) · [Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSE00097+1.02+%E2%80%94+) · [Compartir un resultado de prueba](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSE00097+1.02+%E2%80%94+)

[Detalles de las ediciones](Editions.md#pcse00097) · [Verificar el PUP](Installation.md#4-configura-el-software-del-sistema) · [Versión de cambio](#elige-tu-copia) · [Informar de un problema de configuración](../SUPPORT.md#informes-sobre-la-configuración)

<details><summary>Copiar un informe de error para esta versión</summary>

```text
[Bug] PCSE00097 1.02 — describe brevemente el problema

Compilación o fecha aproximada:
Escena o menú y última acción:
Resultado esperado:
Resultado real:
Frecuencia o número de intentos:
Versión de Windows, dispositivo y controlador (si procede):
Compilación anterior en la que funcionaba, si se conoce:

Basta con que ocurra una vez. Nunca repitas un paso que ponga en riesgo tus partidas guardadas.
Omite los nombres de cuenta, las rutas privadas, los perfiles, los registros, los archivos del juego y el firmware.
Revisa tus notas antes de copiarlas en el formulario de incidencias.
```

</details>

## PCSB00213 1.00

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa · Inglés, alemán, francés, italiano, español

**Archivos del juego necesarios** · Juego base PCSB00213

El **juego normal** funciona en 1.00. La práctica sin conexión requiere la actualización 1.02.

**Pruebas** · Paquete verificado. Lanzamiento y vuelta verificados. Juego para esta combinación sigue sin confirmar.

1. En el lanzador interno <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, crear o seleccionar un perfil local y la configuración de Juego abierto.
2. Importe su propio juego base PCSB00213 1.00 legalmente comprado. Elija un método de importación. · [Elegir un método de importación](#métodos-de-importación)
3. Para ejecutar la versión 1.00, deje la actualización sin selección.
4. Utilice Descargar o seleccione un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP oficial sin modificar desde <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si incluye un PUP, el lanzador lo instala primero. El proyecto se dirige a 3.74 o más tarde, pero esta versión acepta sólo 3.74.
5. Verifica el PCSB00213 1.00 detectado. Elija un idioma de juego y seleccione Comprobar y aplicar. Durante la configuración inicial, Next también aplica cambios. Si nada ha cambiado, seleccione Check. Prepare los shaders si se solicita y revise cualquier paso debajo de Play.

Buscar informes · [Esta versión](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+%221.00%22) · [Todas las versiones](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+sort%3Aupdated-desc) · [Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00213+1.00+%E2%80%94+) · [Compartir un resultado de prueba](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00213+1.00+%E2%80%94+)

[Detalles de las ediciones](Editions.md#pcsb00213) · [Verificar el PUP](Installation.md#4-configura-el-software-del-sistema) · [Versión de cambio](#elige-tu-copia) · [Informar de un problema de configuración](../SUPPORT.md#informes-sobre-la-configuración)

<details><summary>Copiar un informe de error para esta versión</summary>

```text
[Bug] PCSB00213 1.00 — describe brevemente el problema

Compilación o fecha aproximada:
Escena o menú y última acción:
Resultado esperado:
Resultado real:
Frecuencia o número de intentos:
Versión de Windows, dispositivo y controlador (si procede):
Compilación anterior en la que funcionaba, si se conoce:

Basta con que ocurra una vez. Nunca repitas un paso que ponga en riesgo tus partidas guardadas.
Omite los nombres de cuenta, las rutas privadas, los perfiles, los registros, los archivos del juego y el firmware.
Revisa tus notas antes de copiarlas en el formulario de incidencias.
```

</details>

## PCSB00213 1.02

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa · Inglés, alemán, francés, italiano, español

**Archivos del juego necesarios** · Juego base PCSB00213 y parche PCSB00213

La práctica sin conexión requiere esta actualización de 1.02 coincidente.

**Pruebas** · Paquete verificado. Lanzamiento y vuelta verificados. Juego para esta combinación sigue sin confirmar.

1. En el lanzador interno <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, crear o seleccionar un perfil local y la configuración de Juego abierto.
2. Importe su propio juego base PCSB00213 1.00 legalmente comprado. Elija un método de importación. · [Elegir un método de importación](#métodos-de-importación)
3. Añada la actualización PCSB00213 1.02. Incluso si dos ediciones comparten un ejecutable, utilice la actualización que coincida con su ID del título.
4. Utilice Descargar o seleccione un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP oficial sin modificar desde <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si incluye un PUP, el lanzador lo instala primero. El proyecto se dirige a 3.74 o más tarde, pero esta versión acepta sólo 3.74.
5. Verifica el PCSB00213 1.02 detectado. Elija un idioma de juego y seleccione Comprobar y aplicar. Durante la configuración inicial, Next también aplica cambios. Si nada ha cambiado, seleccione Check. Prepare los shaders si se solicita y revise cualquier paso debajo de Play.

Buscar informes · [Esta versión](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+%221.02%22) · [Todas las versiones](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+sort%3Aupdated-desc) · [Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00213+1.02+%E2%80%94+) · [Compartir un resultado de prueba](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00213+1.02+%E2%80%94+)

[Detalles de las ediciones](Editions.md#pcsb00213) · [Verificar el PUP](Installation.md#4-configura-el-software-del-sistema) · [Versión de cambio](#elige-tu-copia) · [Informar de un problema de configuración](../SUPPORT.md#informes-sobre-la-configuración)

<details><summary>Copiar un informe de error para esta versión</summary>

```text
[Bug] PCSB00213 1.02 — describe brevemente el problema

Compilación o fecha aproximada:
Escena o menú y última acción:
Resultado esperado:
Resultado real:
Frecuencia o número de intentos:
Versión de Windows, dispositivo y controlador (si procede):
Compilación anterior en la que funcionaba, si se conoce:

Basta con que ocurra una vez. Nunca repitas un paso que ponga en riesgo tus partidas guardadas.
Omite los nombres de cuenta, las rutas privadas, los perfiles, los registros, los archivos del juego y el firmware.
Revisa tus notas antes de copiarlas en el formulario de incidencias.
```

</details>

## PCSG00135 1.00

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japón · Japonés

**Archivos del juego necesarios** · Juego base PCSG00135

El **juego normal** funciona en 1.00. La práctica sin conexión requiere la actualización 1.02.

**Pruebas** · Paquete verificado. Lanzamiento y vuelta verificados. Juego para esta combinación sigue sin confirmar.

1. En el lanzador interno <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, crear o seleccionar un perfil local y la configuración de Juego abierto.
2. Importe su propio juego base PCSG00135 1.00 legalmente comprado. Elija un método de importación. · [Elegir un método de importación](#métodos-de-importación)
3. Para ejecutar la versión 1.00, deje la actualización sin selección.
4. Utilice Descargar o seleccione un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP oficial sin modificar desde <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si incluye un PUP, el lanzador lo instala primero. El proyecto se dirige a 3.74 o más tarde, pero esta versión acepta sólo 3.74.
5. Verifica el PCSG00135 1.00 detectado. Elija un idioma de juego y seleccione Comprobar y aplicar. Durante la configuración inicial, Next también aplica cambios. Si nada ha cambiado, seleccione Check. Prepare los shaders si se solicita y revise cualquier paso debajo de Play.

Buscar informes · [Esta versión](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+%221.00%22) · [Todas las versiones](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+sort%3Aupdated-desc) · [Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSG00135+1.00+%E2%80%94+) · [Compartir un resultado de prueba](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSG00135+1.00+%E2%80%94+)

[Detalles de las ediciones](Editions.md#pcsg00135) · [Verificar el PUP](Installation.md#4-configura-el-software-del-sistema) · [Versión de cambio](#elige-tu-copia) · [Informar de un problema de configuración](../SUPPORT.md#informes-sobre-la-configuración)

<details><summary>Copiar un informe de error para esta versión</summary>

```text
[Bug] PCSG00135 1.00 — describe brevemente el problema

Compilación o fecha aproximada:
Escena o menú y última acción:
Resultado esperado:
Resultado real:
Frecuencia o número de intentos:
Versión de Windows, dispositivo y controlador (si procede):
Compilación anterior en la que funcionaba, si se conoce:

Basta con que ocurra una vez. Nunca repitas un paso que ponga en riesgo tus partidas guardadas.
Omite los nombres de cuenta, las rutas privadas, los perfiles, los registros, los archivos del juego y el firmware.
Revisa tus notas antes de copiarlas en el formulario de incidencias.
```

</details>

## PCSG00135 1.02

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japón · Japonés

**Archivos del juego necesarios** · Juego base PCSG00135 y parche PCSG00135

La práctica sin conexión requiere esta actualización de 1.02 coincidente.

**Pruebas** · Paquete verificado. Lanzamiento y vuelta verificados. Juego para esta combinación sigue sin confirmar.

1. En el lanzador interno <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, crear o seleccionar un perfil local y la configuración de Juego abierto.
2. Importe su propio juego base PCSG00135 1.00 legalmente comprado. Elija un método de importación. · [Elegir un método de importación](#métodos-de-importación)
3. Añada la actualización PCSG00135 1.02. Incluso si dos ediciones comparten un ejecutable, utilice la actualización que coincida con su ID del título.
4. Utilice Descargar o seleccione un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP oficial sin modificar desde <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si incluye un PUP, el lanzador lo instala primero. El proyecto se dirige a 3.74 o más tarde, pero esta versión acepta sólo 3.74.
5. Verifica el PCSG00135 1.02 detectado. Elija un idioma de juego y seleccione Comprobar y aplicar. Durante la configuración inicial, Next también aplica cambios. Si nada ha cambiado, seleccione Check. Prepare los shaders si se solicita y revise cualquier paso debajo de Play.

Buscar informes · [Esta versión](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+%221.02%22) · [Todas las versiones](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+sort%3Aupdated-desc) · [Informar de un error](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSG00135+1.02+%E2%80%94+) · [Compartir un resultado de prueba](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSG00135+1.02+%E2%80%94+)

[Detalles de las ediciones](Editions.md#pcsg00135) · [Verificar el PUP](Installation.md#4-configura-el-software-del-sistema) · [Versión de cambio](#elige-tu-copia) · [Informar de un problema de configuración](../SUPPORT.md#informes-sobre-la-configuración)

<details><summary>Copiar un informe de error para esta versión</summary>

```text
[Bug] PCSG00135 1.02 — describe brevemente el problema

Compilación o fecha aproximada:
Escena o menú y última acción:
Resultado esperado:
Resultado real:
Frecuencia o número de intentos:
Versión de Windows, dispositivo y controlador (si procede):
Compilación anterior en la que funcionaba, si se conoce:

Basta con que ocurra una vez. Nunca repitas un paso que ponga en riesgo tus partidas guardadas.
Omite los nombres de cuenta, las rutas privadas, los perfiles, los registros, los archivos del juego y el firmware.
Revisa tus notas antes de copiarlas en el formulario de incidencias.
```

</details>

<sub>[↑ Volver a las ediciones](#elige-tu-copia) · [Todas las guías](README.md) · [Obtener ayuda](../SUPPORT.md#soluciones-por-síntoma)</sub>
