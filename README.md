
# Simple Shell

## Description

Simple Shell is a UNIX command-line interpreter written in C as part of the Holberton School curriculum.

The project focuses on understanding how a UNIX shell works, including reading user input, creating processes, executing commands, and managing memory.

## Requirements

- Ubuntu 20.04 LTS
- GCC compiler
- Betty coding style
- No memory leaks

## Compilation

Compile the project using:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Start the shell in interactive mode:

```bash
./hsh
```

Example:

```text
($) /bin/ls
($) exit
```

Run the shell in non-interactive mode:

```bash
echo "/bin/ls" | ./hsh
```

## Project Goals

The shell is developed incrementally to support:

- Reading commands from standard input
- Executing programs using fork and execve
- Waiting for child processes
- Handling end-of-file (EOF)
- Managing errors and memory

## Authors

See the AUTHORS file for contributors.

