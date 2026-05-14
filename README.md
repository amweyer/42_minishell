# minishell ✅ 125/100

> A minimal Bash-like shell written in C — pipes, redirections, signals, and a full lexer/parser built from scratch.

---

## What it does

`minishell` is a functional Unix shell that reproduces core Bash behavior: prompt, command history, pipes, redirections, environment variables, signal handling, and 7 built-in commands.

```bash
$ ./minishell
minishell$ ls -la | grep .c | wc -l
minishell$ cat << EOF > out.txt
minishell$ export PATH=/usr/bin:$PATH
minishell$ echo $?
```

## Features

**Parsing & lexing**
- Tokenizer handles single quotes `'` (no expansion), double quotes `"` (`$` expanded), and unquoted tokens
- Input parsed into an **Abstract Syntax Tree (AST)** — each node represents a command, pipe, or redirection — enabling correct operator precedence and clean recursive execution

**Execution**
- Commands resolved via `PATH` or absolute/relative path using `execve`
- Pipes chained with `fork` + `dup2`, each stage running in a child process
- Redirections: `<`, `>`, `>>`, `<<` (here_doc)
- Environment variable expansion (`$VAR`, `$?`)

**Built-in commands** (executed in the parent process, no fork)

| Command | Description |
|---------|-------------|
| `echo [-n]` | Print to stdout |
| `cd` | Change directory |
| `pwd` | Print working directory |
| `export` | Set environment variables |
| `unset` | Remove environment variables |
| `env` | Print environment |
| `exit` | Exit the shell |

**Signal handling**
- `ctrl-C` → new prompt (SIGINT caught, clears current line)
- `ctrl-D` → exits shell (EOF on readline)
- `ctrl-\` → ignored (SIGQUIT)
- One global variable used exclusively to store the signal number — no data structures in global scope

**Bonus**
- `&&` and `||` with parenthesis for priority grouping
- Wildcards `*` expansion in the current working directory

## Architecture — Binary AST

The core design choice is a **binary Abstract Syntax Tree** built during parsing:

```
         PIPE
        /    \
      CMD    CMD
    [ls -l] [wc -l]

       REDIR(>>)
       /        \
    CMD        "file"
  [echo hi]
```

Each node is either a command leaf (argv + redirections) or an operator node (`|`, `&&`, `||`, subshell). Execution walks the tree recursively — pipes and logical operators are handled at the node level, not in a flat loop. This makes precedence correct by construction and the code significantly easier to extend and debug compared to a linear command list approach.

## Compilation

```bash
make
make clean
make fclean
make re
```

## What I learned

- **Lexing and parsing**: building a tokenizer and recursive descent parser for a real grammar
- **AST design**: how tree structure encodes operator precedence without extra logic at execution time
- **Unix process model**: `fork`, `execve`, `waitpid`, pipe chaining across N commands
- **Signal handling**: `sigaction` vs `signal`, reentrancy constraints, why only a single global int is safe in a signal handler
- **fd lifecycle**: tracking and closing every file descriptor across forks to avoid leaks and hangs

## Resources

- [Bash reference manual](https://www.gnu.org/software/bash/manual/bash.html)
- [Writing a Unix Shell — series by Musing Studio](https://indradhanush.github.io/blog/writing-a-unix-shell-part-1/)
- [execve(2) — Linux man page](https://man7.org/linux/man-pages/man2/execve.2.html)
- [sigaction(2) — Linux man page](https://man7.org/linux/man-pages/man2/sigaction.2.html)
