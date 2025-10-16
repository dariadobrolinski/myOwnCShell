## 🧩 Step-by-Step Plan

### **Step 0 — Environment Setup**
**Concepts:** Compilation, linking, POSIX vs ISO C, REPL loop idea.  
**Headers:** `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<errno.h>`  
**Compiler:** `clang` (recommended), but `gcc` also works.  
**Goal:** Create `main()` that loops until EOF, reading and printing user input.

✅ *Self-test:* You can type input, it echoes back, and Ctrl-D exits cleanly.

---

### **Step 1 — Displaying a Prompt**
**Concepts:** Terminal I/O, environment variables, current directory.  
**Headers:** `<unistd.h>`, `<pwd.h>`, `<limits.h>`  
**Goal:** Print prompt like `daria@umb:~/code$ `.  
Use `getcwd()` and `getenv("USER")`.

✅ *Self-test:* Prompt updates if you `cd` manually in a separate terminal.

---

### **Step 2 — Reading Input**
**Concepts:** `getline()` vs `fgets()`, buffer allocation, EOF handling.  
**Goal:** Read full command lines (ignore empty input).  
Optional: integrate `readline` for better UX.

✅ *Self-test:* Multi-word input prints correctly. Ctrl-D quits.

---

### **Step 3 — Tokenizing Input**
**Concepts:** Lexing, strings, delimiters, simple state machine.  
**Headers:** `<ctype.h>`, `<string.h>`  
**Goal:** Split input into tokens (words, operators `|`, `<`, `>`, `>>`, `&`).  
Ignore quoting for now.

✅ *Self-test:*  
`echo hi > file &` → tokens: `["echo","hi",">","file","&"]`

---

### **Step 4 — Executing Simple Commands**
**Concepts:** `fork()`, `execvp()`, `waitpid()`, processes, exit status.  
**Headers:** `<unistd.h>`, `<sys/wait.h>`, `<sys/types.h>`  
**Goal:** Execute commands like `ls`, `pwd`, `echo`.  
Parent waits for child; print errors if exec fails.

✅ *Self-test:*  
`ls` prints files; invalid command gives error.

---

### **Step 5 — Implementing Built-ins**
**Concepts:** Process memory space, environment, parent vs child.  
**Headers:** `<unistd.h>`, `<stdlib.h>`, `<pwd.h>`  
**Goal:** Add built-ins that must run in the shell process:
- `cd`
- `exit`
- optional: `pwd`

✅ *Self-test:*  
`cd /` changes directory in shell; `exit` terminates shell.

---

### **Step 6 — Input/Output Redirection**
**Concepts:** File descriptors, `open()`, `dup2()`, `close()`.  
**Headers:** `<fcntl.h>`, `<sys/stat.h>`  
**Goal:** Redirect stdin/stdout:
- `< file` → read from file  
- `> file` → overwrite  
- `>> file` → append  

✅ *Self-test:*  
`echo hi > out.txt` creates file with “hi”.

---

### **Step 7 — Pipelines**
**Concepts:** `pipe()`, multiple forks, connecting FDs.  
**Goal:** Support `cmd1 | cmd2 | cmd3`.  
Each process reads from previous pipe, writes to next.  
Parent closes unused pipe ends.

✅ *Self-test:*  
`echo "a\nb" | grep a` → prints “a”.

---

### **Step 8 — Background Tasks (`&`)**
**Concepts:** Process reaping, `SIGCHLD`, non-blocking waits.  
**Headers:** `<signal.h>`  
**Goal:** Run commands in background, don’t block main loop.  
Install a `SIGCHLD` handler that calls `waitpid(-1, ..., WNOHANG)`.

✅ *Self-test:*  
`sleep 3 &` returns prompt immediately, and shell cleans up later.

---

### **Step 9 — Ctrl-C Handling**
**Concepts:** Signals, process groups, terminal control.  
**Goal:** Make Ctrl-C kill foreground job, not the shell.  
Use `sigaction()` to ignore SIGINT in shell, restore defaults for children.

✅ *Self-test:*  
Run `yes`; Ctrl-C stops it, not your shell.

---

