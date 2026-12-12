# minishell

![Language](https://img.shields.io/badge/language-C-blue)
![School](https://img.shields.io/badge/1337-42%20Network-black)

A small UNIX shell modelled on **bash**, written in C. It was a two-person project.

## Features

- Interactive prompt with **command history** (GNU Readline)
- Runs programs found through `PATH`, or given by a relative or absolute path
- **Pipes**: `cmd1 | cmd2 | cmd3`
- **Redirections**: `<`, `>`, `>>`, and **heredoc** `<<` (with its own signal handling)
- **Quotes**: single quotes stop all expansion; double quotes still expand `$`
- **Environment variables**: `$VAR`, and `$?` for the last exit status
- **Signals** behave like bash: `Ctrl-C` shows a new prompt, `Ctrl-D` exits, `Ctrl-\` is ignored
- **Built-in commands**: `echo` (with `-n`), `cd`, `pwd`, `export`, `unset`, `env`, `exit`

## Build & run

Requires the GNU Readline development package:

```bash
sudo apt install libreadline-dev   # Debian/Ubuntu
make
./minishell
```

```console
minishell$ export NAME=world
minishell$ echo "hello $NAME" | tr a-z A-Z > out.txt
minishell$ cat << EOF | wc -l
> line one
> line two
> EOF
2
minishell$ echo $?
0
```

## Architecture

```
input ─▶ tokenizer ─▶ parser ─▶ expander ─▶ executor
          (words,      (commands,  ($VAR, $?,   (builtins, fork/execve,
           operators)   redirects)  quotes)      pipes, redirections)
```

| Directory | Responsibility |
| --- | --- |
| `parser/` | tokenizer, syntax checks, variable and quote expansion, heredocs, signals |
| `execution/` | built-ins, `PATH` lookup, pipelines, redirections, environment copy |
| `helper_gc/` | allocation helpers that register every block with a small garbage collector (`parser/gc.c`), so everything is freed in one place |
| `libft/` | my own C standard library |

## Authors

- **Zakaria Akr** ([@snoopyzak](https://github.com/snoopyzak))
- **acben-ka**

## What I learned

- How a shell actually works: `fork`, `execve`, `waitpid`, `pipe`, `dup2`
- Writing a tokenizer and parser for a real grammar with quoting rules
- Process groups, signal handling and file-descriptor hygiene (no leaked fds across `fork`)
