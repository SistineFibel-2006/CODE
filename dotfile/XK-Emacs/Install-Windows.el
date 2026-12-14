;;; Install-Windows.el --- Optional default startup for Windows -*- lexical-binding: t; -*-
(require 'seq)
(defun xk-install-profile (source target)
  "Install SOURCE under an unused Emacs configuration directory TARGET."
  (let ((entry (expand-file-name "init.el" target)))
    (make-directory target t)
    (let ((profile (expand-file-name "xk-portable" target))
          (early (expand-file-name "early-init.el" target)))
      (when (seq-some #'file-exists-p (list profile entry early))
        (user-error "检测到已有配置，已停止安装"))
      (let* ((stage (make-temp-file (expand-file-name "xk-stage-" target) t))
             (moved nil) (created nil) (done nil))
        (unwind-protect
            (progn
              (dolist (name '("elpa" "xk" "rc" "local" "CP"))
                (copy-directory (expand-file-name name source)
                                (expand-file-name name stage) nil t t))
              (dolist (name '("init.el" "platform.el" "custom.el"))
                (copy-file (expand-file-name name source) (expand-file-name name stage)))
              (rename-file stage profile)
              (setq moved t)
              (write-region "(setq package-enable-at-startup nil)\n" nil early nil 'silent nil 'excl)
              (setq created t)
              (write-region "(load (expand-file-name \"~/.emacs.d/xk-portable/init.el\"))\n"
                            nil entry nil 'silent nil 'excl)
              (setq done t)
              (message "已安装到 %s，下次可直接打开 Emacs" profile))
          (unless done
            (when created (delete-file early))
            (delete-directory (if moved profile stage) t)))))))

(unless (eq system-type 'windows-nt) (user-error "Windows only"))
(let* ((source (expand-file-name "config/" (file-name-directory load-file-name)))
       (target (expand-file-name "~/.emacs.d/"))
       (conflict (seq-find #'file-exists-p
                           (mapcar #'expand-file-name
                                   '("~/.emacs" "~/_emacs" "~/.emacs.el" "~/.emacs.elc"
                                     "~/.emacs.d/init.el" "~/.emacs.d/init.elc"
                                     "~/.emacs.d/early-init.el" "~/.emacs.d/early-init.elc"
                                     "~/.config/emacs/init.el" "~/.emacs.d/xk-portable")))))
  (when conflict (user-error "已有配置 %s，使用 Start-Windows.cmd 独立启动" conflict))
  (unless (featurep 'xk-dirvish) (user-error "请先用 Start-Windows.cmd 启动"))
  (xk-install-profile source target))
