;;; xk-ocaml.el --- OCaml editing with Eglot and utop -*- lexical-binding: t; -*-

(require 'eglot)
(require 'tuareg)

(defconst xk-ocaml-opam
  (or (executable-find "opam") "/opt/homebrew/bin/opam"))

(add-to-list 'eglot-server-programs
             `(((tuareg-mode :language-id "ocaml"))
               . (,xk-ocaml-opam "exec" "--" "ocamllsp")))

(defun xk-ocaml-setup ()
  "Enable OCaml diagnostics, completion and interactive evaluation."
  (unless (file-remote-p default-directory)
    (unless (featurep 'utop)
      (let ((default-directory (expand-file-name "~/")))
        (with-temp-buffer
          (unless (zerop (call-process xk-ocaml-opam nil t nil "var" "share"))
            (user-error "无法定位 opam switch 的 share 目录"))
          (load (expand-file-name "emacs/site-lisp/utop.el"
                                  (string-trim (buffer-string))) nil t))))
    (setq-local utop-command (combine-and-quote-strings
                              (list xk-ocaml-opam "exec" "--" "utop" "-emacs")))
    (setq-local utop-edit-command nil)
    (utop-minor-mode 1)
    (company-mode 1)
    (eglot-ensure)))

(add-hook 'tuareg-mode-hook #'xk-ocaml-setup 90)
(add-to-list 'auto-mode-alist '("\\.mli?\\'" . tuareg-mode))
(with-eval-after-load 'xk-cheatsheet
  (dolist (entry '(("OCaml" "C-c C-s" utop "启动或进入 utop")
                   ("OCaml" "C-c C-e" utop-eval-phrase "执行当前 OCaml 语句")
                   ("OCaml" "C-x C-r" utop-eval-region "执行选区")
                   ("OCaml" "C-c C-b" utop-eval-buffer "执行整个文件")))
    (add-to-list 'xk-cheatsheet-entries entry t)))
(provide 'xk-ocaml)
