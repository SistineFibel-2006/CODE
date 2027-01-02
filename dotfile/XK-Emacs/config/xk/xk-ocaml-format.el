;;; xk-ocaml-format.el --- Format local OCaml files on save -*- lexical-binding: t; -*-

(require 'xk-ocaml)

(defun xk-ocaml-format-buffer ()
  "Format the current implementation or interface using its opam switch."
  (interactive)
  (unless (and buffer-file-name (not (file-remote-p buffer-file-name))
               (string-match-p "\\.mli?\\'" buffer-file-name))
    (user-error "请在本地 .ml 或 .mli 文件中运行"))
  (save-restriction
    (widen)
    (let ((source (current-buffer))
          (name buffer-file-name)
          (default-directory (file-name-directory buffer-file-name))
          (errors (make-temp-file "xk-ocamlformat-")))
      (unwind-protect
          (with-temp-buffer
            (let ((output (current-buffer)))
              (with-current-buffer source
                (let ((status (apply #'call-process-region
                               (point-min) (point-max) (or xk-ocaml-opam (executable-find "ocamlformat") (user-error "请安装 ocamlformat")) nil
                               (list output errors) nil
                               (append (when xk-ocaml-opam '("exec" "--" "ocamlformat"))
                                       (list "--enable-outside-detected-project" "--name" name "-")))))
                  (unless (equal status 0)
                    (user-error "ocamlformat：%s"
                                (with-temp-buffer
                                  (insert-file-contents errors)
                                  (string-trim (buffer-string)))))
                  (atomic-change-group (replace-buffer-contents output))))))
        (delete-file errors)))))

(defun xk-ocaml-format-on-save ()
  "Keep unfinished code saveable when ocamlformat reports a parse error."
  (condition-case err
      (xk-ocaml-format-buffer)
    (error (display-warning 'ocamlformat (error-message-string err) :warning))))

(defun xk-ocaml-enable-format ()
  (when (and (or xk-ocaml-opam (executable-find "ocamlformat")) buffer-file-name (not (file-remote-p buffer-file-name))
             (string-match-p "\\.mli?\\'" buffer-file-name))
    (add-hook 'before-save-hook #'xk-ocaml-format-on-save 80 t)))

(add-hook 'tuareg-mode-hook #'xk-ocaml-enable-format)
(define-key tuareg-mode-map (kbd "C-c l f") #'xk-ocaml-format-buffer)
(define-key tuareg-mode-map [remap eglot-format-buffer] #'xk-ocaml-format-buffer)
(with-eval-after-load 'xk-cheatsheet
  (add-to-list 'xk-cheatsheet-entries
               '("OCaml" "C-c l f" xk-ocaml-format-buffer "按项目配置格式化当前文件") t))

(provide 'xk-ocaml-format)
