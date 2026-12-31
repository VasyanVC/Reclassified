using System.Text.Json;

internal sealed partial class Shell
{
    private bool storageRecovered;

    // The file browser can still reveal a legacy or incomplete installation.
    // Only the independent runtime component check can enable Play.
    private static (string? version, string? directory) FindSoftwareFolder(string library)
    {
        var root = Path.Combine(library, "firmware");
        var selected = Path.Combine(root, SonyFirmwareVersion);
        if (Directory.Exists(selected))
            return (SonyFirmwareVersion, selected);
        var installed = Directory.Exists(root) ? Directory.EnumerateDirectories(root)
            .Where(path => File.Exists(Path.Combine(path, "os0", "us", "libgxm_es4.suprx.elf")))
            .OrderByDescending(Path.GetFileName, StringComparer.Ordinal).FirstOrDefault() : null;
        if (installed != null) return (Path.GetFileName(installed), installed);
        var legacy = Path.Combine(library, "decrypted", "us");
        return File.Exists(Path.Combine(legacy, "libgxm_es4.suprx.elf")) ? ("…", legacy) : (null, null);
    }

    private sealed record SetupOrigins(string? game, string? software, string? softwareVersion, string? usGame = null, string? euGame = null, string? jpGame = null,
        Dictionary<string, string>? localCopies = null);
    private sealed record FileStorage(string saves, string application, string? gameSource,
        string? game, string? softwareSource, string? software);

    private static string OriginsFile(string library) => Path.Combine(library, "reclassified-sources.json");

    private static SetupOrigins ReadOrigins(string library)
    {
        try
        {
            return JsonSerializer.Deserialize<SetupOrigins>(File.ReadAllText(OriginsFile(library))) ?? new(null, null, null);
        }
        catch (Exception error) when (error is IOException or UnauthorizedAccessException or JsonException)
        {
            return new(null, null, null);
        }
    }

    private static void RememberOrigin(string library, Func<SetupOrigins, SetupOrigins> update)
    {
        var path = OriginsFile(library);
        var temporary = path + "." + Guid.NewGuid().ToString("N") + ".tmp";
        try
        {
            var origins = ReadOrigins(library);
            var next = update(origins);
            if (next == origins && File.Exists(path)) return;
            File.WriteAllText(temporary, JsonSerializer.Serialize(next));
            File.Move(temporary, path, overwrite: true);
        }
        finally { File.Delete(temporary); }
    }

    // A selected path is only a shortcut in the file browser. A receipt belongs to
    // this library and edition, and is invalidated before any replacement starts.
    private static void MarkLocalCopy(string library, string id, string? version)
    {
        RememberOrigin(library, origin =>
        {
            var copies = origin.localCopies ?? new Dictionary<string, string>();
            if (version == null && !copies.ContainsKey(id)) return origin;
            var next = new Dictionary<string, string>(copies);
            if (version == null) next.Remove(id);
            else next[id] = version;
            return origin with { localCopies = next };
        });
    }

    private static string? ExistingSource(string library, string? path, bool allowDirectory = false)
    {
        if (path == null || !Path.IsPathFullyQualified(path)) return null;
        // A one-time Easy Setup import may resume from the library itself. Never
        // present an installed asset, a parent of the library, or the app as removable.
        static bool Within(string child, string parent)
        {
            var relative = Path.GetRelativePath(parent, child);
            return !Path.IsPathRooted(relative) && relative != ".."
                && !relative.StartsWith(".." + Path.DirectorySeparatorChar, StringComparison.Ordinal);
        }
        if (!File.Exists(path) && !(allowDirectory && Directory.Exists(path))) return null;
        var app = AppContext.BaseDirectory;
        if (Within(path, library) || Within(library, path) || Within(path, app) || Within(app, path)) return null;
        return path;
    }

