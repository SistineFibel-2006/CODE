;;; xk-dirvish-layout.el --- Show the full Dirvish layout immediately -*- lexical-binding: t; -*-
(require 'xk-dirvish)
(require 'dirvish)



(defun xk-dirvish-here ()
  "Open the current directory and ensure the preview pane is visible."
  (interactive)
  (let ((dirvish-default-layout '(1 0.18 0.42)))
    (dirvish default-directory)
    (let ((session (dirvish-curr)))
      (when (and session (eq (dv-type session) 'default))
        (unless (dv-curr-layout session)
          (dirvish-layout-toggle))
        (unless (window-live-p (dv-preview-window session))
          (when (fboundp 'dirvish-winbuf-change-h)
            (dirvish-winbuf-change-h (selected-window))))
        (xk-dirvish-display)))))

(global-set-key (kbd "C-c d") #'xk-dirvish-here)
(provide 'xk-dirvish-layout)
