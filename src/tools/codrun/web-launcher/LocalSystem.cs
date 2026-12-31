using System.Security.Cryptography;

internal sealed partial record SonyPup
{
    internal static string? VerifiedFolder(string selection)
    {
        foreach (var from in new[]{selection, Path.Combine(selection,Current.Version),
                 Path.Combine(selection,"firmware",Current.Version),Path.Combine(selection,"Data","Library","firmware",Current.Version)})
        {
            if (!Directory.Exists(from)) continue;
            try
            {
                if (Components.Value.All(pair => Matches(Path.Combine(from, pair.Key), pair.Value))) return from;
            }
            catch (Exception ex) when (ex is IOException or UnauthorizedAccessException) { }
        }
        return null;
    }

    private static bool Matches(string path, string hash)
    {
        using var stream = File.OpenRead(path);
        return Convert.ToHexString(SHA256.HashData(stream)).Equals(hash,StringComparison.OrdinalIgnoreCase);
    }

    internal static void CopyPrepared(string from, string library)
    {
        var firmware=Path.Combine(library,"firmware");
        Directory.CreateDirectory(firmware);
        if ((File.GetAttributes(firmware)&FileAttributes.ReparsePoint)!=0) throw new IOException("Invalid system software path.");
        if (InstalledVersion(library) == Current.Version) return;
        var dest=Path.Combine(firmware,Current.Version);
        var staging = Directory.CreateDirectory(Path.Combine(firmware,".rc-system-"+Guid.NewGuid().ToString("N")));
        try
        {
            foreach (var pair in Components.Value)
            {
                var path=Path.Combine(staging.FullName,pair.Key);
                Directory.CreateDirectory(Path.GetDirectoryName(path)!);
                File.Copy(Path.Combine(from,pair.Key),path);
                if (!Matches(path,pair.Value)) throw new InvalidDataException("Invalid system software.");
            }
            string? old=null;
            if (Directory.Exists(dest))
            {
                if ((File.GetAttributes(dest)&FileAttributes.ReparsePoint)!=0) throw new IOException("Invalid destination.");
                old=dest+".old-"+Guid.NewGuid().ToString("N");
                Directory.Move(dest,old);
            }
            try { Directory.Move(staging.FullName,dest); }
            catch
            {
                if (old!=null && !Directory.Exists(dest)) Directory.Move(old,dest);
                throw;
            }
        }
        finally { if (Directory.Exists(staging.FullName)) Directory.Delete(staging.FullName,true); }
    }
}

internal sealed partial class Shell
{
    private async Task<object?> SelectPreparedSystem(string? locale)
    {
        var prompt=locale switch
        {
            "ru"=>"Выберите папку с подготовленным системным ПО PS Vita 3.74",
            "de"=>"Ordner mit der vorbereiteten PS Vita-Systemsoftware 3.74 auswählen",
            "fr"=>"Choisissez le dossier du logiciel système PS Vita 3.74 déjà préparé",
            "es"=>"Elige la carpeta del software del sistema PS Vita 3.74 ya preparado",
            "it"=>"Seleziona la cartella del software di sistema PS Vita 3.74 già preparato",
            "pl"=>"Wybierz folder z przygotowanym oprogramowaniem systemowym PS Vita 3.74",
            "ja"=>"準備済みのPS Vitaシステムソフトウェア3.74のフォルダーを選択してください",
            _=>"Select your prepared PS Vita 3.74 system software folder"
        };
        using var picker=new FolderBrowserDialog { Description=prompt,UseDescriptionForTitle=true,ShowNewFolderButton=false };
        if (picker.ShowDialog(this)!=DialogResult.OK) return null;
        var path = picker.SelectedPath;
        var folder = await Task.Run(()=>SonyPup.VerifiedFolder(path));
        if (folder==null) throw new InvalidDataException(prompt);
        chosenFirmware=folder;
        chosenFirmwareVersion=SonyPup.Current.Version;
        return new { name=Path.GetFileName(folder),version=chosenFirmwareVersion };
    }

    private async Task<object> ReportBuildProgress(Func<Task<System.Text.Json.JsonElement>> action)
    {
        var filename=Path.Combine(AppContext.BaseDirectory,"..","..",ManagedByRL ? "recompdata" : "Data","Build","progress.txt");
        string last="";
        using var timer = new System.Windows.Forms.Timer { Interval=900 };
        timer.Tick+=(_,_)=>{
            try
            {
                if (!File.Exists(filename)) return;
                var step=File.ReadAllText(filename);
                if (step!=last && step is "analyze" or "recompile" or "build")
                {
                    last=step;
                    Respond(new {localBuild=step});
                }
            }
            catch (Exception ex) when (ex is IOException or UnauthorizedAccessException) { }
        };
        timer.Start();
        try { return await action(); }
        finally { timer.Stop(); }
    }
}
