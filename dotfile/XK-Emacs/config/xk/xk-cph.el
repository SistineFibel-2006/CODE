;;; xk-cph.el --- Competitive Programming Helper for Emacs -*- lexical-binding: t; -*-
(require 'ansi-color)
(require 'button)
(require 'cl-lib)
(require 'json)
(require 'subr-x)

(defgroup xk-cph nil "Competitive Programming Helper (CPH)。" :group 'tools)

(defcustom xk-cph-port 27121
  "监听浏览器 Competitive Companion 插件的本地端口（与 VS Code CPH 一致）。"
  :type 'integer)

(defcustom xk-cph-width 0.42
  "右侧 CPH 面板窗口宽度比例。"
  :type 'number)

(defcustom xk-cph-default-language 'auto
  "抓题新建文件的默认语言：`auto' 跟随当前打开文件，或固定为 `cpp' / `rust' / `python'。"
  :type '(choice (const :tag "自动跟随当前文件" auto)
                 (const :tag "C++ (.cpp)" cpp)
                 (const :tag "Rust (.rs)" rust)
                 (const :tag "Python (.py)" python)))

(defcustom xk-cph-default-time-limit 3000
  "无题目元信息时的默认单点超时时间（毫秒）。"
  :type 'integer)

(defcustom xk-cph-output-preview-limit 1200
  "面板中单个输出块的最大显示字符数，超出时截断提示。"
  :type 'integer)

(defface xk-cph-ac-face
  '((t (:foreground "#A6E22E" :weight bold)))
  "AC 状态样式。")

(defface xk-cph-wa-face
  '((t (:foreground "#F92672" :weight bold)))
  "WA / RE / CE 状态样式。")

(defface xk-cph-tle-face
  '((t (:foreground "#FD971F" :weight bold)))
  "TLE / 运行中状态样式。")

(defface xk-cph-info-face
  '((t (:foreground "#66D9EF" :weight bold)))
  "RUN / 标题信息样式。")

(defvar xk-cph--server nil "Competitive Companion 本地 HTTP 服务进程。")
(defvar xk-cph--incoming-queue nil "待处理的抓题 JSON 队列。")
(defvar xk-cph--batch-dirs (make-hash-table :test 'equal) "同批次比赛抓题的目标目录缓存。")
(defvar xk-cph--recent-keys nil "近期已接收题目去重列表。")

(defvar xk-cph--source-file nil "当前 CPH 面板绑定的源文件路径。")
(defvar xk-cph--prob-data nil "当前题目的 .prob 元数据（alist）。")
(defvar xk-cph--results nil "当前各测试点运行结果列表。")
(defvar xk-cph--compile-state nil "编译状态：`idle' / `compiling' / `ok' / `ce'。")
(defvar xk-cph--compile-output "" "编译器的输出文本。")
(defvar xk-cph--debug-build nil "最近一次运行是否为 C-u 调试/检查构建。")
(defvar xk-cph--submit-ready nil "展开后的提交文件路径（若已自动生成）。")
(defvar xk-cph--active-proc nil "当前正在运行的编译或测试子进程。")
(defvar xk-cph--active-timer nil "当前测试点的超时计时器。")
(defvar xk-cph--folded-cases (make-hash-table :test 'eql) "面板中手动折叠/展开的测试点索引。")

;;; 语言与路径识别

(defun xk-cph--file-lang (file)
  (let ((ext (downcase (or (file-name-extension (or file "")) ""))))
    (cond ((member ext '("cpp" "cc" "cxx" "c++")) 'cpp)
          ((equal ext "rs") 'rust)
          ((equal ext "py") 'python)
          (t nil))))

(defun xk-cph--lang-ext (lang)
  (pcase lang
    ('rust "rs")
    ('python "py")
    (_ "cpp")))

(defun xk-cph--lang-label (lang)
  (pcase lang
    ('auto "自动跟随")
    ('rust "Rust (.rs)")
    ('python "Python (.py)")
    ('cpp "C++ (.cpp)")
    (_ "C++ (.cpp)")))

(defun xk-cph--detect-language ()
  "按 `xk-cph-default-language' 或当前上下文推断抓题语言。"
  (if (not (eq xk-cph-default-language 'auto))
      xk-cph-default-language
    (or (and buffer-file-name (xk-cph--file-lang buffer-file-name))
        (and xk-cph--source-file (xk-cph--file-lang xk-cph--source-file))
        (cl-loop for w in (window-list)
                 for f = (buffer-file-name (window-buffer w))
                 for l = (and f (xk-cph--file-lang f))
                 when l return l)
        (cl-loop for b in (buffer-list)
                 for f = (buffer-file-name b)
                 for l = (and f (xk-cph--file-lang f))
                 when l return l)
        'cpp)))

(defun xk-cph--target-directory ()
  "选择抓题文件默认保存目录：优先当前文件或 Dirvish/Dired 所在目录。"
  (let* ((candidates
          (append (list (current-buffer))
                  (mapcar #'window-buffer (window-list))
                  (when (and xk-cph--source-file (file-exists-p xk-cph--source-file))
                    (list (find-buffer-visiting xk-cph--source-file)))))
         (dir
          (cl-loop for b in candidates
                   when (and b (buffer-live-p b))
                   for d = (with-current-buffer b
                             (cond (buffer-file-name (file-name-directory buffer-file-name))
                                   ((derived-mode-p 'dired-mode) (dired-current-directory))
                                   (t nil)))
                   when (and d (not (file-remote-p d)) (file-directory-p d))
                   return d)))
    (file-name-as-directory
     (expand-file-name (or dir
                           (and xk-cph--source-file (file-name-directory xk-cph--source-file))
                           (let ((code "~/Desktop/CODE/"))
                             (if (file-directory-p code) code default-directory)))))))

(defun xk-cph--suggest-stem (name url)
  "从 Competitive Companion 的题目名与 URL 提取简洁文件名（如 A、C1、P1001）。"
  (let ((title (string-trim (or name "")))
        (u (or url "")))
    (cond
     ;; Luogu: URL 含 /problem/P1001 或标题以 P1001 / B2001 / CF... 开头
     ((string-match "/problem/\\([A-Za-z0-9_]+\\)\\'" u)
      (match-string 1 u))
     ;; Codeforces / AtCoder / QOJ 常见题号前缀："A. xxx" / "B - xxx" / "C1. xxx" / "Ex - xxx"
     ((string-match "\\`\\([A-Za-z][0-9A-Za-z]?\\)[ \t]*[.:：-][ \t]+" title)
      (match-string 1 title))
     ;; AtCoder URL: /tasks/abc139_b -> B（若标题未能提取）
     ((string-match "/tasks/[A-Za-z0-9]+_\\([A-Za-z0-9]+\\)\\'" u)
      (upcase (match-string 1 u)))
     (t
      (let* ((clean (replace-regexp-in-string "[^[:alnum:]_\u4e00-\u9fa5]+" "_" title))
             (clean (replace-regexp-in-string "\\`_\\|_\\'" "" clean)))
        (if (string-empty-p clean) "solution" clean))))))

;;; .cph/*.prob 读写（完全兼容 VS Code CPH）

(defun xk-cph--cph-dir (src)
  (expand-file-name ".cph/" (file-name-directory (expand-file-name src))))

(defun xk-cph--canonical-prob-path (src)
  (let* ((full (expand-file-name src))
         (true (if (file-exists-p full) (file-truename full) full))
         (base (file-name-nondirectory full))
         (hash (md5 true)))
    (expand-file-name (format ".%s_%s.prob" base hash) (xk-cph--cph-dir full))))

(defun xk-cph--find-prob-file (src)
  "查找 SRC 对应的 .cph/*.prob；兼容旧机器/Windows 迁移的同文件名及同题号 .prob。"
  (let* ((full (expand-file-name src))
         (cph-dir (xk-cph--cph-dir full))
         (base (file-name-nondirectory full))
         (stem (file-name-sans-extension base))
         (exact1 (xk-cph--canonical-prob-path full))
         (exact2 (expand-file-name (format ".%s_%s.prob" base (md5 full)) cph-dir)))
    (cond
     ((file-readable-p exact1) exact1)
     ((file-readable-p exact2) exact2)
     ((file-directory-p cph-dir)
      (let* ((same-file-rx (concat "\\`\\." (regexp-quote base) "_[0-9a-fA-F]+\\.prob\\'"))
             (same-stem-rx (concat "\\`\\." (regexp-quote stem) "\\.[^._]+_[0-9a-fA-F]+\\.prob\\'"))
             (m1 (directory-files cph-dir t same-file-rx))
             (m2 (and (null m1) (directory-files cph-dir t same-stem-rx))))
        (car (or m1 m2))))
     (t nil))))

(defun xk-cph--normalize-prob (data src)
  "标准化解析后的 .prob alist 结构。"
  (let* ((tests-raw (alist-get 'tests data))
         (idx 0)
         (tests (mapcar (lambda (tc)
                          (cl-incf idx)
                          (list (cons 'id (or (alist-get 'id tc) (+ (* ( truncate (float-time)) 1000) idx)))
                                (cons 'input (or (alist-get 'input tc) ""))
                                (cons 'output (or (alist-get 'output tc) ""))))
                        tests-raw)))
    (list (cons 'name (or (alist-get 'name data) (file-name-nondirectory src)))
          (cons 'group (or (alist-get 'group data) "Local"))
          (cons 'url (or (alist-get 'url data) ""))
          (cons 'interactive (and (alist-get 'interactive data) t))
          (cons 'memoryLimit (or (alist-get 'memoryLimit data) 512))
          (cons 'timeLimit (or (alist-get 'timeLimit data) xk-cph-default-time-limit))
          (cons 'tests tests)
          (cons 'testType (or (alist-get 'testType data) "single"))
          (cons 'input (or (alist-get 'input data) '((type . "stdin"))))
          (cons 'output (or (alist-get 'output data) '((type . "stdout"))))
          (cons 'srcPath (expand-file-name src)))))

(defun xk-cph--load-prob (src)
  "读取 SRC 的 .prob 数据；不存在时返回空测试集默认结构。"
  (let ((prob-file (xk-cph--find-prob-file src)))
    (if (and prob-file (file-readable-p prob-file))
        (condition-case err
            (with-temp-buffer
              (insert-file-contents prob-file)
              (let ((parsed (json-parse-buffer :object-type 'alist
                                               :array-type 'list
                                               :null-object nil
                                               :false-object nil)))
                (xk-cph--normalize-prob parsed src)))
          (error
           (message "CPH: 读取 %s 失败（%s），使用空配置" prob-file (error-message-string err))
           (xk-cph--normalize-prob nil src)))
      (xk-cph--normalize-prob nil src))))

(defun xk-cph--save-prob (src data)
  "将 DATA 写入 SRC 对应的 .cph/*.prob（若已有同文件名旧 .prob 则原位更新）。"
  (let* ((full (expand-file-name src))
         (cph-dir (xk-cph--cph-dir full))
         (base (file-name-nondirectory full))
         (same-file-rx (concat "\\`\\." (regexp-quote base) "_[0-9a-fA-F]+\\.prob\\'"))
         (existing (and (file-directory-p cph-dir)
                        (car (directory-files cph-dir t same-file-rx))))
         (target (or existing (xk-cph--canonical-prob-path full)))
         (payload
          `((name . ,(or (alist-get 'name data) base))
            (group . ,(or (alist-get 'group data) "Local"))
            (url . ,(or (alist-get 'url data) ""))
            (interactive . ,(if (alist-get 'interactive data) t :json-false))
            (memoryLimit . ,(or (alist-get 'memoryLimit data) 512))
            (timeLimit . ,(or (alist-get 'timeLimit data) xk-cph-default-time-limit))
            (tests . ,(vconcat (mapcar (lambda (tc)
                                         `((id . ,(or (alist-get 'id tc) (truncate (* (float-time) 1000))))
                                           (input . ,(or (alist-get 'input tc) ""))
                                           (output . ,(or (alist-get 'output tc) ""))))
                                       (alist-get 'tests data))))
            (testType . ,(or (alist-get 'testType data) "single"))
            (input . ,(or (alist-get 'input data) '((type . "stdin"))))
            (output . ,(or (alist-get 'output data) '((type . "stdout"))))
            (srcPath . ,full))))
    (make-directory cph-dir t)
    (let ((coding-system-for-write 'utf-8-unix)
          (json-encoding-pretty-print nil))
      (with-temp-file target
        (insert (json-encode payload))))
    target))

;;; Competitive Companion 本地 HTTP 接收服务

(defun xk-cph--http-filter (proc chunk)
  (let ((buf (process-buffer proc)))
    (when (buffer-live-p buf)
      (with-current-buffer buf
        (goto-char (point-max))
        (insert chunk)
        (goto-char (point-min))
        (when (search-forward "\r\n\r\n" nil t)
          (let* ((header-end (point))
                 (headers (buffer-substring-no-properties (point-min) header-end))
                 (content-len (if (string-match "\\`\\(?:.*\n\\)*?Content-Length:[ \t]*\\([0-9]+\\)"
                                                (let ((case-fold-search t)) headers))
                                  (string-to-number (match-string 1 headers))
                                0))
                 (body-bytes (- (point-max) header-end)))
            (when (>= body-bytes content-len)
              (let ((raw-body (buffer-substring-no-properties header-end (+ header-end content-len))))
                (ignore-errors
                  (process-send-string
                   proc "HTTP/1.1 200 OK\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"))
                (ignore-errors (delete-process proc))
                (kill-buffer buf)
                (xk-cph--enqueue-payload (decode-coding-string raw-body 'utf-8))))))))))

(defun xk-cph--http-sentinel (proc event)
  (when (string-match-p "\\(closed\\|finished\\|exited\\|broken\\|connection\\)" event)
    (when-let* ((buf (process-buffer proc)))
      (when (buffer-live-p buf) (kill-buffer buf)))))

(defun xk-cph--http-log (server client _message)
  (set-process-coding-system client 'binary 'binary)
  (set-process-query-on-exit-flag client nil)
  (set-process-buffer client (generate-new-buffer " *xk-cph-http*"))
  (set-process-filter client #'xk-cph--http-filter)
  (set-process-sentinel client #'xk-cph--http-sentinel)
  server)

;;;###autoload
(defun xk-cph-start-server ()
  "启动本地 Competitive Companion 监听服务（端口 `xk-cph-port'）。"
  (interactive)
  (unless (and xk-cph--server (process-live-p xk-cph--server))
    (condition-case err
        (setq xk-cph--server
              (make-network-process
               :name "xk-cph-companion"
               :server t
               :host "127.0.0.1"
               :service xk-cph-port
               :family 'ipv4
               :coding 'binary
               :noquery t
               :log #'xk-cph--http-log))
      (error
       (when (called-interactively-p 'any)
         (message "CPH 监听端口 %d 未能启动（可能已有其他实例占用）：%s"
                  xk-cph-port (error-message-string err)))))))

(defun xk-cph-stop-server ()
  "停止本地 Competitive Companion 监听服务。"
  (interactive)
  (when (and xk-cph--server (process-live-p xk-cph--server))
    (delete-process xk-cph--server))
  (setq xk-cph--server nil))

(defun xk-cph--enqueue-payload (json-str)
  (condition-case err
      (let* ((data (json-parse-string json-str
                                      :object-type 'alist
                                      :array-type 'list
                                      :null-object nil
                                      :false-object nil))
             (key (format "%s|%s" (or (alist-get 'url data) "") (or (alist-get 'name data) "")))
             (now (float-time)))
        ;; 过滤 2 秒内的重复推送
        (setq xk-cph--recent-keys
              (cl-remove-if (lambda (item) (> (- now (cdr item)) 2.0)) xk-cph--recent-keys))
        (unless (assoc key xk-cph--recent-keys)
          (push (cons key now) xk-cph--recent-keys)
          (setq xk-cph--incoming-queue (append xk-cph--incoming-queue (list data)))
          (run-at-time 0.05 nil #'xk-cph--process-queue)))
    (error (message "CPH: 解析抓题 JSON 失败：%s" (error-message-string err)))))

(defun xk-cph--insert-initial-template (lang)
  "在新建的空源文件中自动插入对应语言的竞赛模板。"
  (when (zerop (buffer-size))
    (condition-case nil
        (pcase lang
          ('cpp (when (fboundp 'xk-contest-cpp-template)
                  (xk-contest-cpp-template nil)))
          ('rust (when (fboundp 'xk-rust-cp-template)
                   (xk-rust-cp-template nil)))
          ('python
           (insert "import sys\ninput = sys.stdin.readline\n\ndef solve():\n    pass\n\nif __name__ == '__main__':\n    solve()\n")
           (goto-char (point-min))
           (when (search-forward "pass" nil t)
             (replace-match ""))))
      (error nil))))

(defun xk-cph--create-problem-file (data)
  "根据 Competitive Companion 推送的 DATA 创建题目文件、写入 .prob 并打开面板。"
  (let* ((name (or (alist-get 'name data) "Problem"))
         (url (or (alist-get 'url data) ""))
         (batch (alist-get 'batch data))
         (batch-id (alist-get 'id batch))
         (batch-size (or (alist-get 'size batch) 1))
         (lang (xk-cph--detect-language))
         (ext (xk-cph--lang-ext lang))
         (stem (xk-cph--suggest-stem name url))
         (suggested (concat stem "." ext))
         (base-dir (or (and batch-id (gethash batch-id xk-cph--batch-dirs))
                       (xk-cph--target-directory)))
         (target-path
          (cond
           ;; 整场比赛批量抓题（size > 1）：首次确认目录，后续题目自动落盘
           ((> batch-size 1)
            (unless (and batch-id (gethash batch-id xk-cph--batch-dirs))
              (let ((chosen-dir (read-directory-name
                                 (format "CPH 批量抓取比赛（共 %d 题，语言 .%s）保存到目录：" batch-size ext)
                                 base-dir base-dir)))
                (setq base-dir (file-name-as-directory (expand-file-name chosen-dir)))
                (make-directory base-dir t)
                (when batch-id (puthash batch-id base-dir xk-cph--batch-dirs))))
            (expand-file-name suggested base-dir))
           ;; 单题抓取：底部一行快速确认，直接回车即可，也可顺手改成 A.rs / B.cpp
           (t
            (let* ((prompt (format "CPH 新建 [%s]（目录 %s）："
                                   name (abbreviate-file-name base-dir)))
                   (input (string-trim (read-string prompt suggested))))
              (when (string-empty-p input) (setq input suggested))
              (expand-file-name input base-dir))))))
    (make-directory (file-name-directory target-path) t)
    (let* ((actual-lang (or (xk-cph--file-lang target-path) lang))
           (norm (xk-cph--normalize-prob data target-path))
           (buf (find-file-noselect target-path)))
      (xk-cph--save-prob target-path norm)
      (with-current-buffer buf
        (when (zerop (buffer-size))
          (xk-cph--insert-initial-template actual-lang)
          (let ((inhibit-message t)) (save-buffer))))
      ;; 单题或批量第一题时自动切到该文件并展示右侧 CPH 面板
      (when (or (<= batch-size 1)
                (not (and xk-cph--source-file
                          (equal (file-name-directory xk-cph--source-file)
                                 (file-name-directory target-path)))))
        (switch-to-buffer buf)
        (when (fboundp 'select-frame-set-input-focus)
          (select-frame-set-input-focus (selected-frame)))
        (xk-cph--bind-source target-path)
        (xk-cph--show-panel nil))
      (message "CPH 已导入：%s → %s（共 %d 组样例，按 C-c C-p 运行）"
               name (abbreviate-file-name target-path) (length (alist-get 'tests norm))))))

(defun xk-cph--process-queue ()
  (when (and xk-cph--incoming-queue (not (active-minibuffer-window)))
    (let ((item (pop xk-cph--incoming-queue)))
      (unwind-protect
          (xk-cph--create-problem-file item)
        (when xk-cph--incoming-queue
          (run-at-time 0.05 nil #'xk-cph--process-queue))))))

;;; 编译、展开与判题执行引擎

(defun xk-cph--abort-active ()
  (when xk-cph--active-timer
    (cancel-timer xk-cph--active-timer)
    (setq xk-cph--active-timer nil))
  (when (and xk-cph--active-proc (process-live-p xk-cph--active-proc))
    (ignore-errors (delete-process xk-cph--active-proc)))
  (setq xk-cph--active-proc nil))

(defun xk-cph--normalize-output (s)
  "按 OJ 常规比较规则标准化输出：统一换行符、去除每行末尾空白及文末多余空行。"
  (let* ((s (replace-regexp-in-string "\r\n?" "\n" (or s "")))
         (lines (mapcar (lambda (line) (replace-regexp-in-string "[ \t]+\\'" "" line))
                        (split-string s "\n"))))
    (while (and lines (string-empty-p (car (last lines))))
      (setq lines (butlast lines)))
    (string-join lines "\n")))

(defun xk-cph--first-diff-hint (expected actual)
  "返回首个不一致的行号与简短对比说明。"
  (let ((el (split-string (xk-cph--normalize-output expected) "\n"))
        (al (split-string (xk-cph--normalize-output actual) "\n"))
        (line 1)
        (found nil))
    (while (and (not found) (or el al))
      (let ((e (car el)) (a (car al)))
        (unless (equal e a)
          (setq found (format "第 %d 行不一致（期望 `%s`，实际 `%s`）"
                              line
                              (truncate-string-to-width (or e "<EOF>") 32 nil nil "…")
                              (truncate-string-to-width (or a "<EOF>") 32 nil nil "…")))))
      (setq el (cdr el) al (cdr al) line (1+ line)))
    found))

(defun xk-cph--submit-path (src)
  "计算 SRC 对应的展开提交文件路径（若不属于 C++/Rust 竞赛环境则返回 nil）。"
  (let* ((full (expand-file-name src))
         (dir (file-name-directory full))
         (name (file-name-nondirectory full))
         (base (file-name-base full))
         (lang (xk-cph--file-lang full)))
    (cond
     ((and (eq lang 'cpp)
           (not (equal name "submit.cpp"))
           (not (string-suffix-p ".submit.cpp" name))
           (boundp 'xk-contest-cpp-root)
           (file-readable-p (expand-file-name "scripts/expand_templates.py" xk-contest-cpp-root)))
      (expand-file-name (if (equal name "std.cpp") "submit.cpp" (concat base ".submit.cpp")) dir))
     ((and (eq lang 'rust)
           (not (equal name "submit.rs"))
           (not (string-suffix-p ".submit.rs" name))
           (fboundp 'xk-rust-cp-root)
           (fboundp 'xk-rust-cp-p)
           (with-temp-buffer
             (setq default-directory dir)
             (xk-rust-cp-p))
           (file-readable-p (expand-file-name "scripts/expand_templates.py" (xk-rust-cp-root))))
      (expand-file-name (if (equal name "std.rs") "submit.rs" (concat base ".submit.rs")) dir))
     (t nil))))

(defun xk-cph--expand-submit (src &optional sync)
  "为 SRC 展开生成 submit 文件；SYNC 为非 nil 时同步执行并返回生成路径。"
  (let ((out (xk-cph--submit-path src)))
    (when (and out (not (file-symlink-p out)))
      (let* ((lang (xk-cph--file-lang src))
             (py (or (executable-find "python3") (executable-find "python") (executable-find "py")))
             (root (if (eq lang 'cpp)
                       (expand-file-name xk-contest-cpp-root)
                     (xk-rust-cp-root)))
             (script (expand-file-name "scripts/expand_templates.py" root)))
        (when (and py (file-readable-p script))
          (if sync
              (when (zerop (call-process py nil nil nil script (expand-file-name src) out root))
                (setq xk-cph--submit-ready out)
                out)
            (make-process
             :name "xk-cph-expand"
             :command (list py script (expand-file-name src) out root)
             :noquery t
             :connection-type 'pipe
             :sentinel (lambda (_p _e)
                         (when (file-readable-p out)
                           (setq xk-cph--submit-ready out)
                           (xk-cph--render-panel))))
            out))))))

(defun xk-cph--build-plan (src debug)
  "为 SRC 生成 `(编译命令列表 运行命令列表 环境变量增量)'。"
  (let* ((full (file-truename (expand-file-name src)))
         (lang (xk-cph--file-lang full))
         (exe-suffix (if (eq system-type 'windows-nt) ".exe" "")))
    (pcase lang
      ('cpp
       (let* ((compiler (or (and (boundp 'xk-contest-cpp-compiler)
                                 (executable-find xk-contest-cpp-compiler))
                            (executable-find "g++-15")
                            (executable-find "g++")
                            (executable-find "clang++")
                            (user-error "CPH: 未找到 C++ 编译器")))
              (std (if (boundp 'xk-contest-cpp-standard) xk-contest-cpp-standard "c++23"))
              (cp-root (if (boundp 'xk-contest-cpp-root)
                           (expand-file-name xk-contest-cpp-root)
                         (expand-file-name "~/Desktop/CP/")))
              (build-root (if (boundp 'xk-contest-cpp-build-directory)
                              xk-contest-cpp-build-directory
                            (expand-file-name "xk-contest-build/" user-emacs-directory)))
              (dir (expand-file-name (secure-hash 'sha256 full) build-root))
              (bin (expand-file-name (concat (if debug "main-debug" "main") exe-suffix) dir))
              (flags (append (list (concat "-std=" std) "-Wall" "-Wextra" "-g" "-DDEBUG"
                                   "-fdiagnostics-color=always")
                             (when (file-directory-p cp-root)
                               (list "-I" cp-root "-I" (expand-file-name "templa" cp-root)))
                             (if debug
                                 '("-O0" "-D_GLIBCXX_ASSERTIONS" "-D_GLIBCXX_DEBUG")
                               '("-O2")))))
         (make-directory dir t)
         (list (list (append (list compiler) flags (list full "-o" bin)))
               (list bin)
               '("DEBUG=1"))))
      ('rust
       (let* ((rustc (or (executable-find "rustc") (user-error "CPH: 未找到 rustc")))
              (cargo (executable-find "cargo"))
              (cp-root (if (fboundp 'xk-rust-cp-root)
                           (xk-rust-cp-root)
                         (expand-file-name "~/Desktop/CP_rs/")))
              (has-templa (file-readable-p (expand-file-name "templa/mod.rs" cp-root)))
              (cache (expand-file-name "xk-rust-build/" user-emacs-directory))
              (rlib (expand-file-name "debug/libtempla.rlib" cache))
              (bin (expand-file-name (concat (secure-hash 'sha256 full)
                                             (if debug "-debug" "") exe-suffix)
                                     cache))
              (compile-steps nil))
         (make-directory cache t)
         (when (and has-templa cargo)
           (push (list cargo "build" "--quiet" "--lib"
                       "--manifest-path" (expand-file-name "Cargo.toml" cp-root)
                       "--target-dir" cache)
                 compile-steps))
         (push (append (list rustc "--edition=2021" "--crate-name" "solution"
                             "--color" "always"
                             "-C" (if debug "opt-level=0" "opt-level=2")
                             "-C" "debug-assertions=yes"
                             "-C" (if debug "overflow-checks=yes" "overflow-checks=no"))
                       (when (and has-templa (or cargo (file-readable-p rlib)))
                         (list "--extern" (concat "templa=" rlib)))
                       (list full "-o" bin))
               compile-steps)
         (list (nreverse compile-steps)
               (list bin)
               '("DEBUG=1" "RUST_BACKTRACE=short"))))
      ('python
       (let ((py (or (executable-find "python3")
                     (executable-find "python")
                     (executable-find "py")
                     (user-error "CPH: 未找到 Python 解释器"))))
         (list nil (list py full) '("PYTHONUNBUFFERED=1"))))
      (_ (user-error "CPH 当前支持 C++ (.cpp)、Rust (.rs) 和 Python (.py) 文件")))))

(defun xk-cph--run-compile-steps (steps env-add on-success)
  "依次异步执行编译步骤列表 STEPS，全部成功后调用 ON-SUCCESS。"
  (if (null steps)
      (progn
        (setq xk-cph--compile-state 'ok)
        (xk-cph--render-panel)
        (funcall on-success))
    (let* ((cmd (car steps))
           (out-buf (generate-new-buffer " *xk-cph-compile*"))
           (process-environment (append env-add process-environment))
           (default-directory (file-name-directory xk-cph--source-file)))
      (setq xk-cph--active-proc
            (make-process
             :name "xk-cph-compile"
             :buffer out-buf
             :command cmd
             :noquery t
             :connection-type 'pipe
             :sentinel
             (lambda (proc _event)
               (when (memq (process-status proc) '(exit signal))
                 (let ((code (process-exit-status proc))
                       (text (if (buffer-live-p out-buf)
                                 (with-current-buffer out-buf (buffer-string))
                               "")))
                   (when (buffer-live-p out-buf) (kill-buffer out-buf))
                   (setq xk-cph--compile-output
                         (if (string-empty-p xk-cph--compile-output)
                             text
                           (concat xk-cph--compile-output "\n" text)))
                   (if (and (eq (process-status proc) 'exit) (zerop code))
                       (xk-cph--run-compile-steps (cdr steps) env-add on-success)
                     (setq xk-cph--active-proc nil
                           xk-cph--compile-state 'ce
                           xk-cph--results
                           (mapcar (lambda (r)
                                     (if (eq (plist-get r :status) 'queued) '(:status idle) r))
                                   xk-cph--results))
                     (xk-cph--render-panel)
                     (message "CPH: 编译失败（详见右侧 CPH 面板）"))))))))))

(defvar xk-cph--fresh-binary nil "标记刚编译完成后的首次执行（macOS 首次加载新二进制会有 syspolicyd 校验开销）。")

(defun xk-cph--run-test-queue (indices run-cmd env-add)
  "依次异步运行 INDICES（0-based）中的各个测试点。"
  (if (null indices)
      (progn
        (setq xk-cph--active-proc nil)
        (let* ((judged (cl-remove-if-not
                        (lambda (r) (memq (plist-get r :status) '(ac wa tle re run)))
                        xk-cph--results))
               (all-ok (and judged
                            (cl-every (lambda (r) (memq (plist-get r :status) '(ac run)))
                                      judged)))
               (ac-cnt (cl-count-if (lambda (r) (memq (plist-get r :status) '(ac run)))
                                    xk-cph--results))
               (total (length xk-cph--results)))
          (when all-ok
            (xk-cph--expand-submit xk-cph--source-file nil))
          (xk-cph--render-panel)
          (message "CPH 判题完成：通过 %d/%d%s"
                   ac-cnt total
                   (if all-ok "（全部通过，按 y 或 C-c C-y 复制提交代码）" ""))))
    (let* ((idx (car indices))
           (tests (alist-get 'tests xk-cph--prob-data))
           (tc (nth idx tests))
           (input-str (or (alist-get 'input tc) ""))
           (expected-str (or (alist-get 'output tc) ""))
           (base-limit (max 200 (or (alist-get 'timeLimit xk-cph--prob-data)
                                    xk-cph-default-time-limit)))
           (limit-ms (+ base-limit
                        (if (and xk-cph--fresh-binary (eq system-type 'darwin)) 1500 0)))
           (stdout-buf (generate-new-buffer " *xk-cph-out*"))
           (stderr-buf (generate-new-buffer " *xk-cph-err*"))
           (process-environment (append env-add process-environment))
           (default-directory (file-name-directory xk-cph--source-file))
           (start-time (float-time))
           (timed-out nil))
      (setq xk-cph--fresh-binary nil)
      (setf (nth idx xk-cph--results) (list :status 'running))
      (xk-cph--render-panel)
      (let* ((err-proc (make-pipe-process
                        :name "xk-cph-stderr"
                        :buffer stderr-buf
                        :coding 'utf-8
                        :noquery t
                        :sentinel #'ignore))
             (proc (make-process
                    :name (format "xk-cph-case-%d" (1+ idx))
                    :buffer stdout-buf
                    :stderr err-proc
                    :command run-cmd
                    :coding 'utf-8-unix
                    :noquery t
                    :connection-type 'pipe
                    :sentinel
                    (lambda (p _ev)
                      (when (memq (process-status p) '(exit signal))
                        (when xk-cph--active-timer
                          (cancel-timer xk-cph--active-timer)
                          (setq xk-cph--active-timer nil))
                        (when (process-live-p err-proc)
                          (accept-process-output err-proc 0.02)
                          (ignore-errors (delete-process err-proc)))
                        (let* ((elapsed (round (* 1000.0 (- (float-time) start-time))))
                               (code (process-exit-status p))
                               (actual (if (buffer-live-p stdout-buf)
                                           (with-current-buffer stdout-buf (buffer-string))
                                         ""))
                               (err-out (if (buffer-live-p stderr-buf)
                                            (with-current-buffer stderr-buf (buffer-string))
                                          ""))
                               (norm-exp (xk-cph--normalize-output expected-str))
                               (norm-act (xk-cph--normalize-output actual))
                               (status
                                (cond
                                 (timed-out 'tle)
                                 ((or (not (eq (process-status p) 'exit)) (not (zerop code))) 're)
                                 ((string-empty-p (string-trim expected-str)) 'run)
                                 ((equal norm-exp norm-act) 'ac)
                                 (t 'wa)))
                               (diff-hint (when (eq status 'wa)
                                            (xk-cph--first-diff-hint expected-str actual))))
                          (when (buffer-live-p stdout-buf) (kill-buffer stdout-buf))
                          (when (buffer-live-p stderr-buf) (kill-buffer stderr-buf))
                          (setf (nth idx xk-cph--results)
                                (list :status status
                                      :time elapsed
                                      :exit code
                                      :stdout actual
                                      :stderr err-out
                                      :hint diff-hint))
                          ;; 非 AC 自动展开详情，AC 默认保持精简
                          (if (eq status 'ac)
                              (remhash idx xk-cph--folded-cases)
                            (puthash idx 'open xk-cph--folded-cases))
                          (xk-cph--render-panel)
                          (xk-cph--run-test-queue (cdr indices) run-cmd env-add)))))))
        (setq xk-cph--active-proc proc)
        (setq xk-cph--active-timer
              (run-at-time (/ limit-ms 1000.0) nil
                           (lambda ()
                             (when (process-live-p proc)
                               (setq timed-out t)
                               (ignore-errors (delete-process proc))))))
        (ignore-errors
          (unless (string-empty-p input-str)
            (process-send-string proc input-str))
          (process-send-eof proc))))))

(defun xk-cph--bind-source (src)
  "切换或刷新 CPH 面板绑定的源文件 SRC。"
  (let ((full (expand-file-name src)))
    (unless (equal xk-cph--source-file full)
      (xk-cph--abort-active)
      (clrhash xk-cph--folded-cases)
      (setq xk-cph--source-file full
            xk-cph--compile-state 'idle
            xk-cph--compile-output ""
            xk-cph--submit-ready (let ((sub (xk-cph--submit-path full)))
                                   (and sub (file-readable-p sub) sub))))
    (setq xk-cph--prob-data (xk-cph--load-prob full))
    (let ((n (length (alist-get 'tests xk-cph--prob-data))))
      (unless (= (length xk-cph--results) n)
        (setq xk-cph--results (make-list n (list :status 'idle)))))))

(defun xk-cph--execute-tests (src indices debug)
  "编译 SRC 并运行 INDICES 指定的测试点（INDICES 为 nil 时运行全部）。"
  (xk-cph--abort-active)
  (xk-cph--bind-source src)
  (let* ((tests (alist-get 'tests xk-cph--prob-data))
         (total (length tests))
         (run-indices (or indices (number-sequence 0 (1- total)))))
    (if (zerop total)
        (progn
          (xk-cph--show-panel t)
          (message "当前文件暂无 CPH 样例：在面板按 a 新增样例，或在浏览器点击 Competitive Companion 抓题"))
      (pcase-let ((`(,compile-steps ,run-cmd ,env-add) (xk-cph--build-plan src debug)))
        (setq xk-cph--debug-build (and debug t)
              xk-cph--fresh-binary (not (null compile-steps))
              xk-cph--compile-state (if compile-steps 'compiling 'ok)
              xk-cph--compile-output "")
        (dolist (i run-indices)
          (when (< i total)
            (setf (nth i xk-cph--results) (list :status 'queued))))
        (xk-cph--show-panel nil)
        (xk-cph--run-compile-steps
         compile-steps env-add
         (lambda ()
           (xk-cph--run-test-queue run-indices run-cmd env-add)))))))

;;; 右侧交互面板渲染与操作

(defun xk-cph--insert-block (label text &optional ansi)
  (insert (propertize (concat "    " label "\n") 'face 'shadow))
  (let* ((clean (replace-regexp-in-string "\r\n?" "\n" (or text "")))
         (truncated (> (length clean) xk-cph-output-preview-limit))
         (shown (if truncated
                    (concat (substring clean 0 xk-cph-output-preview-limit) "\n…[已截断]")
                  clean))
         (rendered (if ansi (ansi-color-apply shown) shown))
         (lines (split-string (string-remove-suffix "\n" rendered) "\n")))
    (if (string-empty-p (string-trim clean))
        (insert (propertize "      <空>\n" 'face 'shadow))
      (dolist (line lines)
        (insert "      " line "\n")))))

(defun xk-cph--status-badge (res)
  (let ((st (plist-get res :status))
        (ms (plist-get res :time))
        (code (plist-get res :exit)))
    (pcase st
      ('ac      (propertize (format "AC · %dms" (or ms 0)) 'face 'xk-cph-ac-face))
      ('run     (propertize (format "已运行 · %dms" (or ms 0)) 'face 'xk-cph-info-face))
      ('wa      (propertize (format "WA · %dms" (or ms 0)) 'face 'xk-cph-wa-face))
      ('tle     (propertize (format "TLE > %dms" (or ms 0)) 'face 'xk-cph-tle-face))
      ('re      (propertize (format "RE (exit %s) · %dms" (or code "?") (or ms 0)) 'face 'xk-cph-wa-face))
      ('running (propertize "运行中…" 'face 'xk-cph-tle-face))
      ('queued  (propertize "等待中…" 'face 'shadow))
      (_        (propertize "未运行" 'face 'shadow)))))

(defun xk-cph--render-panel ()
  (let ((buf (get-buffer "*XK CPH*")))
    (when (buffer-live-p buf)
      (with-current-buffer buf
        (let ((inhibit-read-only t)
              (saved-line (line-number-at-pos))
              (name (or (alist-get 'name xk-cph--prob-data) "未绑定题目"))
              (group (alist-get 'group xk-cph--prob-data))
              (url (or (alist-get 'url xk-cph--prob-data) ""))
              (tl (or (alist-get 'timeLimit xk-cph--prob-data) xk-cph-default-time-limit))
              (ml (or (alist-get 'memoryLimit xk-cph--prob-data) 512))
              (tests (alist-get 'tests xk-cph--prob-data)))
          (erase-buffer)
          (insert (propertize (concat "CPH · " name) 'face '(:weight bold)))
          (when xk-cph--debug-build
            (insert " " (propertize "[Debug/检查构建]" 'face 'xk-cph-tle-face)))
          (insert "\n")
          (insert (propertize
                   (format "%s  │  %dms / %dMB  │  抓题语言: %s (端口 %s)\n"
                           (if (and group (not (equal group "Local")))
                               group
                             (if xk-cph--source-file
                                 (file-name-nondirectory xk-cph--source-file)
                               "本地"))
                           tl ml
                           (xk-cph--lang-label xk-cph-default-language)
                           (if (and xk-cph--server (process-live-p xk-cph--server))
                               (number-to-string xk-cph-port) "未监听"))
                   'face 'shadow))
          (when xk-cph--source-file
            (insert (propertize (format "源文件: %s\n" (abbreviate-file-name xk-cph--source-file))
                                'face 'font-lock-comment-face)))
          (insert (propertize
                   "按键: r 全跑 · R 调试跑 · 1-9 单跑 · a 新增 · e 编辑 · d 删除 · TAB 展开/折叠 · y 复制提交 · l 语言 · o 网页 · q 关闭\n"
                   'face 'shadow))

          ;; 总体编译 / 通过状态栏
          (insert "\n")
          (pcase xk-cph--compile-state
            ('compiling
             (insert (propertize "● 正在编译…" 'face 'xk-cph-tle-face) "\n"))
            ('ce
             (insert (propertize "✗ 编译失败 (CE)" 'face 'xk-cph-wa-face) "\n\n")
             (insert (ansi-color-apply xk-cph--compile-output) "\n"))
            (_
             (when tests
               (let* ((total (length tests))
                      (done (cl-count-if (lambda (r) (memq (plist-get r :status) '(ac wa tle re run)))
                                         xk-cph--results))
                      (ok (cl-count-if (lambda (r) (memq (plist-get r :status) '(ac run)))
                                       xk-cph--results)))
                 (when (> done 0)
                   (insert (propertize (format "%s 通过 %d/%d"
                                               (if (= ok total) "✓" "•") ok total)
                                       'face (if (= ok total) 'xk-cph-ac-face 'xk-cph-wa-face)))
                   (when (and (= ok total) xk-cph--submit-ready)
                     (insert (propertize (format "  │  已生成 %s（按 y 复制提交）"
                                                 (file-name-nondirectory xk-cph--submit-ready))
                                         'face 'font-lock-comment-face)))
                   (insert "\n"))))))

          ;; 测试样例列表
          (if (null tests)
              (insert "\n" (propertize "暂无测试样例：按 a 手动新增样例，或在浏览器点击 Competitive Companion 自动导入。\n"
                                       'face 'shadow))
            (cl-loop for tc in tests
                     for idx from 0
                     for res = (or (nth idx xk-cph--results) '(:status idle))
                     for st = (plist-get res :status)
                     for folded-state = (gethash idx xk-cph--folded-cases)
                     ;; AC 样例默认折叠输出只占一行，按 TAB/RET 可随时展开看详情；WA/RE/TLE/未运行默认展开
                     for expanded = (if (eq st 'ac) (eq folded-state 'open) (not (eq folded-state 'closed)))
                     do
                     (insert "\n")
                     (let ((line-beg (point))
                           (idx-copy idx))
                       (insert-text-button
                        (format "%s 样例 #%d" (if expanded "▾" "▸") (1+ idx))
                        'face 'font-lock-keyword-face
                        'follow-link t
                        'xk-cph-index idx-copy
                        'help-echo "点击或按 TAB/RET 展开/折叠；e 编辑；d 删除"
                        'action (lambda (_b) (xk-cph-toggle-case idx-copy)))
                       (insert "  [" (xk-cph--status-badge res) "]")
                       (when-let* ((hint (plist-get res :hint)))
                         (insert "  " (propertize hint 'face 'xk-cph-wa-face)))
                       (put-text-property line-beg (point) 'xk-cph-case idx-copy)
                       (insert "\n"))
                     (when expanded
                       (let ((detail-beg (point)))
                         (xk-cph--insert-block "输入 (Input):" (alist-get 'input tc))
                         (unless (string-empty-p (string-trim (or (alist-get 'output tc) "")))
                           (xk-cph--insert-block "期望 (Expected):" (alist-get 'output tc)))
                         (when (memq st '(ac wa tle re run))
                           (xk-cph--insert-block "实际 (Stdout):" (plist-get res :stdout)))
                         (put-text-property detail-beg (point) 'xk-cph-case idx)))
                     ;; 即使 AC 折叠，只要有 dbg!/debug 的 stderr 输出也单独醒目展示
                     (let ((err-str (plist-get res :stderr)))
                       (when (and err-str (not (string-empty-p (string-trim err-str))))
                         (let ((err-beg (point)))
                           (xk-cph--insert-block "调试 (Stderr / dbg!):" err-str t)
                           (put-text-property err-beg (point) 'xk-cph-case idx))))))
          (unless (string-empty-p url)
            (insert "\n" (propertize (concat "原题: " url "\n") 'face 'shadow)))
          (goto-char (point-min))
          (forward-line (1- (max 1 saved-line))))))))

(defun xk-cph--show-panel (&optional focus)
  "在右侧显示 `*XK CPH*' 面板；FOCUS 为非 nil 时切换光标到面板。"
  (let ((buf (get-buffer-create "*XK CPH*")))
    (with-current-buffer buf
      (unless (derived-mode-p 'xk-cph-mode)
        (xk-cph-mode)))
    (xk-cph--render-panel)
    (let ((win (display-buffer-in-side-window
                buf `((side . right) (slot . 0) (window-width . ,xk-cph-width)))))
      (when (and focus (window-live-p win))
        (select-window win)))))

(defun xk-cph--case-at-point ()
  "获取面板光标所在的测试点序号（0-based），若不在某样例上则提示输入编号。"
  (let ((total (length (alist-get 'tests xk-cph--prob-data))))
    (when (zerop total) (user-error "当前没有测试样例"))
    (or (get-text-property (point) 'xk-cph-case)
        (save-excursion
          (beginning-of-line)
          (get-text-property (point) 'xk-cph-case))
        (if (= total 1)
            0
          (let ((n (read-number (format "选择样例编号 (1-%d)：" total) 1)))
            (unless (and (>= n 1) (<= n total))
              (user-error "样例编号超出范围 (1-%d)" total))
            (1- n))))))

(defun xk-cph-toggle-case (&optional idx)
  "折叠或展开光标处（或 IDX 指定）的样例详情。"
  (interactive)
  (let* ((i (or idx (xk-cph--case-at-point)))
         (res (or (nth i xk-cph--results) '(:status idle)))
         (st (plist-get res :status))
         (cur (gethash i xk-cph--folded-cases)))
    (if (eq st 'ac)
        (if (eq cur 'open) (remhash i xk-cph--folded-cases) (puthash i 'open xk-cph--folded-cases))
      (if (eq cur 'closed) (remhash i xk-cph--folded-cases) (puthash i 'closed xk-cph--folded-cases)))
    (xk-cph--render-panel)))

;;; 多行样例编辑器（新增 / 修改测试点）

(defvar-local xk-cph--edit-context nil)
(defconst xk-cph--edit-sep "=== 期望输出 (Expected，可留空仅查看程序输出) ===")

(defvar xk-cph-edit-mode-map
  (let ((map (make-sparse-keymap)))
    (define-key map (kbd "C-c C-c") #'xk-cph-edit-commit)
    (define-key map (kbd "C-c C-k") #'xk-cph-edit-cancel)
    map))

(define-derived-mode xk-cph-edit-mode text-mode "CPH-Edit"
  "编辑多行测试样例：C-c C-c 保存并运行该样例，C-c C-k 取消。"
  (setq-local header-line-format "编辑 CPH 测试样例  │  C-c C-c 保存并运行  │  C-c C-k 取消"))

(defun xk-cph--open-case-editor (src idx input output)
  "打开多行样例编辑缓冲区；IDX 为 nil 表示新增，否则为修改第 IDX 个样例。"
  (let ((buf (get-buffer-create "*XK CPH 编辑样例*")))
    (with-current-buffer buf
      (xk-cph-edit-mode)
      (setq xk-cph--edit-context (list :src src :index idx))
      (erase-buffer)
      (insert "=== 输入 (Input) ===\n"
              (string-remove-suffix "\n" (or input "")) "\n"
              xk-cph--edit-sep "\n"
              (string-remove-suffix "\n" (or output "")) "\n")
      (goto-char (point-min))
      (forward-line 1))
    (pop-to-buffer buf)))

(defun xk-cph-edit-commit ()
  "保存当前编辑的样例并立即运行该测试点。"
  (interactive)
  (unless xk-cph--edit-context (user-error "不在 CPH 样例编辑缓冲区中"))
  (let* ((src (plist-get xk-cph--edit-context :src))
         (idx (plist-get xk-cph--edit-context :index))
         (raw (buffer-string)))
    (save-excursion
      (goto-char (point-min))
      (when (looking-at "^=== 输入.*===\n")
        (setq raw (buffer-substring-no-properties (match-end 0) (point-max)))))
    (let* ((pos (string-search xk-cph--edit-sep raw))
           (in-part (if pos (substring raw 0 pos) raw))
           (out-part (if pos
                         (replace-regexp-in-string "\\`[^\n]*\n?" "" (substring raw pos))
                       ""))
           (clean-in (let ((s (string-trim-right in-part "[ \t\n\r]+")))
                       (if (string-empty-p s) "" (concat s "\n"))))
           (clean-out (let ((s (string-trim-right out-part "[ \t\n\r]+")))
                        (if (string-empty-p s) "" (concat s "\n")))))
      (xk-cph--bind-source src)
      (let* ((tests (copy-sequence (alist-get 'tests xk-cph--prob-data)))
             (new-tc `((id . ,(truncate (* (float-time) 1000)))
                       (input . ,clean-in)
                       (output . ,clean-out)))
             (target-idx (or idx (length tests))))
        (if idx
            (setf (nth idx tests) new-tc
                  (nth idx xk-cph--results) (list :status 'idle))
          (setq tests (append tests (list new-tc))
                xk-cph--results (append xk-cph--results (list (list :status 'idle)))))
        (setf (alist-get 'tests xk-cph--prob-data) tests)
        (xk-cph--save-prob src xk-cph--prob-data)
        (quit-window t)
        (xk-cph--execute-tests src (list target-idx) xk-cph--debug-build)))))

(defun xk-cph-edit-cancel ()
  "放弃样例修改并关闭编辑窗口。"
  (interactive)
  (quit-window t))

;;; 用户命令（源码缓冲区与 CPH 面板通用）

(defun xk-cph--resolve-source ()
  "确定当前命令要操作的源文件路径。"
  (cond
   ((and buffer-file-name (xk-cph--file-lang buffer-file-name))
    (when (buffer-modified-p) (save-buffer))
    (expand-file-name buffer-file-name))
   (xk-cph--source-file
    (when-let* ((b (find-buffer-visiting xk-cph--source-file)))
      (with-current-buffer b
        (when (buffer-modified-p) (save-buffer))))
    xk-cph--source-file)
   (t (user-error "请先打开一个 .cpp / .rs / .py 源文件"))))

;;;###autoload
(defun xk-cph-run-all (&optional debug)
  "保存、编译并运行当前题目的全部 CPH 测试样例；加 C-u 使用调试/检查构建。"
  (interactive "P")
  (let ((src (xk-cph--resolve-source)))
    (xk-cph--execute-tests src nil debug)))

(defun xk-cph-run-debug ()
  "以调试/溢出检查模式运行全部 CPH 测试样例。"
  (interactive)
  (xk-cph-run-all t))

(defun xk-cph-run-one (&optional idx)
  "单跑当前光标处（或编号 IDX）的测试样例。"
  (interactive)
  (let* ((src (xk-cph--resolve-source))
         (_ (xk-cph--bind-source src))
         (i (or idx (xk-cph--case-at-point))))
    (xk-cph--execute-tests src (list i) xk-cph--debug-build)))

;;;###autoload
(defun xk-cph-panel ()
  "打开或聚焦右侧 CPH 面板（同时绑定当前源文件）。"
  (interactive)
  (when (and buffer-file-name (xk-cph--file-lang buffer-file-name))
    (xk-cph--bind-source buffer-file-name))
  (xk-cph--show-panel t))

;;;###autoload
(defun xk-cph-add-case ()
  "为当前源文件新增一组自定义测试样例。"
  (interactive)
  (let ((src (xk-cph--resolve-source)))
    (xk-cph--open-case-editor src nil "" "")))

(defun xk-cph-edit-case ()
  "编辑当前选中的测试样例。"
  (interactive)
  (let* ((src (xk-cph--resolve-source))
         (_ (xk-cph--bind-source src))
         (idx (xk-cph--case-at-point))
         (tc (nth idx (alist-get 'tests xk-cph--prob-data))))
    (xk-cph--open-case-editor src idx (alist-get 'input tc) (alist-get 'output tc))))

(defun xk-cph-delete-case ()
  "删除当前选中的测试样例。"
  (interactive)
  (let* ((src (xk-cph--resolve-source))
         (_ (xk-cph--bind-source src))
         (idx (xk-cph--case-at-point)))
    (when (y-or-n-p (format "确定删除样例 #%d？" (1+ idx)))
      (let ((tests (alist-get 'tests xk-cph--prob-data)))
        (setf (alist-get 'tests xk-cph--prob-data)
              (append (cl-subseq tests 0 idx) (cl-subseq tests (1+ idx))))
        (setq xk-cph--results
              (append (cl-subseq xk-cph--results 0 idx) (cl-subseq xk-cph--results (1+ idx))))
        (clrhash xk-cph--folded-cases)
        (xk-cph--save-prob src xk-cph--prob-data)
        (xk-cph--render-panel)))))

;;;###autoload
(defun xk-cph-copy-submit ()
  "自动展开 templa 模板并将最终提交代码复制到系统剪贴板。"
  (interactive)
  (let* ((src (xk-cph--resolve-source))
         (expanded (xk-cph--expand-submit src t))
         (target (or expanded src)))
    (unless (file-readable-p target)
      (user-error "找不到可复制的提交文件：%s" target))
    (let* ((content (with-temp-buffer
                      (insert-file-contents target)
                      (buffer-string)))
           (lines (count-lines (point-min) (point-max)))
           (select-enable-clipboard t))
      (with-temp-buffer
        (insert content)
        (setq lines (count-lines (point-min) (point-max))))
      (kill-new content)
      (xk-cph--render-panel)
      (message "CPH 已复制提交代码到剪贴板：%s（%d 行，可直接去网页粘贴提交）"
               (file-name-nondirectory target) lines))))

(defun xk-cph-open-url ()
  "在默认浏览器中打开当前题目的原题网页。"
  (interactive)
  (when (and buffer-file-name (xk-cph--file-lang buffer-file-name))
    (xk-cph--bind-source buffer-file-name))
  (let ((url (alist-get 'url xk-cph--prob-data)))
    (if (or (null url) (string-empty-p url))
        (user-error "当前题目没有记录原题 URL")
      (browse-url url))))

;;;###autoload
(defun xk-cph-cycle-language ()
  "在 `自动跟随 → C++ → Rust → Python' 之间切换抓题默认语言。"
  (interactive)
  (setq xk-cph-default-language
        (pcase xk-cph-default-language
          ('auto 'cpp)
          ('cpp 'rust)
          ('rust 'python)
          (_ 'auto)))
  (xk-cph--render-panel)
  (message "CPH 抓题默认语言已切换为：%s" (xk-cph--lang-label xk-cph-default-language)))

(defvar xk-cph-mode-map
  (let ((map (make-sparse-keymap)))
    (set-keymap-parent map special-mode-map)
    (define-key map (kbd "r") #'xk-cph-run-all)
    (define-key map (kbd "R") #'xk-cph-run-debug)
    (define-key map (kbd "a") #'xk-cph-add-case)
    (define-key map (kbd "e") #'xk-cph-edit-case)
    (define-key map (kbd "d") #'xk-cph-delete-case)
    (define-key map (kbd "y") #'xk-cph-copy-submit)
    (define-key map (kbd "c") #'xk-cph-copy-submit)
    (define-key map (kbd "o") #'xk-cph-open-url)
    (define-key map (kbd "l") #'xk-cph-cycle-language)
    (define-key map (kbd "g") #'xk-cph--render-panel)
    (define-key map (kbd "TAB") #'xk-cph-toggle-case)
    (define-key map (kbd "RET") #'xk-cph-toggle-case)
    (dotimes (i 9)
      (let ((idx i))
        (define-key map (kbd (number-to-string (1+ i)))
          (lambda () (interactive) (xk-cph-run-one idx)))))
    map))

(define-derived-mode xk-cph-mode special-mode "XK-CPH"
  "CPH 右侧测试面板模式。"
  (setq-local truncate-lines nil)
  (visual-line-mode 1)
  (when (fboundp 'display-line-numbers-mode) (display-line-numbers-mode -1)))

;;; 快捷键绑定与速查表集成

(global-set-key (kbd "C-c j") #'xk-cph-panel)

(defun xk-cph--bind-mode-keys (map)
  (define-key map (kbd "C-c C-p") #'xk-cph-run-all)
  (define-key map (kbd "C-c C-y") #'xk-cph-copy-submit))

(with-eval-after-load 'xk-contest-cpp-mode
  (xk-cph--bind-mode-keys xk-contest-cpp-mode-map))
(with-eval-after-load 'rust-mode
  (xk-cph--bind-mode-keys rust-mode-map))
(with-eval-after-load 'rust-ts-mode
  (xk-cph--bind-mode-keys rust-ts-mode-map))
(with-eval-after-load 'python
  (xk-cph--bind-mode-keys python-mode-map)
  (when (boundp 'python-ts-mode-map)
    (xk-cph--bind-mode-keys python-ts-mode-map)))

(dolist (b (buffer-list))
  (with-current-buffer b
    (when (and (derived-mode-p 'rust-mode 'rust-ts-mode) (current-local-map))
      (xk-cph--bind-mode-keys (current-local-map)))))

(with-eval-after-load 'xk-cheatsheet
  (dolist (entry '(("算法竞赛" "C-c C-p" xk-cph-run-all "CPH 一键跑全部测试样例并打开右侧面板（加 C-u 启用调试/溢出检查）")
                   ("算法竞赛" "C-c C-y" xk-cph-copy-submit "展开 templa 并复制最终提交代码到剪贴板")
                   ("算法竞赛" "C-c j" xk-cph-panel "打开/聚焦右侧 CPH 面板（a 新增 · e 编辑 · d 删除 · y 复制 · l 切换抓题语言）")))
    (add-to-list 'xk-cheatsheet-entries entry t)))

(unless noninteractive
  (xk-cph-start-server))

(provide 'xk-cph)