### **Step 10 — PATH & Environment**
**Concepts:** `execvp()` search path, `getenv()`, `setenv()`.  
**Goal:** Respect `$PATH`. Add optional built-ins:
- `setenv`
- `unsetenv`
- `echo $VAR` (basic env expansion)

✅ *Self-test:*  
`setenv TEST hello`, then `echo $TEST` → prints “hello”.

---

### **Step 11 — Error Handling & Edge Cases**
**Concepts:** errno, return codes, defensive programming.  
**Goal:** Handle:
- Invalid redirections
- Missing files
- Syntax like `|` with no command
- Unrecognized built-ins

✅ *Self-test:*  
Invalid commands print clean messages, not crashes.

---

### **Step 12 — (Optional) Quoting & Escaping**
**Concepts:** Lexer state machines, quoted strings, escapes.  
**Goal:** Support `"..."`, `'...'`, and `\` escapes in tokens.

✅ *Self-test:*  
`echo "hello world"` passes single argument.

---

### **Step 13 — (Optional) Job Control**
**Concepts:** `setpgid`, `tcsetpgrp`, foreground/background job groups.  
**Goal:** Implement `fg`, `jobs`, and bring jobs to foreground.

✅ *Self-test:*  
`sleep 5 &` shows in `jobs`, `fg %1` brings it back.

---

### **Step 14 — Testing & Debugging**
**Concepts:** Automation, sanitizers, static analysis.  
**Tools:**  
- `clang` + `-fsanitize=address,undefined`  
- `valgrind` or `lldb`  
- End-to-end tests via `run.sh`

✅ *Self-test:*  
All example commands behave like in Bash.

---

## 🧱 Headers Summary

| Category | Headers |
|-----------|----------|
| Core C | `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<errno.h>`, `<ctype.h>` |
| Processes | `<unistd.h>`, `<sys/types.h>`, `<sys/wait.h>` |
| Files & FDs | `<fcntl.h>`, `<sys/stat.h>` |
| Signals | `<signal.h>` |
| Env & User | `<pwd.h>`, `<limits.h>` |
| Optional | `<readline/readline.h>`, `<readline/history.h>` |

---

## 🧰 Tools & Build

### Compiler options
| Mode | Flags |
|------|--------|
| Debug | `clang -std=c17 -Wall -Wextra -Werror -g` |
| Sanitizers | add `-fsanitize=address,undefined -fno-omit-frame-pointer` |
| Release | `-O2` |

### Optional dependencies
- **GNU Readline:** for interactive editing (`brew install readline` on macOS)
- **Valgrind / ASan:** detect leaks and invalid memory
- **clang-format:** consistent style

---

## ✅ Final Milestones

1. Prompt + input loop  
2. Tokenizer  
3. Simple exec  
4. Built-ins  
5. Redirection  
6. Pipelines  
7. Background processes  
8. Signals / Ctrl-C  
9. PATH + env  
10. (Optional) Quotes & jobs

Once you can run:
mysh> echo hi | grep h > out.txt

### File layout
mysh/
├─ src/
│  ├─ main.c               # entry & REPL loop
│  ├─ parse.c              # tokenizer/lexer, AST for pipelines/redirs
│  ├─ exec.c               # fork/execvp, redirs, pipes
│  ├─ builtins.c           # cd, exit, pwd, etc.
│  ├─ jobs.c               # background (&), SIGCHLD reaping
│  ├─ signals.c            # Ctrl-C behavior, handlers
│  └─ util.c               # string/vec helpers, error printing
├─ include/
│  ├─ parse.h
│  ├─ exec.h
│  ├─ builtins.h
│  ├─ jobs.h
│  ├─ signals.h
│  └─ util.h
├─ tests/
│  ├─ e2e/                 # end-to-end scripts (golden outputs)
│  └─ unit/                # parser/tokenizer tests (optional)
├─ tools/
│  ├─ run.sh               # convenience wrappers for e2e tests
│  ├─ memcheck.sh          # runs with ASan/UBSan or valgrind (linux)
│  └─ fmt.sh               # clang-format
├─ build/                  # out-of-source build dir (generated)
└─  .gitignore
