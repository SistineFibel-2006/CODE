"""Copy the portable archive to Desktop and activate a backed-up Mac profile."""
from pathlib import Path
import datetime
import os
import shutil
import subprocess
import tempfile

base = Path(__file__).resolve().parent
emacs = Path("/Applications/Emacs.app/Contents/MacOS/Emacs-arm64-11")


def install(home, archive):
    stamp = datetime.datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    desktop = home / "Desktop"
    desktop.mkdir(exist_ok=True)
    target = desktop / "XK-Emacs.zip"
    if target.exists() and not target.samefile(archive):
        target = desktop / f"XK-Emacs-{stamp}.zip"
    if not target.exists():
        with archive.open('rb') as src, target.open('xb') as dst:
            shutil.copyfileobj(src, dst)
    print("桌面副本", target)
    init = home / ".emacs"
    loader = b';; XK portable Mac loader\n(setq xk-mac-installed t)\n(load (expand-file-name "~/.emacs.d/xk-portable/init.el"))\n'
    if init.read_bytes() == loader:
        print("已经启用修复版。")
        return
    if init.is_symlink() or init.read_bytes() != (base / 'original/dot-emacs').read_bytes():
        raise SystemExit("原启动配置已变化，桌面副本已保存，请先核对差异。")
    for folder, old in [('xk', '.emacs.d/xk'), ('local', '.emacs.local'), ('rc', '.emacs.rc')]:
        for p in (base / 'original' / folder).glob('*.el'):
            if p.read_bytes() != (home / old / p.name).read_bytes():
                raise SystemExit(f"{p.name} 已变化，已保留当前配置。")
    profile = home / ".emacs.d/xk-portable"
    if profile.exists():
        raise SystemExit(f"已存在 {profile}，已保留当前配置。")
    backup = home / f".emacs.before-XK-{stamp}"
    shutil.copy2(init, backup)
    print("原入口备份", backup)
    with tempfile.TemporaryDirectory(dir=profile.parent) as tmp:
        stage = Path(tmp) / 'xk-portable'
        shutil.copytree(base / 'config', stage)
        subprocess.run([str(emacs), '--batch', '-Q', '--init-directory=' + str(stage),
                        '-l', str(stage / 'init.el'), '--eval',
                        "(progn (setq kill-emacs-hook nil) (unless (featurep 'xk-dirvish) (error \"XK init failed\")))"], check=True)
        entry = Path(tmp) / "loader"
        entry.write_bytes(loader)
        shutil.copymode(init, entry)
        if backup.read_bytes() != init.read_bytes():
            raise SystemExit("配置已变化，停止切换。")
        stage.rename(profile)
        try:
            os.replace(entry, init)
        except OSError:
            profile.rename(stage)
            raise
    print("已启用，重启 Emacs 后用 M-x xk-health 查看。恢复命令如下")
    print(f"cp '{backup}' '{init}'")


if __name__ == '__main__':
    archive = base.parent / 'XK-Emacs.zip'
    if not archive.exists():
        raise SystemExit("请将 XK-Emacs.zip 放在解压得到的 XK-Emacs 文件夹旁。")
    install(Path.home(), archive)
