;;; xk-rust.el --- Rust LSP -*- lexical-binding: t; -*-
(require 'cl-lib)
(require 'eglot)
(require 'flymake)
(require 'rust-mode)
(add-to-list 'auto-mode-alist '("\\.rs\\'" . rust-mode))
(add-to-list 'eglot-server-programs
             '(((rust-mode :language-id "rust") (rust-ts-mode :language-id "rust"))
               . xk-rust-contact))

(defvar xk-rust--sysroot nil)
(defun xk-rust-sysroot ()
  (or xk-rust--sysroot
      (setq xk-rust--sysroot
            (ignore-errors (car (process-lines "rustc" "--print" "sysroot"))))))

(defun xk-rust-cargo-dir-p (&optional dir)
  "判断目录 DIR 是否应按 Cargo.toml 工作区启动（排除 CP_rs 下未纳入 Cargo 的独立子目录如 problem/）。"
  (let* ((d (file-name-as-directory (expand-file-name (or dir default-directory))))
         (cargo-root (locate-dominating-file d "Cargo.toml")))
    (when cargo-root
      (let ((cargo-root (file-name-as-directory (expand-file-name cargo-root)))
            (cp-root (xk-rust-cp-root)))
        (if (and (file-directory-p cp-root) (file-equal-p cargo-root cp-root))
            (let ((rel (file-relative-name d cargo-root)))
              (or (member rel '("." "./" ""))
                  (string-prefix-p "templa" rel)
                  (string-prefix-p "tests" rel)))
          t)))))

(defun xk-rust-single-files (&optional root-dir)
  "收集单文件工作区 ROOT-DIR 下的有效 .rs 源文件（过滤锁文件、隐藏文件及未打开的 submit 产物）。"
  (let* ((scan-dir (file-name-as-directory (expand-file-name (or root-dir default-directory))))
         (buf-files (cl-loop for b in (buffer-list)
                             for f = (buffer-file-name b)
                             when (and f (string-suffix-p ".rs" f)
                                       (equal (file-name-as-directory (expand-file-name (file-name-directory f)))
                                              scan-dir))
                             collect (expand-file-name f)))
         (disk-files (when (file-directory-p scan-dir)
                       (cl-remove-if-not
                        (lambda (f)
                          (let ((base (file-name-nondirectory f)))
                            (and (not (string-prefix-p "." base))
                                 (not (string-prefix-p "#" base))
                                 (not (equal base "submit.rs"))
                                 (not (string-suffix-p ".submit.rs" base))
                                 (not (file-symlink-p f))
                                 (file-regular-p f)
                                 (file-readable-p f))))
                        (directory-files scan-dir t "\\.rs\\'")))))
    (delete-dups (append buf-files (mapcar #'expand-file-name disk-files)))))

(defun xk-rust-single-state (&optional root-dir)
  (mapcar (lambda (f) (cons f (file-exists-p f))) (xk-rust-single-files root-dir)))

(defun xk-rust-check-command ()
  "生成跨平台（macOS / Windows / Linux）快速 rustc --emit=metadata 检查命令。"
  (let* ((py (or (executable-find "python3") (executable-find "python") (executable-find "py") "python3"))
         (root (xk-rust-cp-root))
         (manifest (expand-file-name "Cargo.toml" root))
         (has-lib (if (file-readable-p (expand-file-name "templa/mod.rs" root)) "1" "0"))
         (cache (expand-file-name "xk-rust-build/" user-emacs-directory))
         (rlib (expand-file-name "debug/libtempla.rlib" cache))
         (meta-dir (expand-file-name "check-meta/" cache))
         (code
          (concat
           "import os, subprocess, sys\n"
           "has_lib, manifest, cache, rlib, meta_dir = sys.argv[1] == '1', sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5]\n"
           "os.makedirs(meta_dir, exist_ok=True)\n"
           "env = dict(os.environ, DEBUG='1')\n"
           "if has_lib and not os.path.isfile(rlib):\n"
           "    subprocess.run(['cargo', 'build', '--quiet', '--lib', '--manifest-path', manifest, '--target-dir', cache], env=env)\n"
           "meta = os.path.join(meta_dir, f'check_{os.getpid()}.rmeta')\n"
           "try:\n"
           "    for f in sorted(os.listdir('.')):\n"
           "        if (not f.endswith('.rs') or f.startswith(('.', '#')) or f == 'submit.rs'\n"
           "                or f.endswith('.submit.rs') or os.path.islink(f) or not os.path.isfile(f)):\n"
           "            continue\n"
           "        cmd = ['rustc', '--edition=2021', '--crate-type', 'bin', '--crate-name', 'solution',\n"
           "               '-C', 'debug-assertions=yes', '--emit=metadata', '--error-format=json']\n"
           "        if has_lib and os.path.isfile(rlib):\n"
           "            cmd += ['--extern', f'templa={rlib}']\n"
           "        cmd += [f, '-o', meta]\n"
           "        p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env)\n"
           "        sys.stdout.buffer.write(p.stdout)\n"
           "        sys.stdout.buffer.flush()\n"
           "finally:\n"
           "    if os.path.exists(meta):\n"
           "        try: os.remove(meta)\n"
           "        except OSError: pass\n")))
    (vector py "-c" code has-lib manifest cache rlib meta-dir)))

(defun xk-rust-single-options (&optional root-dir)
  (let* ((scan-dir (file-name-as-directory (expand-file-name (or root-dir default-directory))))
         (sysroot (xk-rust-sysroot))
         (sysroot-src (and sysroot (expand-file-name "lib/rustlib/src/rust/library" sysroot)))
         (lib (expand-file-name "templa/mod.rs" (xk-rust-cp-root)))
         (has-lib (file-readable-p lib))
         (lib-true (and has-lib (file-truename lib)))
         (files (xk-rust-single-files scan-dir))
         (crates (when has-lib
                   (list (list :display_name "templa" :root_module lib-true :edition "2021"
                               :deps [] :cfg ["debug_assertions"] :is_workspace_member :json-false)))))
    (dolist (file files)
      (let ((resolved (if (file-exists-p file) (file-truename file) file)))
        (when (and file (not (equal resolved lib-true)))
          (push (list :root_module resolved :edition "2021" :is_workspace_member t
                      :cfg ["debug_assertions"]
                      :deps (if has-lib [(:crate 0 :name "templa")] []))
                crates))))
    (list :linkedProjects (vector (append (when sysroot (list :sysroot sysroot))
                                          (when (and sysroot-src (file-directory-p sysroot-src))
                                            (list :sysroot_src sysroot-src))
                                          (list :crates (vconcat (nreverse crates)))))
          :procMacro (list :enable :json-false)
          :checkOnSave t
          :check (list :invocationStrategy "once"
                       :overrideCommand (xk-rust-check-command))
          :diagnostics (list :enable t))))

(defvar xk-rust--prev-workspace-config
  (and (not (eq (default-value 'eglot-workspace-configuration) #'xk-rust-workspace-config))
       (default-value 'eglot-workspace-configuration)))

(defun xk-rust-workspace-config (server)
  (let ((modes (eglot--major-modes server))
        (root (project-root (eglot--project server))))
    (cond
     ((or (memq 'rust-mode modes) (memq 'rust-ts-mode modes))
      (if (xk-rust-cargo-dir-p root)
          '(:rust-analyzer (:diagnostics (:enable t)
                            :checkOnSave t :check (:command "check")))
        (when-let* ((proc (jsonrpc--process server)))
          (process-put proc 'xk-rust-crates (xk-rust-single-state root)))
        (list :rust-analyzer (xk-rust-single-options root))))
     ((functionp xk-rust--prev-workspace-config)
      (funcall xk-rust--prev-workspace-config server))
     (t xk-rust--prev-workspace-config))))

(setq-default eglot-workspace-configuration #'xk-rust-workspace-config)

(defun xk-rust-contact (&optional _interactive)
  (if (xk-rust-cargo-dir-p default-directory)
      '("rust-analyzer")
    (list "rust-analyzer" :initializationOptions (xk-rust-single-options default-directory))))

(defun xk-rust-refresh-single ()
  (when (and (derived-mode-p 'rust-mode 'rust-ts-mode)
             (eglot-managed-p)
             (not (xk-rust-cargo-dir-p default-directory)))
    (when-let* ((server (eglot-current-server))
                (proc (jsonrpc--process server))
                (prev (process-get proc 'xk-rust-crates))
                (root (project-root (eglot--project server))))
      (unless (equal prev (xk-rust-single-state root))
        (eglot-signal-didChangeConfiguration server)))))
(add-hook 'eglot-managed-mode-hook #'xk-rust-refresh-single)

(defun xk-rust-project (dir)
  (if (xk-rust-cargo-dir-p dir)
      (cons 'transient (locate-dominating-file dir "Cargo.toml"))
    (cons 'transient dir)))

(defun xk-rust-start ()
  (when (and buffer-file-name (not (file-remote-p buffer-file-name)))
    (add-hook 'project-find-functions #'xk-rust-project
              (if (xk-rust-cargo-dir-p default-directory) 90 -90) t)
    (add-hook 'after-save-hook #'xk-rust-refresh-single nil t)
    (setq-local flymake-no-changes-timeout 0.3)
    (setq-local eglot-send-changes-idle-time 0.2)
    (if (executable-find "rust-analyzer")
        (eglot-ensure)
      (message "Rust LSP: rust-analyzer missing from exec-path"))))
(dolist (hook '(rust-mode-hook rust-ts-mode-hook))
  (remove-hook hook #'eglot-ensure)
  (add-hook hook #'xk-rust-start))
(require 'elec-pair)
(require 'compile)
(defun xk-rust-inhibit-pair (char)
  ;; Lifetimes, labels, comparisons and generic arguments.
  (or (memq char '(39 60 62))
      (electric-pair-default-inhibit char)))
(defun xk-rust-edit ()
  (setq-local indent-tabs-mode nil
              electric-pair-inhibit-predicate #'xk-rust-inhibit-pair
              electric-pair-delete-adjacent-pairs t
              electric-pair-open-newline-between-pairs t)
  (electric-pair-local-mode 1)
  (show-paren-local-mode 1)
  (when (bound-and-true-p whitespace-mode) (whitespace-mode -1)))
(defun xk-rust-company ()
  (when (and (derived-mode-p 'rust-mode 'rust-ts-mode) (eglot-managed-p))
    (setq-local company-idle-delay 0.12 company-minimum-prefix-length 1)))
(add-hook 'eglot-managed-mode-hook #'xk-rust-company 95)
(defun xk-rust-cargo (action)
  (let ((default-directory (or (locate-dominating-file default-directory "Cargo.toml")
                               (user-error "当前目录不属于 Cargo 项目"))))
    (unless (executable-find "cargo") (user-error "找不到 cargo"))
    (when (buffer-modified-p) (save-buffer))
    (compilation-start (concat "cargo " action) (when (equal action "run") t))))
(require 'ansi-color)
(defun xk-rust-cp-root ()
  (let ((home (if (eq system-type 'windows-nt)
                  (or (getenv "USERPROFILE") (expand-file-name "~"))
                "~")))
    (file-name-as-directory
     (expand-file-name (or (getenv "XK_CP_RS_ROOT")
                           (expand-file-name "Desktop/CP_rs" home))))))
(defun xk-rust-cp-p ()
  (or (not (locate-dominating-file default-directory "Cargo.toml"))
      (and (file-directory-p (xk-rust-cp-root))
           (file-in-directory-p default-directory (xk-rust-cp-root)))))
(defun xk-rust-cp-template (multi)
  (interactive "P")
  (unless (zerop (buffer-size)) (user-error "模板只能插入空文件"))
  (insert-file-contents (expand-file-name "std.rs" (xk-rust-cp-root)))
  (goto-char (point-min))
  (when (and multi (search-forward "const __MULTI__: bool = false" nil t))
    (replace-match "const __MULTI__: bool = true" t t))
  (when (search-forward "// Write solution here." nil t) (replace-match "")))
(defun xk-rust-cp-header ()
  (interactive)
  (let* ((dir (expand-file-name "templa/" (xk-rust-cp-root)))
         (mods (cl-loop for file in (directory-files-recursively dir "\\.rs\\'")
                        for name = (file-name-sans-extension (file-relative-name file dir))
                        unless (equal name "mod")
                        collect (string-replace "/" "::" (string-remove-suffix "/mod" name))))
         (line (concat "use templa::" (completing-read "模板模块：" mods nil t) "::*;")))
    (save-excursion
      (goto-char (point-min))
      (unless (search-forward line nil t)
        (goto-char (point-min))
        (if (re-search-forward "^use templa::" nil t) (beginning-of-line)
          (goto-char (point-min))
          (while (looking-at "#!\\[") (forward-char 2) (forward-sexp) (forward-line)))
        (insert line "\n")))))
(defun xk-rust-cp-command (action &optional checks input)
  (unless buffer-file-name (user-error "请先保存源文件"))
  (when (buffer-modified-p) (save-buffer))
  (let* ((src buffer-file-name)
         (default-directory (file-name-directory src))
         (root (xk-rust-cp-root))
         (out (expand-file-name (if (equal (file-name-nondirectory src) "std.rs")
                                    "submit.rs" (concat (file-name-base src) ".submit.rs"))))
         (cache (expand-file-name "xk-rust-build/" user-emacs-directory))
         (bin (expand-file-name (concat (secure-hash 'sha256 src)
                                        (if (eq system-type 'windows-nt) ".exe" "")) cache))
         (process-environment (copy-sequence process-environment))
         (steps nil))
    (unless (file-readable-p (expand-file-name "templa/mod.rs" root))
      (user-error "找不到 CP_rs 模板库：%s" root))
    (make-directory cache t)
    (setenv "DEBUG" "1")
    (unless (eq action 'expand)
      (push (list "cargo" "build" "--quiet" "--lib" "--manifest-path"
                  (expand-file-name "Cargo.toml" root) "--target-dir" cache) steps)
      (push (list "rustc" "--edition=2021" "--crate-name" "solution"
                  "-C" (if checks "opt-level=0" "opt-level=2")
                  "-C" "debug-assertions=yes" "-C" (if checks "overflow-checks=yes" "overflow-checks=no")
                  "--extern" (concat "templa=" (expand-file-name "debug/libtempla.rlib" cache))
                  src "-o" bin) steps))
    (unless (eq action 'compile)
      (when (or (equal (file-name-nondirectory src) "submit.rs")
                (string-suffix-p ".submit.rs" src) (file-symlink-p out)
                (and (find-buffer-visiting out) (buffer-modified-p (find-buffer-visiting out))))
        (user-error "请检查提交文件或回到原始题解"))
      (push (list (or (executable-find "python3") "python")
                  (expand-file-name "scripts/expand_templates.py" root) src out root) steps))
    (when (eq action 'run) (push (list bin) steps))
    (let* ((cmd (concat (mapconcat (lambda (args) (mapconcat #'shell-quote-argument args " ")) (nreverse steps) " && ")
                        (if input (concat " < " (shell-quote-argument input)) "")))
           (live (and (eq action 'run) (not input)))
           (buf (xk-contest-cpp--compile cmd live)))
      (when live (pop-to-buffer buf)))))
(defun xk-rust-cp-compile (checks) (interactive "P") (xk-rust-cp-command 'compile checks))
(defun xk-rust-cp-expand () (interactive) (xk-rust-cp-command 'expand))
(defun xk-rust-cp-input (file checks)
  (interactive (list (read-file-name "测试输入文件：" nil nil t) current-prefix-arg))
  (unless (file-regular-p file) (user-error "请选择输入文件"))
  (xk-rust-cp-command 'run checks (expand-file-name file)))
(defun xk-rust-run (checks)
  (interactive "P")
  (if (xk-rust-cp-p) (xk-rust-cp-command 'run checks) (xk-rust-cargo "run")))
(defun xk-rust-cp-bindings ()
  (when (xk-rust-cp-p)
    (use-local-map (copy-keymap (current-local-map)))
    (local-set-key (kbd "C-c C-c") #'xk-rust-cp-compile)
    (local-set-key (kbd "C-c C-t") #'xk-rust-cp-template)
    (local-set-key (kbd "C-c C-h") #'xk-rust-cp-header)
    (local-set-key (kbd "C-c C-i") #'xk-rust-cp-input)))
(dolist (hook '(rust-mode-hook rust-ts-mode-hook))
  (add-hook hook #'xk-rust-cp-bindings 96))
(defun xk-rust-test () (interactive) (xk-rust-cargo "test"))
(defun xk-rust-check () (interactive) (xk-rust-cargo "check"))
(defun xk-rust-keys (map)
  (define-key map (kbd "C-c C-e") #'xk-rust-cp-expand)
  (define-key map (kbd "C-c C-r") #'xk-rust-run)
  (define-key map (kbd "C-c C-t") #'xk-rust-test)
  (define-key map (kbd "C-c C-k") #'xk-rust-check))
(xk-rust-keys rust-mode-map)
(with-eval-after-load 'rust-ts-mode (xk-rust-keys rust-ts-mode-map))
(dolist (hook '(rust-mode-hook rust-ts-mode-hook))
  (add-hook hook #'xk-rust-edit 95))
(provide 'xk-rust)
