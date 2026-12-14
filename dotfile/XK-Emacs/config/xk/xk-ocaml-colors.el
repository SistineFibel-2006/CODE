;;; xk-ocaml-colors.el --- Variant and type colors for Tuareg -*- lexical-binding: t; -*-

(require 'face-remap)
(require 'tuareg)

(defun xk-ocaml-apply-colors ()
  "Distinguish constructors, types and modules in OCaml source."
  (face-remap-add-relative 'tuareg-font-lock-constructor-face
                           '(:foreground "#FFB86C" :weight bold))
  (face-remap-add-relative 'font-lock-type-face '(:foreground "#5FE1A8"))
  (face-remap-add-relative 'tuareg-font-lock-module-face
                           '(:foreground "#66D9EF")))

(add-hook 'tuareg-mode-hook #'xk-ocaml-apply-colors)
(provide 'xk-ocaml-colors)
