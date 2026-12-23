#!/bin/sh
# Run from the repository root. No files are created in the source tree.
set -eu
scratch=$(mktemp -d)
trap 'rm -rf "$scratch"' EXIT
shell_bin="$scratch/hsh"
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o "$shell_bin"
check_case()
{
    label=$1
    code=0
    printf '%b' "$2" | "$shell_bin" >"$scratch/out" 2>"$scratch/err" || code=$?
    printf '%b' "$3" >"$scratch/want"
    printf '%b' "$4" >"$scratch/diag"
    if [ "$code" -ne "$5" ] || ! diff -u "$scratch/want" "$scratch/out" ||
       ! diff -u "$scratch/diag" "$scratch/err"
    then
        printf 'FAIL %s (status %s, expected %s)\n' "$label" "$code" "$5" >&2
        exit 1
    fi
    printf 'PASS %s\n' "$label"
}
check_case 'empty input' '' '' '' 0
check_case 'blank lines' '\n \t \n' '' '' 0
check_case 'two commands' '/bin/echo\n/bin/echo\n' '\n\n' '' 0
check_case 'exit status' '/usr/bin/false\n' '' '' 1
check_case 'unknown command' 'qwerty\n' '' "$shell_bin: 1: qwerty: not found\n" 127
check_case 'recovery' '/bin/echo\n/no/such/hsh-command\n/bin/echo\n' '\n\n' "$shell_bin: 2: /no/such/hsh-command: not found\n" 0
if [ "${1:-3}" = 3 ]
then
    check_case 'arguments' '  /bin/echo  hello\tworld   \n' 'hello world\n' '' 0
    check_case 'no final newline' '/bin/echo last' 'last\n' '' 0
fi
