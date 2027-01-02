;;; xk-language-lsp.el --- 多语言 Eglot 与 Typst 预览 -*- lexical-binding: t; -*-
(require 'eglot)
(require 'project)
(require 'subr-x)
(require 'typescript-mode)
(define-derived-mode xk-tsx-mode typescript-mode "TSX"
  "TypeScript JSX 文件，向 LSP 提供 typescriptreact 语言标识。")
(dolist (dir '("~/.ghcup/bin" "~/go/bin" "~/.cargo/bin" "/opt/homebrew/bin"))
  (let ((path (expand-file-name dir)))
    (when (file-directory-p path)
      (add-to-list 'exec-path path)
      (unless (member path (parse-colon-path (getenv "PATH")))
        (setenv "PATH" (concat path path-separator (getenv "PATH")))))))

;; 无额外语法树依赖的轻量 Typst 编辑模式；LSP 提供补全与诊断。
(defvar xk-typst-mode-syntax-table
  (let ((table (make-syntax-table)))
    (modify-syntax-entry ?/ ". 124b" table)
    (modify-syntax-entry ?* ". 23" table)
    (modify-syntax-entry ?\n "> b" table)
    (modify-syntax-entry ?\" "\"" table)
    table))
(define-derived-mode xk-typst-mode prog-mode "Typst"
  "轻量 Typst 模式，使用 Tinymist 提供语言服务。"
  :syntax-table xk-typst-mode-syntax-table
  (setq-local comment-start "// ")
  (setq-local comment-end "")
  (setq-local indent-tabs-mode nil)
  (setq-local tab-width 2)
  (setq-local font-lock-defaults
              '((("^=+ .*" . font-lock-function-name-face)
                 ("#[[:alpha:]_][[:alnum:]_-]*" . font-lock-keyword-face)
                 ("\\_<\\(let\\|set\\|show\\|if\\|else\\|for\\|in\\|import\\|include\\|return\\)\\_>" . font-lock-keyword-face))))
  (electric-pair-local-mode 1))
(add-to-list 'auto-mode-alist '("\\.typ\\'" . xk-typst-mode))
(add-to-list 'auto-mode-alist '("\\.\\(ts\\|mts\\|cts\\)\\'" . typescript-mode))
(add-to-list 'auto-mode-alist '("\\.tsx\\'" . xk-tsx-mode))

(defun xk-language-lsp--java-command (&optional _interactive)
  "每个项目使用独立 JDT 工作目录。"
  (let* ((project (project-current))
         (root (if project (project-root project) default-directory))
         (workspace (expand-file-name (secure-hash 'sha256 (file-truename root))
                                      (expand-file-name "jdtls/" user-emacs-directory))))
    (make-directory workspace t)
    (list "jdtls" "-data" workspace)))

(add-to-list 'eglot-server-programs
             '((haskell-mode literate-haskell-mode) . ("haskell-language-server-wrapper" "--lsp")))
(add-to-list 'eglot-server-programs
             '((java-mode java-ts-mode) . xk-language-lsp--java-command))
(add-to-list 'eglot-server-programs
             '(((xk-tsx-mode :language-id "typescriptreact")
                (typescript-mode :language-id "typescript") typescript-ts-mode
                (tsx-ts-mode :language-id "typescriptreact")
                (js-mode :language-id "javascript") (js-ts-mode :language-id "javascript"))
               . ("typescript-language-server" "--stdio")))
(add-to-list 'eglot-server-programs '((go-mode go-ts-mode) . ("gopls")))
(add-to-list 'eglot-server-programs '((lua-mode lua-ts-mode) . ("lua-language-server")))
(add-to-list 'eglot-server-programs
             '((xk-typst-mode :language-id "typst") . ("tinymist")))

;; 只保留一个 TypeScript LSP 客户端。
(remove-hook 'typescript-mode-hook #'rc/turn-on-tide-and-flycheck)
(defun xk-language-lsp--server ()
  (cond ((derived-mode-p 'haskell-mode 'literate-haskell-mode) "haskell-language-server-wrapper")
        ((derived-mode-p 'java-mode 'java-ts-mode) "jdtls")
        ((derived-mode-p 'typescript-mode 'typescript-ts-mode 'tsx-ts-mode 'js-mode 'js-ts-mode)
         "typescript-language-server")
        ((derived-mode-p 'go-mode 'go-ts-mode) "gopls")
        ((derived-mode-p 'lua-mode 'lua-ts-mode) "lua-language-server")
        ((derived-mode-p 'xk-typst-mode) "tinymist")))
(defun xk-language-lsp-ensure ()
  (when (and buffer-file-name (not (file-remote-p buffer-file-name)))
    (let ((server (xk-language-lsp--server)))
      (when server
        (if (executable-find server)
            (progn
              (when (bound-and-true-p tide-mode) (tide-mode -1))
              (eglot-ensure))
          (message "LSP 尚未启动：请先安装 %s" server))))))
(dolist (hook '(haskell-mode-hook literate-haskell-mode-hook java-mode-hook java-ts-mode-hook
               typescript-mode-hook typescript-ts-mode-hook tsx-ts-mode-hook
               js-mode-hook js-ts-mode-hook go-mode-hook go-ts-mode-hook
               lua-mode-hook lua-ts-mode-hook xk-typst-mode-hook))
  (add-hook hook #'xk-language-lsp-ensure))

(defun xk-typst-preview ()
  "启动 Tinymist 浏览器实时预览；同步编辑器内尚未保存的修改。"
  (interactive)
  (unless (derived-mode-p 'xk-typst-mode) (user-error "请在 .typ 文件中使用"))
  (unless buffer-file-name (user-error "请先保存 Typst 文件"))
  (unless (executable-find "tinymist") (user-error "请先执行 brew install tinymist"))
  (unless (eglot-managed-p)
    (let ((eglot-sync-connect 10)) (call-interactively #'eglot)))
  (unless (eglot-managed-p) (user-error "Tinymist 尚未连接，请稍后重试"))
  (save-buffer)
  (eglot-execute-command (eglot-current-server) 'tinymist.startDefaultPreview []))
(define-key xk-typst-mode-map (kbd "C-c C-p") #'xk-typst-preview)

(defun xk-language-lsp-status ()
  "显示语言服务器安装状态。"
  (interactive)
  (with-help-window "*XK 语言服务器*"
    (princ "语言服务器安装状态\n\n")
    (dolist (server '("haskell-language-server-wrapper" "jdtls" "typescript-language-server"
                      "gopls" "lua-language-server" "tinymist"))
      (princ (format "%s\n  %s\n" server (or (executable-find server) "尚未安装"))))))
(provide 'xk-language-lsp)

;;; Typst 实时错误提示：由 Tinymist 检查，Flymake 展示。
(defun xk-typst-live-diagnostics ()
  "显示行尾错误说明，并启用实时诊断。"
  (setq-local flymake-no-changes-timeout 0.3)
  (setq-local flymake-show-diagnostics-at-end-of-line t)
  (setq-local flymake-start-on-save-buffer t)
  (flymake-mode 1))
(add-hook 'xk-typst-mode-hook #'xk-typst-live-diagnostics)
(define-key xk-typst-mode-map (kbd "C-c l n") #'flymake-goto-next-error)
(define-key xk-typst-mode-map (kbd "C-c l p") #'flymake-goto-prev-error)
(define-key xk-typst-mode-map (kbd "C-c l d") #'flymake-show-buffer-diagnostics)
(with-eval-after-load 'xk-cheatsheet
  (dolist (entry '(("LSP" "C-c l n" flymake-goto-next-error "跳到下一处错误或警告；Typst 在行尾显示说明")
                   ("LSP" "C-c l p" flymake-goto-prev-error "跳到上一处错误或警告")))
    (add-to-list 'xk-cheatsheet-entries entry t)))
