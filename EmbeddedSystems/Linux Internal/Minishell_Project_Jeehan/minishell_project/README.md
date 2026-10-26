# Minishell - Linux Internals Project

This project keeps the supplied Emertxe Minishell skeleton/function names and adds the required execution, status, signal, background/job-control and pipe handling.

## Build

```bash
make
```

Run:

```bash
./msh
```

Clean:

```bash
make clean
make fclean
```

## Supported commands/features

- Prompt: `msh>` style prompt
- `PS1=NEW_PROMPT`
- `exit`
- `cd [directory]`
- `pwd`
- `echo $?`
- `echo $$`
- `echo $SHELL`
- External commands listed in `external_commands.txt`
- Arguments such as `ls -l` and `ls -a`
- Foreground execution with `fork`, `execvp`, `waitpid`
- Ctrl-C / Ctrl-Z handling for foreground jobs
- Background execution using `&`
- `jobs`, `fg`, `bg`
- Pipes such as `ls | ls` and other commands that are present in `external_commands.txt`

## Important

The supplied reference `external_commands.txt` contains:

```text
bash
ls
-l
pwd
ps
mkdir
-a
```

`-l` and `-a` are options, not commands; they are nevertheless retained in the file to match the supplied skeleton/reference exactly.

If your Emertxe skeleton contains a larger `external_commands.txt`, replace this file with that exact list.
