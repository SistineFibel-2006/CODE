;;; init.el --- XK portable setup
(defconst xk-home (file-name-directory (file-truename load-file-name)))
(require 'package)
(setq user-emacs-directory (file-name-as-directory
                             (expand-file-name "XK-Emacs/" (or (getenv "LOCALAPPDATA")
                                                                (expand-file-name "~/.cache/"))))
      custom-file (expand-file-name "custom.el" user-emacs-directory)
      package-user-dir (expand-file-name "elpa" xk-home))
(make-directory user-emacs-directory t)
(unless (file-exists-p custom-file)
  (copy-file (expand-file-name "custom.el" xk-home) custom-file))
(package-initialize)
(dolist (dir '("local" "xk"))
  (add-to-list 'load-path (expand-file-name dir xk-home)))
(load (expand-file-name "platform.el" xk-home) nil t)

(when (eq system-type 'darwin) (setq ns-pop-up-frames nil))

;; Command = Control（C），物理 Control 和左 Option = Meta（M）。
(when (eq system-type 'darwin)
  (setq ns-command-modifier 'control
        ns-control-modifier 'meta
        ns-alternate-modifier 'meta
        ns-right-alternate-modifier 'none))

(load (expand-file-name "rc/rc.el" xk-home))

(load (expand-file-name "rc/misc-rc.el" xk-home))
(load (expand-file-name "rc/org-mode-rc.el" xk-home))
(load (expand-file-name "rc/autocommit-rc.el" xk-home))

;;; Appearance
(defun rc/get-default-font ()
  (cond
   ((eq system-type 'windows-nt) (if (find-font (font-spec :family "Iosevka")) "Iosevka-20" "Consolas-13"))
   ((eq system-type 'gnu/linux) "Iosevka-20")
   ((eq system-type 'darwin)
    (cond ((find-font (font-spec :family "Iosevka")) "Iosevka-20")
          ((find-font (font-spec :family "Fira Code")) "Fira Code-18")
          (t "Menlo-18")))
   (t "Monospace-14")))

(add-to-list 'default-frame-alist `(font . ,(rc/get-default-font)))

(when (fboundp 'tool-bar-mode) (tool-bar-mode -1))
(menu-bar-mode 0)
(when (fboundp 'scroll-bar-mode) (scroll-bar-mode -1))
(column-number-mode 1)
(show-paren-mode 1)

;; Sublime 经典 Monokai 风格，无需额外安装主题包。
(deftheme xk-monokai "Monokai-inspired dark theme.")
(custom-theme-set-faces
 'xk-monokai
 '(default ((t (:background "#272822" :foreground "#F8F8F2"))))
 '(cursor ((t (:background "#D7A0B9"))))
 '(fringe ((t (:background "#272822"))))
 '(region ((t (:background "#49483E"))))
 '(highlight ((t (:background "#3E3D32"))))
 '(hl-line ((t (:background "#30312B"))))
 '(font-lock-comment-face ((t (:foreground "#75715E" :slant italic))))
 '(font-lock-comment-delimiter-face ((t (:inherit font-lock-comment-face))))
 '(font-lock-keyword-face ((t (:foreground "#F92672" :weight normal))))
 '(font-lock-builtin-face ((t (:foreground "#66D9EF"))))
 '(font-lock-type-face ((t (:foreground "#66D9EF"))))
 '(font-lock-function-name-face ((t (:foreground "#A6E22E"))))
 '(font-lock-variable-name-face ((t (:foreground "#F8F8F2"))))
 '(font-lock-string-face ((t (:foreground "#E6DB74"))))
 '(font-lock-doc-face ((t (:foreground "#E6DB74"))))
 '(font-lock-constant-face ((t (:foreground "#AE81FF"))))
 '(font-lock-number-face ((t (:foreground "#AE81FF"))))
 '(font-lock-warning-face ((t (:foreground "#F92672" :weight bold))))
 '(minibuffer-prompt ((t (:foreground "#66D9EF" :weight bold))))
 '(line-number ((t (:inherit default :foreground "#75715E" :background "#272822"))))
 '(line-number-current-line ((t (:inherit default :foreground "#F8F8F2" :background "#272822"))))
 '(mode-line ((t (:background "#3E3D32" :foreground "#F8F8F2" :box nil))))
 '(mode-line-inactive ((t (:background "#20211C" :foreground "#909080" :box nil))))
 '(isearch ((t (:background "#E6DB74" :foreground "#272822"))))
 '(lazy-highlight ((t (:background "#49483E" :foreground "#E6DB74"))))
 '(show-paren-match ((t (:background "#49483E" :foreground "#A6E22E" :weight bold))))
 '(show-paren-mismatch ((t (:background "#F92672" :foreground "#F8F8F2"))))
 '(link ((t (:foreground "#66D9EF" :underline t))))
 '(company-tooltip ((t (:background "#3E3D32" :foreground "#F8F8F2"))))
 '(company-tooltip-selection ((t (:background "#49483E"))))
 '(company-tooltip-common ((t (:foreground "#A6E22E" :weight bold)))))
(mapc #'disable-theme custom-enabled-themes)
(enable-theme 'xk-monokai)
;; (rc/require-theme 'zenburn)
;; (load-theme 'adwaita t)



;;; ido
(rc/require 'smex 'ido-completing-read+)

(require 'ido-completing-read+)

(ido-mode 1)
(ido-everywhere 1)
(ido-ubiquitous-mode 1)

(global-set-key (kbd "M-x") 'smex)
(global-set-key (kbd "C-c C-c M-x") 'execute-extended-command)
(global-set-key (kbd "C-c b") #'ido-switch-buffer)

;;; c-mode
(setq-default c-basic-offset 4
              c-default-style '((java-mode . "java")
                                (awk-mode . "awk")
                                (other . "bsd")))

(add-hook 'c-mode-hook (lambda ()
                         (interactive)
                         (c-toggle-comment-style -1)))

;;; Paredit
(rc/require 'paredit)

(defun rc/turn-on-paredit ()
  (interactive)
  (paredit-mode 1))

(add-hook 'emacs-lisp-mode-hook  'rc/turn-on-paredit)
(add-hook 'clojure-mode-hook     'rc/turn-on-paredit)
(add-hook 'lisp-mode-hook        'rc/turn-on-paredit)
(add-hook 'common-lisp-mode-hook 'rc/turn-on-paredit)
(add-hook 'scheme-mode-hook      'rc/turn-on-paredit)
(add-hook 'racket-mode-hook      'rc/turn-on-paredit)

;;; Emacs lisp
(add-hook 'emacs-lisp-mode-hook
          '(lambda ()
             (local-set-key (kbd "C-c C-j")
                            (quote eval-print-last-sexp))))
(add-to-list 'auto-mode-alist '("/Cask\\'" . emacs-lisp-mode))

;;; uxntal-mode

(rc/require 'uxntal-mode)

;;; Haskell mode
(rc/require 'haskell-mode)

(setq haskell-process-type 'cabal-new-repl)
(setq haskell-process-log t)

(add-hook 'haskell-mode-hook 'haskell-indent-mode)
(add-hook 'haskell-mode-hook 'interactive-haskell-mode)
(add-hook 'haskell-mode-hook 'haskell-doc-mode)



(require 'fasm-mode)
(add-to-list 'auto-mode-alist '("\\.asm\\'" . fasm-mode))

(require 'porth-mode)

(require 'noq-mode)

(require 'jai-mode)

(require 'simpc-mode)
(add-to-list 'auto-mode-alist '("\\.[hc]\\(pp\\)?\\'" . simpc-mode))
(add-to-list 'auto-mode-alist '("\\.[b]\\'" . simpc-mode))

(require 'umka-mode)

;;(require 'c3-mode)

;;; Whitespace mode
(defun rc/set-up-whitespace-handling ()
  (interactive)
  (whitespace-mode -1)
  (add-hook 'before-save-hook #'delete-trailing-whitespace nil t))

(add-hook 'tuareg-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'c++-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'c-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'simpc-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'emacs-lisp-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'java-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'lua-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'rust-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'scala-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'markdown-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'haskell-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'python-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'erlang-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'asm-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'fasm-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'go-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'nim-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'yaml-mode-hook 'rc/set-up-whitespace-handling)
(add-hook 'porth-mode-hook 'rc/set-up-whitespace-handling)

;;; display-line-numbers-mode
(when (version<= "26.0.50" emacs-version)
  (global-display-line-numbers-mode 1))

;;; magit
;; magit requres this lib, but it is not installed automatically on
;; Windows.
(rc/require 'cl-lib)
(rc/require 'magit)

(setq magit-auto-revert-mode nil)

(global-set-key (kbd "C-c m s") 'magit-status)
(global-set-key (kbd "C-c m l") 'magit-log)

;;; multiple cursors
(rc/require 'multiple-cursors)

(global-set-key (kbd "C-S-c C-S-c") 'mc/edit-lines)
(global-set-key (kbd "C->")         'mc/mark-next-like-this)
(global-set-key (kbd "C-<")         'mc/mark-previous-like-this)
(global-set-key (kbd "C-c C-<")     'mc/mark-all-like-this)
(global-set-key (kbd "C-\"")        'mc/skip-to-next-like-this)
(global-set-key (kbd "C-:")         'mc/skip-to-previous-like-this)
(global-set-key (kbd "C-c m d")     'mc/mark-all-dwim)
(global-set-key (kbd "C-c m n")     'mc/insert-numbers)
(global-unset-key (kbd "C-S-<down-mouse-1>"))
(global-set-key (kbd "C-S-<mouse-1>") 'mc/toggle-cursor-on-click)

;;; dired
(require 'dired-x)
(setq dired-omit-files
      (concat dired-omit-files "\\|^\\..+$"))
(setq-default dired-dwim-target t)
(setq dired-listing-switches "-alh")
(when (eq system-type 'windows-nt)
  (require 'ls-lisp)
  (setq ls-lisp-use-insert-directory-program nil))
(setq dired-mouse-drag-files t)

(global-set-key (kbd "C-c h t") #'project-find-file)
(global-set-key (kbd "C-c h g g") #'project-find-regexp)
(global-set-key (kbd "C-c h g l") #'vc-dir)
(global-set-key (kbd "C-c h f") #'find-name-dired)
(global-set-key (kbd "C-c h a") #'org-agenda)
(global-set-key (kbd "C-c h r") #'helm-recentf)

;;; yasnippet
(rc/require 'yasnippet)

(require 'yasnippet)

(setq yas-triggers-in-field nil)
(setq yas-snippet-dirs
      (when (file-directory-p "~/.emacs.snippets/")
        '("~/.emacs.snippets/")))

(when yas-snippet-dirs (yas-global-mode 1))

;;; word-wrap
(defun rc/enable-word-wrap ()
  (interactive)
  (toggle-word-wrap 1))

(add-hook 'markdown-mode-hook 'rc/enable-word-wrap)

;;; nxml
(add-to-list 'auto-mode-alist '("\\.html\\'" . nxml-mode))
(add-to-list 'auto-mode-alist '("\\.xsd\\'" . nxml-mode))
(add-to-list 'auto-mode-alist '("\\.ant\\'" . nxml-mode))

;;; tramp
;;; http://stackoverflow.com/questions/13794433/how-to-disable-autosave-for-tramp-buffers-in-emacs
(setq tramp-auto-save-directory temporary-file-directory)

;;; powershell
(rc/require 'powershell)
(add-to-list 'auto-mode-alist '("\\.ps1\\'" . powershell-mode))
(add-to-list 'auto-mode-alist '("\\.psm1\\'" . powershell-mode))

;;; eldoc mode
(defun rc/turn-on-eldoc-mode ()
  (interactive)
  (eldoc-mode 1))

(add-hook 'emacs-lisp-mode-hook 'rc/turn-on-eldoc-mode)

;;; Company
(rc/require 'company)
(require 'company)

(global-company-mode 1)

;;; Typescript
(rc/require 'typescript-mode)
(add-to-list 'auto-mode-alist '("\\.mts\\'" . typescript-mode))

;;; Tide
(rc/require 'tide)

(defun rc/turn-on-tide-and-flycheck ()  ;Flycheck is a dependency of tide
  (interactive)
  (tide-setup)
  (flycheck-mode 1))



;;; Proof general
(rc/require 'proof-general)
(add-hook 'coq-mode-hook
          '(lambda ()
             (local-set-key (kbd "C-c C-q C-n")
                            (quote proof-assert-until-point-interactive))))

;;; LaTeX mode
(add-hook 'tex-mode-hook
          (lambda ()
            (interactive)
            (add-to-list 'tex-verbatim-environments "code")))

(setq font-latex-fontify-sectioning 'color)

;;; Move Text
(rc/require 'move-text)
(global-set-key (kbd "M-p") 'move-text-up)
(global-set-key (kbd "M-n") 'move-text-down)

;;; Ebisp
(add-to-list 'auto-mode-alist '("\\.ebi\\'" . lisp-mode))

;;; Packages that don't require configuration
(rc/require
 'scala-mode
 'd-mode
 'yaml-mode
 'glsl-mode
 'tuareg
 'lua-mode
 'less-css-mode
 'graphviz-dot-mode
 'clojure-mode
 'cmake-mode
 'rust-mode
 'csharp-mode
 'nim-mode
 'jinja2-mode
 'markdown-mode
 'purescript-mode
 'nix-mode
 'dockerfile-mode
 'toml-mode
 'nginx-mode
 'kotlin-mode
 'go-mode
 'php-mode
 'racket-mode
 'qml-mode
 'ag
 'elpy
 'typescript-mode
 'rfc-mode
 'sml-mode
 )



(defun astyle-buffer (&optional justify)
  (interactive)
  (unless (executable-find "astyle")
    (user-error "未找到 astyle，请先安装后再格式化"))
  (let ((saved-line-number (line-number-at-pos)))
    (let ((output (generate-new-buffer " *astyle-output*")))
      (unwind-protect
          (let ((status (call-process-region (point-min) (point-max)
                                             "astyle" nil output nil "--style=kr")))
            (unless (eq status 0)
              (user-error "astyle 格式化失败，原文未改动"))
            (replace-buffer-contents output))
        (kill-buffer output)))
    (goto-line saved-line-number)))

(add-hook 'simpc-mode-hook
          (lambda ()
            (interactive)
            (setq-local fill-paragraph-function 'astyle-buffer)))

(require 'compile)

;; pascalik.pas(24,44) Error: Can't evaluate constant expression

compilation-error-regexp-alist-alist

(add-to-list 'compilation-error-regexp-alist
             '("\\([a-zA-Z0-9\\.]+\\)(\\([0-9]+\\)\\(,\\([0-9]+\\)\\)?) \\(Warning:\\)?"
               1 2 (4) (5)))

(load custom-file t)

;; 重新加载配置时，同时关闭已有缓冲区的空白标记。
(require 'whitespace)
(global-whitespace-mode -1)
(global-whitespace-newline-mode -1)
(dolist (buffer (buffer-list))
  (with-current-buffer buffer
    (whitespace-mode -1)
    (whitespace-newline-mode -1)))

;;; LSP：Eglot + clangd / Pyright
(require 'eglot)
;; Finder 启动时也能找到 Homebrew / pipx 安装的语言服务器。
(dolist (dir '("/opt/homebrew/bin" "/usr/local/bin" "~/.local/bin"))
  (let ((path (expand-file-name dir)))
    (when (file-directory-p path)
      (add-to-list 'exec-path path)
      (unless (member path (parse-colon-path (getenv "PATH")))
        (setenv "PATH" (concat path path-separator (getenv "PATH")))))))

;; 继承 simpc 的高亮与缩进，分别提供 C / C++ languageId。
(define-derived-mode xk-c-mode simpc-mode "Simple C + LSP")
(define-derived-mode xk-cpp-mode simpc-mode "Simple C++ + LSP")
(add-to-list 'auto-mode-alist '("\\.\\(c\\|h\\)\\'" . xk-c-mode))
(add-to-list 'auto-mode-alist '("\\.\\(cpp\\|cc\\|cxx\\|hpp\\|hh\\|hxx\\|C\\)\\'" . xk-cpp-mode))
(add-to-list 'eglot-server-programs
             '(((xk-c-mode :language-id "c")
                (xk-cpp-mode :language-id "cpp")
                c-mode c++-mode c-ts-mode c++-ts-mode)
               . ("clangd" "--background-index" "--clang-tidy")))
(add-to-list 'eglot-server-programs
             '((python-mode python-ts-mode) . ("pyright-langserver" "--stdio")))
(setq eglot-autoshutdown t)

(defun xk/eglot-ensure-if-installed ()
  "本地文件自动启动 LSP；缺少服务器时提示，不阻塞打开文件。"
  (when (and buffer-file-name (not (file-remote-p buffer-file-name)))
    (let ((program (if (derived-mode-p 'python-mode 'python-ts-mode)
                       "pyright-langserver" "clangd")))
      (if (executable-find program)
          (eglot-ensure)
        (message "LSP 未启动：未找到 %s" program)))))
(dolist (hook '(xk-c-mode-hook xk-cpp-mode-hook c-mode-hook c++-mode-hook
               c-ts-mode-hook c++-ts-mode-hook python-mode-hook python-ts-mode-hook))
  (add-hook hook #'xk/eglot-ensure-if-installed))

(defun xk/eglot-company-setup ()
  (when (eglot-managed-p)
    ;; Eglot 通过 CAPF 提供补全，诊断交给 Flymake。
    (setq-local company-backends '(company-capf))
    (setq-local company-idle-delay 0.2)
    (setq-local company-minimum-prefix-length 1)
    (company-mode 1)
    (when (bound-and-true-p flycheck-mode) (flycheck-mode -1))))
(add-hook 'eglot-managed-mode-hook #'xk/eglot-company-setup)
(define-key eglot-mode-map (kbd "C-c l r") #'eglot-rename)
(define-key eglot-mode-map (kbd "C-c l a") #'eglot-code-actions)
(define-key eglot-mode-map (kbd "C-c l f") #'eglot-format-buffer)
(define-key eglot-mode-map (kbd "C-c l d") #'flymake-show-buffer-diagnostics)
(define-key eglot-mode-map (kbd "C-c l h") #'eldoc-doc-buffer)
;; M-. 跳转定义，M-, 返回，M-? 查找引用。
;; .h 默认按 C；C++ 头文件可使用 M-x xk-cpp-mode。

;;; 算法竞赛 .cpp 默认模式

(require 'xk-contest-cpp-mode)

;;; 中文快捷键速查面板：C-c ?

(require 'xk-cheatsheet)

;;; Haskell / Java / TypeScript / Go / Lua / Typst
(require 'xk-language-lsp)

;;; PDF 阅读
(require 'xk-pdf)

;;; 柔和浅粉色实心方块光标（原生光标不支持独立 alpha）。
(setq-default cursor-type 'box)
(add-to-list 'default-frame-alist '(cursor-type . box))
(add-to-list 'default-frame-alist '(cursor-color . "#D7A0B9"))
(when (display-graphic-p) (set-cursor-color "#D7A0B9"))
(set-frame-parameter nil 'cursor-type 'box)
(require 'xk-ocaml)

(defun xk-utop-completion-setup ()
  (setq-local company-backends '(utop-company-backend))
  (setq-local company-minimum-prefix-length 1)
  (setq-local company-idle-delay 0.2)
  (local-set-key (kbd "TAB") #'utop-company-backend)
  (company-mode 1))

(add-hook 'utop-mode-hook #'xk-utop-completion-setup)
(require 'xk-ocaml-colors)
(require 'xk-ocaml-format)

(require 'xk-rust)

(require 'xk-dirvish)
(require 'xk-lazygit)
(require 'xk-dirvish-layout)
(require 'xk-dirvish-icons)

(defun xk-dirvish-new-file ()
  (interactive)
  (let ((name (read-string "新文件名：")))
    (when (or (string-empty-p name) (member name '("." "..")) (file-name-absolute-p name)
              (string-search "/" name)
              (and (eq system-type 'windows-nt) (string-match-p "[\\\\:]" name)))
      (user-error "请输入文件名"))
    (dired-create-empty-file
     (expand-file-name name (dired-current-directory)))))



(define-key dirvish-mode-map (kbd "n") (function xk-dirvish-new-file))
(define-key dirvish-mode-map (kbd "z") #'xk-dirvish-new-file)
(require 'xk-cph)
(provide 'xk-ready)
