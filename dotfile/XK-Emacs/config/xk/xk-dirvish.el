;;; xk-dirvish.el --- Directory browsing for XK -*- lexical-binding: t; -*-

(require 'dired-x)

(defun xk-dirvish-here ()
  "Open a full Dirvish session in the current directory."
  (interactive)
  (dirvish default-directory))

(defun xk-dirvish-display ()
  (display-line-numbers-mode -1)
  (whitespace-mode -1))

(when (require 'dirvish nil t)
  (setq dirvish-default-layout '(1 0.18 0.42)
        dirvish-side-width 32)
  (autoload 'dirvish-side "dirvish-side" nil t)
  (dirvish-override-dired-mode 1)
  (add-hook 'dirvish-mode-hook #'xk-dirvish-display)
  (global-set-key (kbd "C-c d") #'xk-dirvish-here)
  (global-set-key (kbd "<f8>") #'dirvish-side)
  (dolist (binding '(("h" . dired-up-directory)
                     ("j" . dired-next-line)
                     ("k" . dired-previous-line)
                     ("l" . dired-find-file)
                     ("." . dired-omit-mode)
                     ("?" . dirvish-dispatch)))
    (define-key dirvish-mode-map (kbd (car binding)) (cdr binding)))
  (with-eval-after-load 'xk-cheatsheet
    (add-to-list 'xk-cheatsheet-entries
                 '("文件与缓冲区" "C-c d" xk-dirvish-here "预览当前目录，h 上级，j/k 移动，l 打开，. 切换隐藏文件，? 菜单，q 退出") t)
    (add-to-list 'xk-cheatsheet-entries
                 '("文件与缓冲区" "<f8>" dirvish-side "切换 Dirvish 文件侧栏") t)))

(defun xk-dirvish-install ()
  "Install from MELPA and enable only after a successful load."
  (require 'package)
  (unless (package-installed-p 'dirvish)
    (let ((package-archives '(("melpa" . "https://melpa.org/packages/"))))
      (package-refresh-contents)
      (package-install 'dirvish)))
  (require 'dirvish)
  (require 'dirvish-side)
  (let* ((init (expand-file-name "~/.emacs"))
         (target (expand-file-name "~/.emacs.d/xk/xk-dirvish.el"))
         (line "(require 'xk-dirvish)"))
    (load-file xk-dirvish-source)
    (unless (and (eq (key-binding (kbd "C-c d")) 'xk-dirvish-here)
                 (commandp 'dirvish-side) (commandp 'dirvish-dispatch))
      (error "Dirvish key check failed"))
    (when (and (file-exists-p target) (not (file-equal-p target xk-dirvish-source)))
      (copy-file target (make-temp-file (concat target ".bak-")) t))
    (unless (file-equal-p target xk-dirvish-source)
      (copy-file xk-dirvish-source target t))
    (with-temp-buffer
      (insert-file-contents init)
      (goto-char (point-min))
      (unless (re-search-forward (concat "^" (regexp-quote line) "$") nil t)
        (write-region (concat "\n" line "\n") nil init t)))
    (message "Dirvish 已启用，请重启 Emacs")))

(defvar xk-dirvish-source nil)
(setq xk-dirvish-source load-file-name)
(provide 'xk-dirvish)
