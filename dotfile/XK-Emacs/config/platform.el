;;; platform.el --- Portable tool discovery -*- lexical-binding: t; -*-
(require 'subr-x)
(defconst xk-code-root (file-name-as-directory (expand-file-name "../../.." xk-home)))
(defconst xk-desktop (expand-file-name "Desktop/" (or (getenv "USERPROFILE") (expand-file-name "~"))))
(unless (getenv "XK_CP_RS_ROOT")
  (setenv "XK_CP_RS_ROOT" (expand-file-name "CP_rs" xk-desktop)))
(when (eq system-type 'darwin)
  (dolist (path '("/usr/local/bin" "/opt/homebrew/bin" "~/.cargo/bin"))
    (let ((dir (expand-file-name path)))
      (when (file-directory-p dir)
        (add-to-list 'exec-path dir)
        (unless (member dir (parse-colon-path (getenv "PATH")))
          (setenv "PATH" (concat dir path-separator (getenv "PATH"))))))))
(when (eq system-type 'windows-nt)
  (prefer-coding-system 'utf-8-unix)
  (let ((profile (or (getenv "USERPROFILE") (expand-file-name "~"))))
    (dolist (dir (append (mapcar (lambda (sub) (expand-file-name sub profile))
                                 '(".cargo/bin" "go/bin" "AppData/Roaming/npm" "scoop/shims"))
                         '("C:/msys64/ucrt64/bin" "C:/Program Files/LLVM/bin"
                           "C:/Program Files/Git/cmd" "C:/ghcup/bin")))
      (when (and (file-directory-p dir) (not (member dir exec-path)))
        (setq exec-path (append exec-path (list dir)))
        (setenv "PATH" (concat (getenv "PATH") path-separator dir))))))
(defun xk-tool (&rest names)
  (seq-some #'executable-find names))
(defun xk-cp-directory ()
  (let* ((profile (or (getenv "USERPROFILE") (expand-file-name "~")))
         (desktop (expand-file-name "Desktop/CP/" profile)))
    (file-name-as-directory
     (expand-file-name
      (or (getenv "XK_CP_ROOT")
          (and (file-readable-p (expand-file-name "std.cpp" desktop))
               (file-readable-p (expand-file-name "scripts/expand_templates.py" desktop))
               (file-directory-p (expand-file-name "templa" desktop)) desktop)
          (expand-file-name "CP" xk-home))))))
(defun xk-health ()
  "Show the active configuration and detected tools."
  (interactive)
  (with-help-window "*XK Health*"
    (princ (format "Emacs %s / %s\n%s\nCP  %s\n\n" emacs-version system-type xk-home xk-contest-cpp-root))
    (dolist (name (list xk-contest-cpp-compiler "clangd" "clang-format" "python3" "python" "py"
                        "git" "lazygit" "go" "gopls" "rust-analyzer" "cargo" "opam" "tinymist"
                        "java" "jdtls" "typescript-language-server" "lua-language-server"
                        "haskell-language-server-wrapper" "pyright-langserver" doc-view-ghostscript-program))
      (princ (format "%-30s %s\n" name (or (executable-find name) "未找到"))))))
