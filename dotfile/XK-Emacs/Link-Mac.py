from pathlib import Path
import sys,shutil,tempfile,subprocess
if sys.platform!="darwin": sys.exit("macOS only")
entry=Path(__file__).resolve().parent/"config/xk-start.el"
target=Path.home()/".emacs"
if target.is_symlink(): sys.exit("Refusing to replace symlink ~/.emacs")
import json
loader="(setq package-enable-at-startup nil)\n(load "+json.dumps(str(entry),ensure_ascii=False)+")\n"
if target.exists() and target.read_bytes()==loader.encode(): sys.exit(0)
if target.exists():
    backup=Path(tempfile.mkdtemp(prefix=".xk-backup-",dir=Path.home()))/"dot-emacs"
    shutil.copy2(target,backup)
    print("Mac backup:",backup)
with tempfile.NamedTemporaryFile(dir=Path.home(),delete=False) as f:
    f.write(loader.encode())
Path(f.name).replace(target)
print("Mac linked:",entry)
