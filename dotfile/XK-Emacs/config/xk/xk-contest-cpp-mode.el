;;; xk-contest-cpp-mode.el --- 算法竞赛 C++ -*- lexical-binding: t; -*-
(require 'cc-mode)
(require 'compile)
(require 'subr-x)
(require 'ansi-color)
(require 'face-remap)
(defgroup xk-contest-cpp nil "算法竞赛 C++。" :group 'languages)
(defcustom xk-contest-cpp-compiler (or (getenv "XK_CXX") (xk-tool "g++-15" "g++" "clang++") "g++")
  "编译器可执行文件；优先使用 XK_CXX 指定的编译器。" :type 'string)
(defcustom xk-contest-cpp-standard "c++23"
  "比赛使用的 C++ 标准，默认 C++23。" :type 'string)
(defcustom xk-contest-cpp-build-directory
  (expand-file-name "xk-contest-build/" user-emacs-directory)
  "编译产物目录，不在源码目录生成可执行文件。" :type 'directory)

(defcustom xk-contest-cpp-root (xk-cp-directory)
  "模板项目目录。" :type 'directory)

(defun xk-contest-cpp--setup-output ()
  "仅为竞赛输出 buffer 启用 ANSI 颜色，保留黄色 debug。"
  (setq-local ansi-color-for-comint-mode t)
  (setq-local comint-output-filter-functions
              (cons #'ansi-color-process-output
                    (remove #'ansi-color-process-output comint-output-filter-functions)))
  ;; 不切换 buffer 的只读状态；使用 Emacs 自带的编译输出着色器。
  (setq-local compilation-filter-hook
              (cons #'ansi-color-compilation-filter
                    (remove #'ansi-color-compilation-filter
                            (remove 'rc/colorize-compilation-buffer compilation-filter-hook))))
  (setq-local ansi-color-for-compilation-mode t))

(defun xk-contest-cpp--compile (command &optional comint)
  "在进程启动前配置当前竞赛输出窗口。"
  (let ((compilation-mode-hook (cons #'xk-contest-cpp--setup-output compilation-mode-hook))
        (comint-mode-hook (cons #'xk-contest-cpp--setup-output comint-mode-hook)))
    (compile command comint)))

(defun xk-contest-cpp--submit-file ()
  "返回展开文件路径；std.cpp 对应 submit.cpp，其他文件对应 NAME.submit.cpp。"
  (unless buffer-file-name (user-error "请先保存源文件"))
  (when (or (equal (file-name-nondirectory buffer-file-name) "submit.cpp")
            (string-suffix-p ".submit.cpp" buffer-file-name))
    (user-error "当前是提交产物，请回到原始源文件操作"))
  (let ((output (expand-file-name
                 (if (equal (file-name-nondirectory buffer-file-name) "std.cpp")
                     "submit.cpp"
                   (concat (file-name-base buffer-file-name) ".submit.cpp"))
                 (file-name-directory buffer-file-name))))
    (when (file-symlink-p output) (user-error "输出路径是符号链接：%s" output))
    (when (let ((buffer (get-file-buffer output)))
            (and buffer (buffer-modified-p buffer)))
      (user-error "提交文件存在未保存修改，请先处理：%s" output))
    output))

(defun xk-contest-cpp--expand-command ()
  "调用 CP 项目现有展开脚本，不改写源代码。"
  (let ((python (if (eq system-type 'windows-nt) (xk-tool "py" "python" "python3") (xk-tool "python3" "python")))
        (script (expand-file-name "scripts/expand_templates.py" xk-contest-cpp-root))
        (output (xk-contest-cpp--submit-file)))
    (unless python (user-error "未找到 Python 3，请检查 PATH"))
    (unless (file-readable-p script) (user-error "找不到展开脚本：%s" script))
    (mapconcat #'shell-quote-argument
               (list python script (expand-file-name buffer-file-name)
                     output (expand-file-name xk-contest-cpp-root)) " ")))

(defun xk-contest-cpp-expand ()
  "保存源文件并展开 templa 依赖，生成提交文件。"
  (interactive)
  (let ((command (xk-contest-cpp--expand-command)))
    (save-buffer)
    (xk-contest-cpp--compile command)))

(defun xk-contest-cpp-insert-header ()
  "从 templa 目录选择头文件，插入 include（重复引用不再插入）。"
  (interactive)
  (let* ((root (expand-file-name "templa/" xk-contest-cpp-root))
         (files (directory-files-recursively root "\\.\\(hpp\\|h\\)\\'"))
         (names (mapcar (lambda (f) (file-relative-name f root)) files))
         (name (completing-read "模板头文件：" names nil t))
         (line (format "#include \"templa/%s\"" name)))
    (save-excursion
      (goto-char (point-min))
      (unless (search-forward line nil t)
        (goto-char (point-min))
        (insert line "\n")))))

(defun xk-contest-cpp--command (debug)
  "保存当前源文件，返回 (编译命令 可执行文件)。"
  (unless (and buffer-file-name (not (file-remote-p buffer-file-name)))
    (user-error "请先将代码保存为本地 .cpp 文件"))
  (let ((compiler (executable-find xk-contest-cpp-compiler)))
    (unless compiler (user-error "找不到编译器：%s" xk-contest-cpp-compiler))
    (save-buffer)
    (let* ((source (file-truename buffer-file-name))
           (dir (expand-file-name (secure-hash 'sha256 source)
                                  xk-contest-cpp-build-directory))
           (output (expand-file-name (concat (if debug "main-debug" "main") (if (eq system-type 'windows-nt) ".exe" "")) dir))
           (flags (append (list (concat "-std=" xk-contest-cpp-standard)
                                "-Wall" "-Wextra" "-g" "-DDEBUG"
                                "-I" (expand-file-name xk-contest-cpp-root)
                                "-I" (expand-file-name "templa" xk-contest-cpp-root))
                          (if debug '("-O0" "-D_GLIBCXX_ASSERTIONS"
                                      "-D_GLIBCXX_DEBUG") '("-O2")))))
      (make-directory dir t)
      (list (mapconcat #'shell-quote-argument
                       (append (list compiler) flags (list source "-o" output)) " ")
            output))))

(defun xk-contest-cpp-compile (debug)
  "编译当前文件；加 C-u 使用运行时检查构建。"
  (interactive "P")
  (xk-contest-cpp--compile (car (xk-contest-cpp--command debug))))

(defun xk-contest-cpp-run (debug)
  "编译成功后展开模板，随后运行；在输出窗口输入测试数据。"
  (interactive "P")
  (let* ((default-directory (file-name-directory
                             (or buffer-file-name (user-error "请先保存文件"))))
         (expand-command (xk-contest-cpp--expand-command))
         (command (xk-contest-cpp--command debug)))
    (pop-to-buffer
     (xk-contest-cpp--compile (concat (car command) " && " expand-command " && "
                      (shell-quote-argument (cadr command))) t))))

(defun xk-contest-cpp-run-input (input debug)
  "编译成功后展开模板，再读取输入文件运行。C-u 启用检查。"
  (interactive (list (read-file-name "测试输入文件：" nil nil t "input.txt")
                     current-prefix-arg))
  (unless (file-regular-p input) (user-error "请选择普通输入文件"))
  (let* ((input (expand-file-name input))
         (default-directory (file-name-directory
                             (or buffer-file-name (user-error "请先保存文件"))))
         (expand-command (xk-contest-cpp--expand-command))
         (command (xk-contest-cpp--command debug)))
    (xk-contest-cpp--compile (concat (car command) " && " expand-command " && " (shell-quote-argument (cadr command))
                     " < " (shell-quote-argument input)))))

(defun xk-contest-cpp-template (multiple)
  "从 CP/std.cpp 插入最新模板；C-u 将 __multi__ 设置为 true。"
  (interactive "P")
  (unless (= (buffer-size) 0) (user-error "模板只能插入空文件"))
  (let ((template (expand-file-name "std.cpp" xk-contest-cpp-root)))
    (unless (file-readable-p template) (user-error "找不到模板：%s" template))
    (insert-file-contents template))
  (when multiple
    (save-excursion
      (goto-char (point-min))
      (when (re-search-forward "bool[ \t]+__multi__[ \t]*=[ \t]*false" nil t)
        (replace-match "bool __multi__ = true"))))
  (goto-char (point-min))
  (when (re-search-forward "void[ \t]+solve()[ \t]*{" nil t)
    (forward-line 1)
    (back-to-indentation)))

(defvar xk-contest-cpp-mode-map
  (let ((map (make-sparse-keymap)))
    (define-key map (kbd "C-c C-c") #'xk-contest-cpp-compile)
    (define-key map (kbd "C-c C-r") #'xk-contest-cpp-run)
    (define-key map (kbd "C-c C-i") #'xk-contest-cpp-run-input)
    (define-key map (kbd "C-c C-e") #'xk-contest-cpp-expand)
    (define-key map (kbd "C-c C-h") #'xk-contest-cpp-insert-header)
    (define-key map (kbd "C-c C-t") #'xk-contest-cpp-template)
    map))

;;;###autoload
(define-derived-mode xk-contest-cpp-mode c++-mode "ACM C++"
  "算法竞赛模式：C++ 语法缩进、模板、编译运行及 Eglot。"
  (c-set-style "java")
  (setq-local c-basic-offset 2)
  (setq-local tab-width 2)
  (setq-local indent-tabs-mode nil)
  (setq-local show-trailing-whitespace nil)
  (setq-local truncate-lines t)
  (electric-pair-local-mode 1)
  (display-line-numbers-mode 1)
  (when (fboundp 'whitespace-mode) (whitespace-mode -1)))

(with-eval-after-load 'eglot
  (add-to-list 'eglot-server-programs
               `((xk-contest-cpp-mode :language-id "cpp")
                 . ("clangd" "--background-index" "--clang-tidy"
                    :initializationOptions (:fallbackFlags
                    ,(vector "-std=c++23"
                             (concat "-I" (expand-file-name xk-contest-cpp-root))
                             (concat "-I" (expand-file-name "templa" xk-contest-cpp-root))))))))
;; 现有 c++-mode-hook 会自动调用 xk/eglot-ensure-if-installed。
;;;###autoload
(add-to-list 'auto-mode-alist '("\\.cpp\\'" . xk-contest-cpp-mode))

 
(defconst xk-contest-cpp-format-style "{BasedOnStyle: LLVM, IndentWidth: 2, TabWidth: 2, UseTab: Never, BreakBeforeBraces: Attach, SpaceBeforeParens: Never, ColumnLimit: 0, NamespaceIndentation: None, AllowShortFunctionsOnASingleLine: All, AllowShortIfStatementsOnASingleLine: WithoutElse, AllowShortLoopsOnASingleLine: true, SortIncludes: Never, ReflowComments: false, PointerAlignment: Left, ReferenceAlignment: Left, DerivePointerAlignment: false, ForEachMacros: [rep, rrep, REP, RREP, each]}")
(defun xk-acm-space-increments ()
  "给普通 C++ 表达式中的自增运算符留出空格。"
  (save-excursion
    (goto-char (point-min))
    (while (search-forward "++" nil t)
      (let ((start (- (point) 2)))
        (unless (or (save-excursion (nth 8 (syntax-ppss start)))
                    (save-excursion (goto-char start) (c-beginning-of-macro))
                    (save-excursion
                      (goto-char start)
                      (skip-chars-backward " \t")
                      (looking-back "\\_<operator" (line-beginning-position))))
          ;; clang-format 已经区分前缀和后缀；只在操作数紧贴的一侧加空格。
          (cond
           ((memq (char-syntax (or (char-before start) ?\s)) '(?w ?_ ?\)))
            (save-excursion (goto-char start) (insert " ")))
           ((memq (char-syntax (or (char-after) ?\s)) '(?w ?_ ?\())
            (insert " "))))))))

(defun xk-contest-cpp-format ()
  "按竞赛码风格式化当前 buffer，失败时保留原文。"
  (interactive)
  (unless (executable-find "clang-format") (user-error "未找到 clang-format"))
  (let ((output (generate-new-buffer " *ACM format*")))
    (unwind-protect
        (let ((status (call-process-region
                       (point-min) (point-max) "clang-format" nil output nil
                       (concat "--style=" xk-contest-cpp-format-style)
                       (concat "--assume-filename=" (or buffer-file-name "solution.cpp")))))
          (unless (eq status 0) (user-error "格式化失败：%s" (with-current-buffer output (buffer-string))))
          (atomic-change-group
            (replace-buffer-contents output)
            (xk-acm-space-increments)))
      (kill-buffer output))))
;; 对 ACM mode 重映射原 LSP 格式化命令，使用同一 clang-format 引擎的固定码风。
(define-key xk-contest-cpp-mode-map [remap eglot-format-buffer] #'xk-contest-cpp-format)
(with-eval-after-load 'xk-cheatsheet
  (add-to-list 'xk-cheatsheet-entries
               '("算法竞赛" "C-c l f" xk-contest-cpp-format "按竞赛码风格式化：for(...) {、两空格缩进") t))

;;; ACM C++ 常量与括号高亮
(defface xk-acm-literal '((t (:foreground "#AE81FF" :slant italic)))
  "布尔值和空指针常量。" :group 'xk-contest-cpp)
(defface xk-acm-number '((t (:foreground "#AE81FF")))
  "数字字面量。" :group 'xk-contest-cpp)
(defface xk-acm-type '((t (:foreground "#5FE1A8")))
  "常用竞赛类型别名。" :group 'xk-contest-cpp)
(defface xk-acm-round '((t (:foreground "#F8F8F2" :background "#61502B" :weight bold)))
  "当前圆括号对。" :group 'xk-contest-cpp)
(defface xk-acm-square '((t (:foreground "#F8F8F2" :background "#245356" :weight bold)))
  "当前方括号对。" :group 'xk-contest-cpp)
(defface xk-acm-curly '((t (:foreground "#F8F8F2" :background "#533E60" :weight bold)))
  "当前花括号对。" :group 'xk-contest-cpp)

(defun xk-acm--match-code (regexp limit)
  "仅匹配代码，跳过字符串与注释。"
  (catch 'found
    (while (re-search-forward regexp limit t)
      (let ((start (match-beginning 0)) (data (match-data)))
        (unless (save-excursion (nth 8 (syntax-ppss start)))
          (set-match-data data)
          (throw 'found t))))))
(defun xk-acm--literal-matcher (limit)
  (xk-acm--match-code "\\_<\\(true\\|false\\|nullptr\\)\\_>" limit))
(defun xk-acm--number-matcher (limit)
  (xk-acm--match-code "\\_<[0-9][[:alnum:]_'.]*\\_>" limit))
(defvar-local xk-acm--bracket-overlays nil)
(defun xk-acm--clear-brackets ()
  (mapc #'delete-overlay xk-acm--bracket-overlays)
  (setq xk-acm--bracket-overlays nil))
(defun xk-acm--highlight-brackets ()
  "每种括号只显示包含光标的最内一对，忽略注释和字符串。"
  (xk-acm--clear-brackets)
  (when (derived-mode-p 'xk-contest-cpp-mode)
    (save-excursion
      (let* ((position (point))
             (state (syntax-ppss position))
             (starts (reverse (copy-sequence (nth 9 state))))
             (seen nil))
        ;; 光标恰在左括号上时，也高亮它本身。
        (when (and (not (nth 8 state)) (memq (char-after) '(?\( ?\[ ?\{)))
          (push position starts))
        (dolist (start starts)
          (let* ((char (char-after start))
                 (face (cdr (assq char '((?\( . xk-acm-round)
                                         (?\[ . xk-acm-square)
                                         (?\{ . xk-acm-curly))))))
            (when (and face (not (memq char seen)))
              (push char seen)
              (let ((end (condition-case nil (scan-sexps start 1) (scan-error nil))))
                (when (and end (>= end position))
                  (dolist (pos (list start (1- end)))
                    (let ((overlay (make-overlay pos (1+ pos))))
                      (overlay-put overlay 'face face)
                      (overlay-put overlay 'priority 200)
                      (push overlay xk-acm--bracket-overlays))))))))))))
(defun xk-acm-highlight-setup ()
  (font-lock-add-keywords nil '((xk-acm--literal-matcher (0 'xk-acm-literal t))
                               (xk-acm--number-matcher (0 'xk-acm-number t))
                               (xk-acm--type-matcher (0 'xk-acm-type t))) 'append)
  (show-paren-local-mode -1)
  (add-hook 'post-command-hook #'xk-acm--highlight-brackets nil t)
  (add-hook 'after-change-functions #'xk-acm--brackets-after-change nil t)
  (add-hook 'change-major-mode-hook #'xk-acm--clear-brackets nil t)
  (add-hook 'kill-buffer-hook #'xk-acm--clear-brackets nil t)
  (font-lock-flush))
(defun xk-acm--brackets-after-change (&rest _)
  (xk-acm--highlight-brackets))
(add-hook 'xk-contest-cpp-mode-hook #'xk-acm-highlight-setup)


;;; templa 类型索引（扫描 using / typedef / class / struct / enum）。
(defconst xk-acm--templa-template-types '("AR" "DynamicMatrix" "DynamicModInt" "P" "SparseTableGcd" "SparseTableMax" "SparseTableMin" "StaticMatrix" "StaticModInt" "V" "Wide" "a" "pq" "v" "vi" "vii" "viii"))
(defconst xk-acm--templa-type-regexp (regexp-opt '("bool" "char" "char8_t" "char16_t" "char32_t" "wchar_t" "short" "int" "long" "signed" "unsigned" "float" "double" "void" "auto" "decltype" "__int128" "__int128_t" "__uint128_t" "int8_t" "int16_t" "int32_t" "uint8_t" "uint16_t" "uint32_t" "ptrdiff_t" "intptr_t" "uintptr_t" "AR" "AhoCorasick" "BIT" "Base" "BasicModInt" "Beats" "BiconnectedComponents" "BoundedKnapsackItem" "CIter" "CView" "Cell" "Comb" "Combinatorics" "ConstReference" "DiameterResult" "Dinic" "DualSegmentTree" "DynamicMatrix" "DynamicModInt" "E" "Edge" "Elem" "FF" "FPoint" "FastSet" "FenwickTree" "Fixed" "FormalPowerSeries" "HLDecomposition" "HasEquality" "I" "IPoint" "Iter" "Key" "KnapsackItem" "LazySegmentTree" "Line" "LinearBasis" "LinearSieve" "Location" "LowLink" "MCF" "MSTEdge" "MSTResult" "Matrix" "MaxSegmentTree" "ModInt1000000007" "ModInt998244353" "Modint" "Node" "P" "PAM" "PartiallyPersistentUnionFind" "Permutation" "Point" "PolarLess" "Poly" "Polygon" "R" "RAQ" "RAQRSQ" "RAQRmQ" "RMQ" "RSQ" "RUQ" "RUQRSQ" "RUQRmQ" "RangeBIT" "RangeSet" "RchmQ" "Real" "Ref" "Reference" "RerootingDP" "ResultElem" "RmQ" "RollbackKnapsack" "RollingHash" "Runtime" "SAM" "SCC" "SWAG" "Seg" "Segment" "SegmentTree" "SegmentTree1D" "SegmentTree2D" "SegmentTreeBeats" "Segtree" "Self" "SparseTable" "SparseTableGcd" "SparseTableGcdOp" "SparseTableMax" "SparseTableMaxOp" "SparseTableMin" "SparseTableMinOp" "StaticMatrix" "StaticModInt" "SuffixArrayLCP" "T" "TreeInfo" "Trie" "TwoSAT" "U" "UnWeightedEdge" "UnWeightedGraph" "UnionFind" "UnionFindMonoid" "UnionFindWithPotential" "V" "View" "WeightedEdge" "WeightedGraph" "Wide" "a" "allocator_type" "barrett" "const_pointer" "const_reference" "difference_type" "dynamic_modint" "edge" "edges" "factorial" "fast_graph" "i128" "int64_t" "is_input_streamable" "is_iterable" "is_pair" "is_tuple_like" "iterator" "key_type" "ld" "ll" "mint" "mm" "node" "node_ptr" "pdd" "pii" "pll" "pointer" "pq" "reference" "reverse_iterator" "seq_view" "set" "set_ptr" "size_t" "size_type" "static_modint" "traits" "u128" "u64" "uint64_t" "ull" "v" "value_type" "vec" "vi" "vii" "viii") 'symbols))
(defun xk-acm--type-matcher (limit)
  "匹配 templa 类型名；模板别名须后接 <，单字母别名须处在类型上下文。"
  (catch 'matched
    (while (xk-acm--match-code xk-acm--templa-type-regexp limit)
      (let* ((data (match-data))
             (name (match-string-no-properties 0))
             (end (match-end 0))
             (valid
              (save-excursion
                (goto-char end)
                (cond
                 ((member name xk-acm--templa-template-types)
                  (looking-at "[ \t\n]*<"))
                 ((= (length name) 1)
                  (looking-at "\\(?:[ \t\n]*[<:*&]\\|[ \t\n]+[[:alpha:]_]\\)"))
                 (t t)))))
        (when valid
          (set-match-data data)
          (throw 'matched t))))))

;;; 保存时使用固定竞赛码风，避免 Eglot 默认风格重新插入控制语句空格。
(defun xk-acm--route-eglot-format (original &rest args)
  "ACM buffer 中即使直接调用 Eglot 格式化，也使用竞赛风格。"
  (if (derived-mode-p 'xk-contest-cpp-mode)
      (xk-contest-cpp-format)
    (apply original args)))
(with-eval-after-load 'eglot
  (unless (advice-member-p #'xk-acm--route-eglot-format 'eglot-format-buffer)
    (advice-add 'eglot-format-buffer :around #'xk-acm--route-eglot-format)))
(defun xk-acm-save-format-setup ()
  "为当前 ACM buffer 启用保存格式化。"
  (setq-local eglot-ignored-server-capabilities
              (cons :documentOnTypeFormattingProvider
                    (remq :documentOnTypeFormattingProvider
                          eglot-ignored-server-capabilities)))
  (when (executable-find "clang-format")
    (add-hook 'before-save-hook #'xk-contest-cpp-format 90 t)))
(add-hook 'xk-contest-cpp-mode-hook #'xk-acm-save-format-setup)

(provide 'xk-contest-cpp-mode)
