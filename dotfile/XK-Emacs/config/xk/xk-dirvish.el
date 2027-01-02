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
  (add-hook 'dirvish-setup-hook #'xk-dirvish-display)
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
                 '("文件与缓冲区" "C-c d" xk-dirvish-here "预览当前目录，h 上级，j/k 移动，l 打开，n 新建，+ 建目录，. 切换隐藏文件，? 菜单，q 退出") t)
    (add-to-list 'xk-cheatsheet-entries
                 '("文件与缓冲区" "<f8>" dirvish-side "切换 Dirvish 文件侧栏") t)))

(provide 'xk-dirvish)
