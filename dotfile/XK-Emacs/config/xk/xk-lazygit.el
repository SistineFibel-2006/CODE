;;; xk-lazygit.el --- Run Lazygit in Emacs -*- lexical-binding: t; -*-
(require 'term)
(require 'vc-git)

(defun xk-lazygit-root ()
  "Find the current worktree, prompting for one outside Git."
  (when (file-remote-p default-directory)
    (user-error "请从本地 Git 仓库启动 Lazygit"))
  (let ((root (or (vc-git-root default-directory)
                  (let ((dir (read-directory-name "选择 Git 仓库：" nil nil t)))
                    (unless (file-remote-p dir) (vc-git-root dir))))))
    (unless root (user-error "所选目录不在本地 Git 仓库中"))
    (file-name-as-directory (file-truename root))))

(defun xk-lazygit ()
  "Open Lazygit using the native Windows console or Emacs term."
  (interactive)
  (if (eq system-type 'windows-nt)
      (let ((default-directory (xk-lazygit-root)))
        (if-let ((exe (executable-find "lazygit")))
            (w32-shell-execute "open" exe (concat "-p " (shell-quote-argument (directory-file-name default-directory))))
          (magit-status default-directory)))
    (xk-lazygit-term)))

(defun xk-lazygit-term ()
  "Open or resume Lazygit for this Git worktree."
  (interactive)
  (let* ((program (or (executable-find "lazygit")
                      (user-error "请先运行 brew install lazygit")))
         (root (xk-lazygit-root))
         (default-directory root)
         (name (format "*Lazygit %s*" (abbreviate-file-name default-directory)))
         (buffer (get-buffer-create name)))
    (unless (process-live-p (get-buffer-process buffer))
      (with-current-buffer buffer
        (setq default-directory root)
        (term-mode)
        (let ((inhibit-read-only t)) (erase-buffer))
        (term-exec buffer "lazygit" "/usr/bin/env" nil
                   (list "TERM=xterm-256color" program))
        (term-char-mode)
        (term-set-escape-char ?\C-c)
        (let* ((process (get-buffer-process buffer))
               (original (process-sentinel process)))
          (set-process-sentinel
           process
           (lambda (proc event)
             (when original (funcall original proc event))
             (when (and (eq (process-status proc) 'exit)
                        (zerop (process-exit-status proc))
                        (buffer-live-p buffer))
               (quit-windows-on buffer t)))))))
    (switch-to-buffer buffer)))

(global-set-key (kbd "C-c g") #'xk-lazygit)
(global-set-key (kbd "<f9>") #'xk-lazygit)
(with-eval-after-load 'xk-cheatsheet
  (add-to-list 'xk-cheatsheet-entries
               '("文件与缓冲区" "C-c g" xk-lazygit "打开当前仓库的 Lazygit，F9 同效，q 退出，? 帮助") t))
(provide 'xk-lazygit)