    private static FileStorage StorageLocations(string library, string savePath, string region, bool revealSources = false)
    {
        var game = Assets(library, region);
        var software = FindSoftwareFolder(library);
        var origin = ReadOrigins(library);
        return new(Path.GetFullPath(savePath), Path.GetFullPath(AppContext.BaseDirectory),
            !revealSources ? null : ExistingSource(library, region == JpId ? origin.jpGame : region == EuId ? origin.euGame : region == UsId ? origin.usGame : origin.game, allowDirectory: true),
            File.Exists(Path.Combine(game, "sce_sys", "param.sfo")) ? game : null,
            revealSources && software.version != null && software.version == origin.softwareVersion ? ExistingSource(library, origin.software) : null,
            software.directory);
    }

    private sealed record StorageItem(string path, bool folder, string? name = null);

    private static string VideoFolder(string game, string region) =>
        Path.Combine(game,"video",region switch { UsId => "NA", EuId => "EU", JpId => "JA", _ => "E2" });

    // Rebuild this allowlist on each open. The renderer never supplies a filesystem path.
    private async Task<Dictionary<string, StorageItem>> StorageDirectory(string region)
    {
        var state = await ProfileState();
        if (region.Length == 0) region = Edition(state);
        if (region is not (TitleId or UsId or EuId or JpId))
            throw new InvalidOperationException("Неизвестное издание.");
        var library = state.GetProperty("libraryPath").GetString()!;
        var save = state.GetProperty("savePath").GetString()!;
        var profile = Path.GetDirectoryName(ProfileHudFile(save))!;
        var paths = StorageLocations(library,save,region,revealSources: true);
        var items = new Dictionary<string, StorageItem>();
        void Add(string key, string? path, bool folder = true, string? name = null)
        {
            if (string.IsNullOrEmpty(path) || !Path.IsPathFullyQualified(path)) return;
            try
            {
                FileSystemInfo info = folder ? new DirectoryInfo(path) : new FileInfo(path);
                if (info.Exists)
                    items.Add(key,new(info.FullName,folder,name));
            }
            catch (Exception e) when (e is IOException or UnauthorizedAccessException) { /* Optional, unavailable entry. */ }
        }
        var source = chosenTitle == region && chosenGameOrigin != null ? chosenGameOrigin : paths.gameSource;
        Add("gameSource",ExistingSource(library, source, true),Directory.Exists(source));
        Add("game",paths.game);
        if (paths.game is string game)
        {
            if (InstalledVersion(library,region) == "1.02")
            {
                Add("base",Path.Combine(library,"decrypted",region,"app0"));
                Add("patch",Path.Combine(game,"patch1.psa"),false);
            }
            Add("assets",Path.Combine(game,"build.psa"),false);
            Add("video",VideoFolder(game,region));
            Add("audio",Path.Combine(game,"audio"));
            Add("music",Path.Combine(game,"audio","music_bank.fsb"),false);
            Add("vo",Path.Combine(game,"audio","vo"));
            Add("manual",Path.Combine(game,"sce_sys","manual"));
            Add("trophy",Path.Combine(game,"sce_sys","trophy"));
            Add("meta",Path.Combine(game,"sce_sys","param.sfo"),false);
            Add("module",Path.Combine(game,"sce_module"));
        }
        Add("softwareSource",ExistingSource(library, chosenFirmware ?? paths.softwareSource),false);
        Add("software",paths.software);
        if (paths.software is string software)
        {
            Add("os",Path.Combine(software,"os0","us"));
            Add("vs",Path.Combine(software,"vs0"));
        }
        Add("library",library);
        Add("profile",profile);
        foreach (var player in state.GetProperty("profiles").EnumerateArray())
        {
            var id = player.GetProperty("id").GetString();
            if (id == state.GetProperty("active").GetString() || !player.TryGetProperty("directory",out var dir)) continue;
            Add("player-"+id,dir.GetString(),true,player.GetProperty("name").GetString());
        }
        Add("combat",Path.Combine(profile,"fs","reclassified-combat.log"),false);
        Add("practice",Path.Combine(profile,"fs",".local-cheats"));
        Add("manifest",Path.Combine(paths.application,"manifest.json"),false);
        Add("previews",Path.Combine(paths.application,"LauncherWeb","mission-previews"));
        var cache = CacheDir(state);
        if (!string.IsNullOrEmpty(cache))
        {
            Add("receipt",Path.Combine(cache,"reclassified-preflight.txt"),false);
            Add("warm",Path.Combine(cache,"warm.txt"),false);
        }
        items["saves"] = new(paths.saves,true);
        Add("progress",Path.Combine(save,"profile.dat"),false);
        Add("level",Path.Combine(save,"level.dat"),false);
        Add("settings",Path.Combine(profile,"settings.ini"),false);
        Add("hud",ProfileHudFile(save),false);
        Add("sessions",Path.Combine(profile,"playtime-sessions.txt"),false);
        Add("application",paths.application);
        Add("web",Path.Combine(paths.application,"LauncherWeb"));
        var local = Path.Combine(profile,"launcher");
        Add("local",local);
        Add("ini",Path.Combine(local,"settings.ini"),false);
        Add("cache",CacheDir(state));
        Add("log",Path.Combine(local,"launcher.log"),false);
        return items;
    }

