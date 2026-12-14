XK Emacs  •  macOS / Windows
推荐使用与测试机相同的 GNU Emacs 30.2，或更新的兼容版本。压缩包包含配置与插件源码，Emacs 和外部开发工具由系统提供。

Windows 快速开始
1. 将整个压缩包解压至可写目录，例如 D:\Tools。进入 XK-Emacs，双击 Start-Windows.cmd。
   首次找不到程序时选择 Emacs 的 bin\runemacs.exe。也可手动执行 runemacs.exe --init-directory="D:\Tools\XK-Emacs\config"。
2. 便携启动会使用 config 下的配置。可给 Start-Windows.cmd 建桌面快捷方式。
3. 希望从普通 Emacs 入口启动时，在刚打开的 Emacs 中按 Alt+x，输入 load-file，选择 Install-Windows.el。
   此步仅适用于没有现存启动配置的账户。检测到旧配置时继续使用独立启动器。
   在空配置账户中会生成 ~/.emacs.d/early-init.el、init.el 和 xk-portable 目录。要撤销时退出 Emacs，将这三个新建项移到备份目录。
4. Ctrl 对应 C，Alt 对应 M。按 C-c ? 查看速查表，Alt+x xk-health 查看当前路径与工具。
   C-c d 打开 Dirvish，n 在当前目录新建文件，+ 创建目录，h 返回上级，j/k 移动，l 打开。
   C-c g 在 Windows 启动独立 Lazygit 控制台，找不到 Lazygit 时进入 Magit。需有 Git。
   图标使用系统 Emoji，Windows 的字体和颜色效果取决于 Emacs 的显示后端。

macOS
在原机器执行 python3 ~/Documents/ChatGPT/XK/XK-Emacs/Install-Mac.py
脚本会先复制同级的 XK-Emacs.zip 到桌面，再比对原配置。入口或模块有变动时停止切换。
脚本把修复版放入 ~/.emacs.d/xk-portable，备份 ~/.emacs 后切换入口。旧模块留在原位置。
今后修改 ~/.emacs.d/xk-portable/init.el 和其中的 xk/，自定义设置仍使用 ~/.emacs.custom.el。
重启后用 Control+x 输入 xk-health 检查。Command 对应 C，Control 或左 Option 对应 M。
回退时使用脚本输出的 cp 命令恢复 ~/.emacs，然后重启。original 内含打包时的原始入口和模块。
如仅需在其他 Mac 上试用，可用 Emacs --init-directory 指向解压后的 config 目录。

开发工具
包内附有当前 ELPA 插件源码、9 个本地语言模块、XK 模块和 CP 模板。未复制编辑历史、凭证、编译缓存、个人 Agenda 文档或 Git 仓库。
C++ 使用支持 C++23 的 GCC，Windows 推荐 MSYS2 UCRT64 的 g++，另装 Python 3.10+ 与 LLVM 的 clangd、clang-format。
可在系统环境变量中设置 XK_CXX 为编译器完整路径，XK_CP_ROOT 为包含 std.cpp、templa、scripts/expand_templates.py 的 CP 目录。
默认优先使用用户目录下完整的 Desktop/CP，否则使用内置 CP。C-c C-t 插模板，C-c C-r 编译、展开和运行。
其他按需安装到 PATH 的工具包括 pyright-langserver、gopls 和 Go、rust-analyzer 和 Cargo、jdtls 和 JDK、typescript-language-server 和 Node.js、lua-language-server、tinymist、HLS 和匹配项目的 GHC。
OCaml 使用 opam switch 中的 ocaml-lsp-server、utop 和 ocamlformat。PDF 使用 Ghostscript，Windows 需能找到 gswin64c.exe。
如有 Microsoft Store 的 Python 占位程序，请先确保 py 或 python 能执行实际的 Python 3。
