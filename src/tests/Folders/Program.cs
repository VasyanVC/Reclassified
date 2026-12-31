// Exercise discovery only. Actual SFO identities are checked by the native importer.
var scratch = Directory.CreateTempSubdirectory("reclassified-folders-");
string Component(string name)
{
    var folder = Path.GetFullPath(name, scratch.FullName);
    var meta = Directory.CreateDirectory(Path.Combine(folder, "sce_sys"));
    File.WriteAllText(Path.Combine(meta.FullName, "param.sfo"), "");
    return folder;
}
void Expect(params string[] paths)
{
    var found = GameFolderSearch.Find(scratch.FullName);
    if (!found.Order().SequenceEqual(paths.Order())) throw new Exception("Unexpected components");
}
void Reject()
{
    try { GameFolderSearch.Find(scratch.FullName); }
    catch (InvalidDataException) { return; }
    throw new Exception("Ambiguous or empty directory accepted");
}

try
{
    Reject();
    var game = Component("自分のゲーム/wrong-region/other");
    Component("自分のゲーム/wrong-region/other/models/unrelated");
    Expect(game);
    var update = Component("Обновление/anything");
    Expect(game, update);
    var view = Component("derived");
    File.WriteAllText(Path.Combine(view, "build.psa"), "");
    File.WriteAllText(Path.Combine(view, "patch1.psa"), "");
    Expect(game, update);
    Component("duplicate");
    Reject();
    Console.WriteLine("Passed folder discovery checks");
}
finally { scratch.Delete(recursive: true); }