    private async Task<string> OpenStorageLocation(string target)
    {
        var parts = target.Split(':',2);
        var items = await StorageDirectory(parts.Length == 2 ? parts[0] : "");
        if (!items.TryGetValue(parts[^1],out var item))
            throw new InvalidOperationException("Файл или папка недоступны.");
        if (parts[^1] == "saves") Directory.CreateDirectory(item.path);
        var info = new System.Diagnostics.ProcessStartInfo(
            Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.Windows),"explorer.exe"))
            { UseShellExecute = false };
        if (!item.folder) info.ArgumentList.Add("/select,");
        info.ArgumentList.Add(item.path);
        using var explorer = System.Diagnostics.Process.Start(info);
        return item.path;
    }

    private async Task RecoverStorage()
    {
        if (storageRecovered) return;
        var legacy = Environment.GetEnvironmentVariable("ATIV_CODBOD_LEGACY_PROFILE");
        if (string.IsNullOrEmpty(legacy)) return;
        var config = Environment.GetEnvironmentVariable("ATIV_CASCADE_STORAGE_CONFIG") ?? Path.Combine(legacy,"launcher","cascade-storage.ini");
        if (File.Exists(Path.Combine(Path.GetDirectoryName(config)!, "cascade-storage-pending.json")))
            await Native("storage-recover");
        storageRecovered = true;
    }

    // Windows supplies the system buttons. Select our own headings and
    // confirmation text from trusted resources using only the UI language.
    private enum DialogLabel
    {
        Folder, Package, Pup, Import, Export, Legacy, PortableFolder, LibraryFolder,
        Portable, Move, SwitchData, CopyData, MoveData, Browser, GameLayout, GameArchive
    }

    private static string DialogCopy(DialogLabel label, string? language)
    {
        // If WebView2 could not start, use the Windows display language.
        var locale = language ?? System.Globalization.CultureInfo.CurrentUICulture.TwoLetterISOLanguageName;
        string TextFor(string ru, string en, string de, string fr, string es, string it, string pl, string ja) =>
            locale switch { "ru" => ru, "de" => de, "fr" => fr, "es" => es, "it" => it, "pl" => pl, "ja" => ja, _ => en };

        return label switch
        {
            DialogLabel.GameArchive => TextFor(
                "Проверьте архив. Выберите одно издание без пароля. Если архивов несколько, распакуйте внешний и попробуйте снова.",
                "Choose one edition in an archive without a password. For nested archives, try unpacking the outer archive first.",
                "Wähle ein Archiv ohne Passwort mit nur einer Ausgabe. Entpacke bei verschachtelten Archiven zuerst das äußere Archiv.",
                "Choisissez une seule édition dans une archive sans mot de passe. Si les archives sont imbriquées, décompressez d’abord l’archive principale.",
                "Elige un archivo sin contraseña con una sola edición. Si contiene otros archivos comprimidos, descomprime primero el exterior.",
                "Scegli un archivio senza password con una sola edizione. Se contiene altri archivi, estrai prima quello esterno.",
                "Wybierz archiwum bez hasła z jednym wydaniem gry. Jeśli zawiera inne archiwa, najpierw rozpakuj archiwum zewnętrzne.",
                "パスワードのないアーカイブで 1 つの地域版を選んでください。入れ子の場合は外側のアーカイブを先に展開してください。"),
            DialogLabel.GameLayout => TextFor(
                "Выберите папку одного издания. У игры и обновления должен совпадать регион.",
                "Select one edition. The game and update must be from the same region.",
                "Wähle eine Ausgabe aus. Spiel und Update müssen aus derselben Region stammen.",
                "Sélectionnez une seule édition. Le jeu et la mise à jour doivent correspondre à la même région.",
                "Elige una sola edición. El juego y la actualización deben ser de la misma región.",
                "Scegli una sola edizione. Il gioco e l’aggiornamento devono essere della stessa regione.",
                "Wybierz jedno wydanie. Gra i aktualizacja muszą pochodzić z tego samego regionu.",
                "エディションを 1 つ選択してください。ゲームと更新データの地域は一致している必要があります。"),
            DialogLabel.Folder => TextFor(
                "Выберите папку с игрой или обновлением",
                "Choose a game or update folder",
                "Spiel- oder Updateordner auswählen",
                "Choisissez le dossier du jeu ou de la mise à jour",
                "Elige la carpeta del juego o de la actualización",
                "Scegli la cartella del gioco o dell’aggiornamento",
                "Wybierz folder z grą lub aktualizacją",
                "ゲームまたはアップデートのフォルダーを選択"),
            DialogLabel.Package => TextFor(
                "Выберите пакет или архив с игрой или обновлением",
                "Choose a game or update package or archive",
                "Paket oder Archiv für das Spiel oder Update auswählen",
                "Choisissez un paquet ou une archive du jeu ou de la mise à jour",
                "Elige un paquete o archivo comprimido del juego o de la actualización",
                "Scegli un pacchetto o un archivio del gioco o dell’aggiornamento",
                "Wybierz pakiet lub archiwum z grą lub aktualizacją",
                "ゲームまたはアップデートのパッケージかアーカイブを選択"),
            DialogLabel.Pup => TextFor(
                "Выберите файл PUP с системным ПО PS Vita",
                "Choose a PS Vita system software PUP file",
                "PUP-Datei mit der PS Vita-Systemsoftware auswählen",
                "Choisissez le fichier PUP du logiciel système PS Vita",
                "Elige el archivo PUP del software del sistema PS Vita",
                "Scegli il file PUP del software di sistema di PS Vita",
                "Wybierz plik PUP z oprogramowaniem systemowym PS Vita",
                "PS Vita のシステムソフトウェアの PUP ファイルを選択"),
            DialogLabel.Import => TextFor(
                "Импорт профиля из ZIP-архива",
                "Import a profile from a ZIP archive",
                "Profil aus einem ZIP-Archiv importieren",
                "Importer un profil depuis une archive ZIP",
                "Importar un perfil desde un archivo ZIP",
                "Importa un profilo da un archivio ZIP",
                "Importuj profil z archiwum ZIP",
                "ZIP ファイルからプロフィールをインポート"),
            DialogLabel.Export => TextFor(
                "Экспорт профиля в ZIP-архив",
                "Export a profile to a ZIP archive",
                "Profil als ZIP-Archiv exportieren",
                "Exporter un profil dans une archive ZIP",
                "Exportar un perfil a un archivo ZIP",
                "Esporta il profilo in un archivio ZIP",
                "Eksportuj profil do archiwum ZIP",
                "プロフィールを ZIP ファイルにエクスポート"),
            DialogLabel.Legacy => TextFor(
                "Выберите папку с расшифрованной копией PCSB00232",
                "Choose the folder containing your decrypted copy of PCSB00232",
                "Ordner mit der entschlüsselten Kopie von PCSB00232 auswählen",
                "Choisissez le dossier contenant votre copie déchiffrée de PCSB00232",
                "Elige la carpeta con tu copia descifrada de PCSB00232",
                "Scegli la cartella con la tua copia decrittata di PCSB00232",
                "Wybierz folder z odszyfrowaną kopią PCSB00232",
                "復号済みの PCSB00232 が入ったフォルダーを選択"),
            DialogLabel.PortableFolder => TextFor(
                "Выберите пустую папку или папку с переносимыми данными Reclassified",
                "Choose an empty folder or one containing portable Reclassified data",
                "Leeren Ordner oder Ordner mit portablen Reclassified-Daten auswählen",
                "Choisissez un dossier vide ou un dossier contenant les données portables de Reclassified",
                "Elige una carpeta vacía o una que contenga datos portátiles de Reclassified",
                "Scegli una cartella vuota o una che contenga i dati portatili di Reclassified",
                "Wybierz pusty folder lub folder z przenośnymi danymi Reclassified",
                "空のフォルダーか Reclassified のポータブルデータが入ったフォルダーを選択"),
            DialogLabel.LibraryFolder => TextFor(
                "Выберите пустую папку для библиотеки Reclassified",
                "Choose an empty folder for your Reclassified library",
                "Leeren Ordner für die Reclassified-Bibliothek auswählen",
                "Choisissez un dossier vide pour la bibliothèque de Reclassified",
                "Elige una carpeta vacía para la biblioteca de Reclassified",
                "Scegli una cartella vuota per la libreria di Reclassified",
                "Wybierz pusty folder na bibliotekę Reclassified",
                "Reclassified のライブラリ用に空のフォルダーを選択"),
            DialogLabel.Portable => TextFor(
                "Переносимые данные",
                "Portable data",
                "Portable Daten",
                "Données portables",
                "Datos portátiles",
                "Dati portatili",
                "Dane przenośne",
                "ポータブルデータ"),
            DialogLabel.Move => TextFor(
                "Перенос библиотеки",
                "Move library",
                "Bibliothek verschieben",
                "Déplacer la bibliothèque",
                "Mover biblioteca",
                "Sposta libreria",
                "Przenieś bibliotekę",
                "ライブラリの移動"),
            DialogLabel.SwitchData => TextFor(
                "Использовать библиотеку, настройки и профили из этой папки?",
                "Switch to the library, settings and profiles in this folder?",
                "Bibliothek, Einstellungen und Profile aus diesem Ordner verwenden?",
                "Utiliser la bibliothèque, les paramètres et les profils de ce dossier ?",
                "¿Usar la biblioteca, los ajustes y los perfiles de esta carpeta?",
                "Vuoi usare la libreria, le impostazioni e i profili di questa cartella?",
                "Czy używać biblioteki, ustawień i profili z tego folderu?",
                "このフォルダーのライブラリ、設定、プロフィールに切り替えますか？"),
            DialogLabel.CopyData => TextFor(
                "Скопировать игровые данные и профили в эту папку и в дальнейшем использовать эти копии? Для запуска по-прежнему потребуется установленная программа.",
                "Copy game data and profiles to this folder and use the copies from now on? Reclassified must still be installed to play.",
                "Spieldaten und Profile in diesen Ordner kopieren und künftig die Kopien verwenden? Zum Spielen muss Reclassified weiterhin installiert sein.",
                "Copier les données du jeu et les profils dans ce dossier et utiliser ces copies à l’avenir ? Reclassified doit rester installé pour jouer.",
                "¿Copiar los datos del juego y los perfiles a esta carpeta y usar las copias a partir de ahora? Reclassified debe seguir instalado para poder jugar.",
                "Vuoi copiare i dati di gioco e i profili in questa cartella e usare le copie d’ora in poi? Per giocare, Reclassified deve rimanere installato.",
                "Czy skopiować dane gry i profile do tego folderu i od teraz używać tych kopii? Aby grać, nadal musisz mieć zainstalowany program Reclassified.",
                "ゲームデータとプロフィールをこのフォルダーにコピーし、今後はコピーを使用しますか？ プレイするには引き続き Reclassified のインストールが必要です。"),
            DialogLabel.MoveData => TextFor(
                "Перенести библиотеку в эту папку после проверки файлов? Профили останутся в прежней папке.",
                "Move the game library to this folder after verifying the files? Profiles will stay in their current folder.",
                "Die Spielbibliothek nach der Dateiprüfung in diesen Ordner verschieben? Die Profile bleiben im bisherigen Ordner.",
                "Déplacer la bibliothèque de jeux dans ce dossier après vérification des fichiers ? Les profils resteront dans leur dossier actuel.",
                "¿Mover la biblioteca de juegos a esta carpeta después de verificar los archivos? Los perfiles se quedarán en su carpeta actual.",
                "Vuoi spostare la libreria dei giochi in questa cartella dopo la verifica dei file? I profili rimarranno nella cartella attuale.",
                "Czy po sprawdzeniu plików przenieść bibliotekę gier do tego folderu? Profile pozostaną w dotychczasowym folderze.",
                "ファイルの確認後にゲームライブラリをこのフォルダーに移動しますか？ プロフィールは現在のフォルダーに残ります。"),
            DialogLabel.Browser => TextFor(
                "Не удалось открыть интерфейс Reclassified. Проверьте, установлен ли Microsoft Edge WebView2 Runtime.",
                "Reclassified could not open its interface. Check that the Microsoft Edge WebView2 Runtime is installed.",
                "Die Oberfläche von Reclassified konnte nicht geöffnet werden. Prüfe, ob die Microsoft Edge WebView2 Runtime installiert ist.",
                "Impossible d’ouvrir l’interface de Reclassified. Vérifiez que Microsoft Edge WebView2 Runtime est installé.",
                "No se pudo abrir la interfaz de Reclassified. Comprueba que Microsoft Edge WebView2 Runtime esté instalado.",
                "Impossibile aprire l’interfaccia di Reclassified. Verifica che Microsoft Edge WebView2 Runtime sia installato.",
                "Nie udało się otworzyć interfejsu Reclassified. Sprawdź, czy środowisko Microsoft Edge WebView2 Runtime jest zainstalowane.",
                "Reclassified の画面を開けませんでした。Microsoft Edge WebView2 Runtime がインストールされているか確認してください。"),
            _ => throw new ArgumentOutOfRangeException(nameof(label))
        };
    }

    private async Task<object?> StorageAction(string action, string? uiLocale)
    {
        var portable = action is "portable-library" or "storage-portable";
        using var picker = new FolderBrowserDialog
        {
            Description = DialogCopy(portable ? DialogLabel.PortableFolder : DialogLabel.LibraryFolder, uiLocale),
            UseDescriptionForTitle = true,
        };
        if (picker.ShowDialog(this) != DialogResult.OK) return null;
        var chosen = Path.GetFullPath(picker.SelectedPath);
        var attach = portable && File.Exists(Path.Combine(chosen, "reclassified-data.json"));
        var title = DialogCopy(portable ? DialogLabel.Portable : DialogLabel.Move, uiLocale);
        var description = DialogCopy(attach ? DialogLabel.SwitchData
            : portable ? DialogLabel.CopyData : DialogLabel.MoveData, uiLocale);
        if (MessageBox.Show(this, description+"\n\n"+chosen, title, MessageBoxButtons.OKCancel,
                            MessageBoxIcon.Question, MessageBoxDefaultButton.Button2) != DialogResult.OK) return null;
        try
        {
            lastTaskLog = await Native((portable ? "storage-portable:" : "storage-move:") + chosen);
        }
        catch
        {
            storageRecovered = false;
            throw;
        }
        return await ProfileState();
    }
}
