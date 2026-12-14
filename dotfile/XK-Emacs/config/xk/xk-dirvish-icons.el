;;; xk-dirvish-icons.el --- Icons for Dirvish and its sidebar -*- lexical-binding: t; -*-
(require 'dirvish)
(require 'dirvish-side)

(defun xk-dirvish-icon (name directory)
  "Return a system icon for NAME, using a distinct icon for directories."
  (if directory
      (pcase (file-name-nondirectory (directory-file-name name))
        (".git" "🌿") ("Downloads" "📥") ("Pictures" "🏞️")
        ("CP" "🏆") ("templa" "🧩") (_ "📁"))
    (pcase (downcase (or (file-name-extension name) ""))
      ((or "cpp" "cc" "cxx" "c") "🔷")
      ((or "hpp" "h" "hxx") "🧩")
      ("py" "🐍") ("rs" "🦀") ("ml" "🐫") ("mli" "🐫")
      ("el" "🟣") ("go" "🔹") ("java" "☕") ("hs" "🟪")
      ((or "ts" "js" "tsx" "jsx" "html" "css") "🌐")
      ((or "typ" "tex" "md" "org") "📝") ("pdf" "📕")
      ((or "jpg" "jpeg" "png" "webp" "svg" "gif") "🖼️")
      ((or "zip" "gz" "tar" "xz" "7z") "📦")
      ((or "sh" "fish" "zsh") "🐚")
      ((or "json" "toml" "yaml" "yml" "ini") "⚙️")
      (_ "📄"))))

(dirvish-define-attribute xk-icon
  "Display an icon without changing the filename or the marking column."
  :width 3
  (let ((ov (make-overlay (1- f-beg) f-beg))
        (icon (xk-dirvish-icon f-name (eq (car f-type) 'dir))))
    (overlay-put ov 'after-string (propertize (concat icon " ") 'face hl-face))
    (cons 'ov ov)))

(add-to-list 'dirvish-attributes 'xk-icon)
(add-to-list 'dirvish-side-attributes 'xk-icon)
(provide 'xk-dirvish-icons)
