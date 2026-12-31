"""Move a Reclassified library or activate a relocatable library/profile bundle."""
import argparse
import contextlib
import hashlib
import json
import os
from pathlib import Path
import shutil
import tempfile
import uuid

BUNDLE = "reclassified-data.json"
CONFIG = "cascade-storage.ini"
PENDING = "cascade-storage-pending.json"
VERSION = "Reclassified data 1"


def game_root(library):
    for title in ("PCSB00232", "PCSE00097", "PCSB00213", "PCSG00135"):
        path = library / "decrypted" / title
        if path.is_dir() and not is_link(path):
            return path
    raise ValueError("No supported regional game directory")


def atomic(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    file = tempfile.NamedTemporaryFile(mode="w", encoding="utf-8", dir=path.parent, delete=False)
    temporary = Path(file.name)
    try:
        with file:
            file.write(text)
            file.flush()
            os.fsync(file.fileno())
        os.replace(temporary, path)
    finally:
        temporary.unlink(missing_ok=True)


def relative(path, anchor):
    try:
        return os.path.relpath(path, anchor)
    except ValueError:
        return str(path)


def is_link(path):
    return path.is_symlink() or path.is_junction()


def signature(path):
    info = path.stat(follow_symlinks=False)
    return (info.st_ino, info.st_size, info.st_mtime_ns)


def profile_id(name):
    return len(name)==32 and all(c in "0123456789abcdef" for c in name)


def digest(path):
    with path.open("rb") as file:
        return hashlib.file_digest(file,"sha256").digest()


def make_directory_link(path, target):
    if os.name == "nt":
        import _winapi
        _winapi.CreateJunction(str(target), str(path))
    else:
        path.symlink_to(target, target_is_directory=True)


class Transfer:
    def __init__(self, source, destination, mappings, portable, moving=False, excluded=()):
        self.source = source
        self.destination = destination
        self.mappings = mappings
        self.portable = portable
        self.moving = moving
        self.excluded = set(excluded)
        self.identities = {}
        self.hardlinks = {}
        self.mounts = []
        self.verified = 0

    def mapped(self, path):
        resolved = path.resolve(strict=True)
        for old, new in self.mappings:
            if resolved.is_relative_to(old):
                return new / resolved.relative_to(old)
        if self.portable:
            raise ValueError(f"Portable data depends on a folder outside the selected library: {resolved}")
        return resolved

    def copy(self, src, dest):
        directory_state = signature(src)
        dest.mkdir()
        entries = list(src.iterdir())
        for path in entries:
            if path in self.excluded:
                continue
            target = dest / path.name
            final = self.destination / path.relative_to(self.source)
            before = signature(path)
            self.identities[path.relative_to(self.source)] = before
            if path.name == "app0.link" and path.parent.name == "fs":
                if is_link(path):
                    raise ValueError("Unexpected linked mount descriptor")
                if is_link(path.with_suffix("")):
                    continue
                old = path.parent / path.read_text(encoding="utf-8-sig").strip()
                target.write_text(relative(self.mapped(old), final.parent)+"\n", encoding="utf-8")
            elif is_link(path):
                old = path.resolve(strict=True)
                location = self.mapped(old)
                if path.name == "app0" and path.parent.name == "fs" and old.is_dir():
                    (dest / "app0.link").write_text(relative(location, final.parent)+"\n", encoding="utf-8")
                    self.mounts.append(path.relative_to(self.source).as_posix())
                else:
                    # Relative links survive relocation of the whole data bundle.
                    target.symlink_to(relative(location, final.parent), target_is_directory=old.is_dir())
            elif path.is_dir():
                self.copy(path, target)
            elif path.is_file():
                info = path.stat()
                key = (info.st_dev,info.st_ino) if info.st_nlink>1 and info.st_ino else None
                # A move can share extents with the source until commit. Portable copies must be independent.
                same_file = self.hardlinks.get(key)
                if same_file is None and self.moving:
                    same_file = path
                if same_file is not None:
                    try:
                        os.link(same_file,target)
                    except OSError:
                        pass
                if not target.exists():
                    shutil.copy2(path,target)
                    if digest(path) != digest(target):
                        raise OSError(f"File verification failed: {path.name}")
                if signature(path) != before:
                    raise OSError(f"Source changed while copying: {path.name}")
                if key is not None:
                    self.hardlinks[key] = target
                self.verified += 1
            else:
                raise ValueError(f"Unsupported library member: {path.name}")
        if signature(src)!=directory_state:
            raise OSError(f"Source directory changed while copying: {src.name}")
        self.identities[src.relative_to(self.source)] = directory_state


def configured(config, library, baseline, store, portable):
    path_value = lambda value: relative(value, config.parent)
    for path in (library, baseline, store):
        if any(c in str(path) for c in "\r\n"):
            raise ValueError("Invalid directory name")
    return (f"library={path_value(library)}\nlegacy={path_value(baseline)}\nstore={path_value(store)}\n"
            f"portable={int(portable)}\n")


def profile_mounts(baseline, store, old_library, new_library):
    profiles = [baseline]
    if store.is_dir():
        profiles += [p for p in store.iterdir() if profile_id(p.name)]
    for profile in profiles:
        fs = profile / "fs"
        link = fs / "app0.link"
        if is_link(profile) or is_link(fs) or is_link(link) or not link.is_file():
            continue
        target = (fs / link.read_text(encoding="utf-8-sig").strip()).resolve()
        if target.is_relative_to(old_library):
            yield link, relative(new_library / target.relative_to(old_library),fs)+"\n"


def restore_library_mounts(library, receipt):
    for member in receipt.get("mounts", []):
        mount = library / member
        descriptor = mount.with_suffix(".link")
        # A receipt is allowed to repair only app0 mount points within this copy.
        if (mount.name!="app0" or mount.parent.name!="fs" or not mount.parent.resolve().is_relative_to(library)
                or not descriptor.is_file() or is_link(descriptor)):
            raise ValueError("Invalid game library mount")
        target = (mount.parent/descriptor.read_text(encoding="utf-8-sig").strip()).resolve(strict=True)
        if not target.is_dir() or (receipt["portable"] and not target.is_relative_to(library)):
            raise ValueError("Invalid game mount target")
        if os.path.lexists(mount):
            if not is_link(mount):
                raise ValueError("The game mount is occupied")
            if mount.resolve()==target:
                continue
            if mount.is_junction():
                mount.rmdir()
            else:
                mount.unlink()
        try:
            mount.symlink_to(relative(target,mount.parent),target_is_directory=True)
        except OSError:
            make_directory_link(mount,target)


def finish_move(journal):
    if not journal.is_file():
        return
    record = json.loads(journal.read_text(encoding="utf-8"))
    src, dest = Path(record["source"]), Path(record["dest"])
    backup = src.with_name(".reclassified-move-"+record["id"])
    if len(record["id"])!=32 or any(c not in "0123456789abcdef" for c in record["id"]):
        raise ValueError("Invalid relocation receipt")
    manifest = json.loads((dest.parent/BUNDLE).read_text(encoding="utf-8"))
    if (manifest.get("id") != record["id"] or manifest.get("format") != VERSION or
            not game_root(dest).is_dir() or dest.name!="library" or
            src==src.parent or src.resolve().is_relative_to(backup) or is_link(backup)):
        raise ValueError("Relocation receipt does not match the verified destination")
    restore_library_mounts(dest,manifest)
    owned = backup if backup.exists() else src
    if not is_link(owned):
        identity = owned.stat()
        if [identity.st_dev, identity.st_ino] != record["sourceIdentity"]:
            raise ValueError("The original library was replaced after verification")
    baseline, store = Path(record["legacy"]), Path(record["store"])
    config = journal.with_name(CONFIG)
    if config.name != record.get("configName"):
        raise ValueError("Unexpected configuration path in relocation receipt")
    for link, value in profile_mounts(baseline, store, src, dest):
        atomic(link, value)
    atomic(config, configured(config, dest, baseline, store, False))
    if backup.exists() and src.exists() and not is_link(src):
        raise ValueError("Original path is in use; the verified data remains at the destination")
    if not backup.exists() and not is_link(src):
        if not game_root(src).is_dir():
            raise ValueError("Cannot verify source library")
        src.rename(backup)
    if not os.path.lexists(src):
        try:
            make_directory_link(src,dest)
        except OSError:
            if backup.exists():
                backup.rename(src)
            raise
    if not is_link(src) or src.resolve()!=dest.resolve():
        raise ValueError("Original library path now points elsewhere")
    if backup.exists():
        shutil.rmtree(backup)
    journal.unlink()


def verify_bundle(destination):
    library = destination/"library"
    profiles = destination/"profiles"
    legacy = profiles/"default"
    store = profiles/"personal"
    receipt = json.loads((destination / BUNDLE).read_text(encoding="utf-8"))
    if receipt.get("format") != VERSION or receipt.get("portable") is not True:
        raise ValueError("Invalid portable data receipt")
    for path in (library,game_root(library),profiles,legacy,store):
        if not path.is_dir() or not path.resolve().is_relative_to(destination):
            raise ValueError("Missing or external portable data folder")
    for profile in [legacy, *(p for p in store.iterdir() if profile_id(p.name))]:
        descriptor = profile/"fs"/"app0.link"
        settings = profile/"settings.ini"
        if (is_link(profile) or not settings.is_file() or not settings.resolve().is_relative_to(profile)
                or not descriptor.is_file() or not descriptor.resolve().is_relative_to(profile)):
            raise ValueError("Invalid portable profile")
        value = Path(descriptor.read_text(encoding="utf-8-sig").strip())
        mounted = (descriptor.parent/value).resolve(strict=True)
        if value.is_absolute() or not mounted.is_dir() or not mounted.is_relative_to(library):
            raise ValueError("Portable game mount points outside its library")
    return receipt


def relocate(mode, target, env, config):
    journal = config.with_name(PENDING)
    finish_move(journal)
    if mode == "recover":
        return
    src = Path(env["ATIV_DUMP"]).resolve()
    baseline = Path(env["ATIV_CODBOD_LEGACY_PROFILE"]).resolve()
    store = Path(env["ATIV_CODBOD_PROFILE_STORE"]).resolve()
    selected = Path(target).absolute()
    if is_link(selected):
        raise ValueError("Choose a real destination folder")
    destination = selected.resolve(strict=True)
    portable = mode == "portable"
    library = destination/"library"
    legacy = destination/"profiles"/"default" if portable else baseline
    profiles = destination/"profiles"/"personal" if portable else store
    if portable and (destination / BUNDLE).is_file():
        restore_library_mounts(library,verify_bundle(destination))
        atomic(config,configured(config,library,legacy,profiles,True))
        return
    if not game_root(src).is_dir() or src==src.parent:
        raise ValueError("Active game library was not found")
    if any(destination.iterdir()):
        raise ValueError("Choose an empty destination folder")
    sources = [src, baseline, store, config.parent]
    if any(destination.is_relative_to(path) or path.is_relative_to(destination) for path in sources):
        raise ValueError("The destination must be separate from the library and profiles")
    if not destination.parent.is_dir():
        raise ValueError("Missing destination parent")
    token = uuid.uuid4().hex
    stage = Path(tempfile.mkdtemp(prefix=".reclassified-stage-",dir=destination.parent))
    installed = False
    mappings = [(src,library)]
    if portable:
        mappings += [(baseline,legacy),(store,profiles)]
    else:
        mappings += [(baseline,baseline),(store,store)]
    transfers = []
    try:
        work = Transfer(src,library,mappings,portable,moving=not portable)
        work.copy(src,stage/"library")
        transfers.append(work)
        if portable:
            (stage/"profiles").mkdir()
            for old, new in [(baseline,legacy),(store,profiles)]:
                output = stage/new.relative_to(destination)
                if not old.exists():
                    output.mkdir()
                    continue
                if old==baseline:
                    excluded = [old/"launcher"/name for name in (CONFIG,PENDING,"cascade-storage.lock")]
                    excluded.extend(old.glob(".progress-backup-*"))
                else:
                    excluded = [p for p in old.iterdir() if p.name not in {"active.txt", "default-deleted"} and not profile_id(p.name)]
                    for p in old.iterdir():
                        if profile_id(p.name) and not is_link(p) and p.is_dir():
                            excluded.extend(p.glob(".progress-backup-*"))
                work = Transfer(old,new,mappings,True,excluded=excluded)
                work.copy(old,output)
                transfers.append(work)
        for work in transfers:
            if any(signature(work.source/key)!=value for key,value in work.identities.items()):
                raise OSError("The source changed while it was being verified")
        receipt = {"format":VERSION,"id":token,"portable":portable,"mounts":transfers[0].mounts}
        (stage/BUNDLE).write_text(json.dumps(receipt),encoding="utf-8")
        if portable:
            verify_bundle(stage)
        destination.rmdir()
        stage.rename(destination)
        installed = True
        if portable:
            restore_library_mounts(library,receipt)
            atomic(config,configured(config,library,legacy,profiles,True))
        else:
            identity = src.stat()
            atomic(journal,json.dumps({"id":token,"source":str(src),"dest":str(library),"configName":config.name,
                                       "sourceIdentity":[identity.st_dev,identity.st_ino],
                                       "legacy":str(baseline),"store":str(store)}))
            finish_move(journal)
    finally:
        if not installed and stage.exists():
            shutil.rmtree(stage)
            if not destination.exists():
                destination.mkdir()
    print(f"Verified {sum(t.verified for t in transfers)} files. Active library: {library}")


@contextlib.contextmanager
def migration_lock(path):
    with path.open("a+b") as lock:
        if os.name == "nt":
            import msvcrt
            lock.seek(0)
            msvcrt.locking(lock.fileno(), msvcrt.LK_NBLCK, 1)
        else:
            import fcntl
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        yield


def migrate(mode, target, env):
    config = Path(env.get("ATIV_CASCADE_STORAGE_CONFIG") or
                  str(Path(env["ATIV_CODBOD_LEGACY_PROFILE"])/"launcher"/CONFIG)).absolute()
    config.parent.mkdir(parents=True, exist_ok=True)
    with migration_lock(config.with_name("cascade-storage.lock")):
        relocate(mode,target,env,config)


if __name__ == "__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode",choices=("move","portable","recover"))
    parser.add_argument("target",nargs="?",type=Path)
    args=parser.parse_args()
    if args.mode!="recover" and args.target is None:
        parser.error("Choose a destination")
    try:
        migrate(args.mode,args.target,os.environ)
    except (OSError,ValueError,KeyError) as error:
        parser.exit(1,f"Storage operation: {error}\n")
