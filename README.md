# Simple Shell

`hsh` reads one command per line, executes external programs and waits
for each program to finish. This repository is developed in stages.

## Build

From the repository root on Ubuntu 20.04, run the following command
once the C sources are present.

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Interactive use

Run `./hsh`, type a command at the prompt, then press Enter.
Press Ctrl+D on an empty line to end input.

```text
($) /bin/pwd
($) /bin/ls -l /tmp
```

The second example requires argument parsing (version 0.2 or later).

## Non-interactive use

```sh
printf '/bin/pwd\n/bin/ls\n' | ./hsh
```

The shell reads commands from standard input without printing a prompt
in this mode. Diagnostics go to standard error.

## Development stages

| Version | Feature |
| --- | --- |
| 0.1 | Run one program by path and handle end of input |
| 0.2 | Split commands into whitespace-separated arguments |
| 0.3 | Search PATH for executable programs |
| 0.4 | Handle the exit built-in |
| 1.0 | Print the environment with the env built-in |

## Contributors

Ghala Alamro and Jude Bin Ghadeer
