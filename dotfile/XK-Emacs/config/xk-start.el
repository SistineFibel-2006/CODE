;;; Shared startup with persistent failure diagnostics
(let* ((dir (file-name-directory load-file-name))
       (log (expand-file-name "XK-Emacs-startup.log" temporary-file-directory)))
  (condition-case err
      (progn
        (setq user-init-file (expand-file-name "init.el" dir))
        (load user-init-file nil t)
        (unless (featurep 'xk-ready) (error "Incomplete XK startup")))
    (error
     (let ((coding-system-for-write 'utf-8-unix))
       (with-temp-file log
         (insert (current-time-string) "  Emacs " emacs-version "\n" dir "\n"
                 (error-message-string err) "\n")
         (when (get-buffer "*Messages*")
           (insert-buffer-substring "*Messages*"))))
     (if noninteractive (signal (car err) (cdr err))
       (find-file-read-only log)
       (display-warning 'xk (format "Startup failed. See %s" log) :error)))))
