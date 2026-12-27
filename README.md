# unix-tools

Small re-implementations of classic Unix utilities in C, written while studying
*The Linux Programming Interface* (Michael Kerrisk).

## tees — a minimal `tee`

Reads standard input and writes it to standard output and to a file.

```
tees [-a] file
```

`-a` appends to the file instead of overwriting it.

```
$ echo "hello" | ./tees out.txt
hello
$ cat out.txt
hello
```

## cp — a minimal `cp`

Copies one file to another.

```
mycp [-a] src dst
```

`-a` appends `src` to the end of `dst` instead of overwriting it
(in the real `cp`, `-a` means archive mode).

```
$ ./mycp /etc/passwd copy.txt
$ cmp /etc/passwd copy.txt && echo "identical"
identical
```

## Build

```
gcc -Wall -Wextra -o tees tees.c
gcc -Wall -Wextra -o mycp mycp.c
```

## Notes

`mycp` uses a `write_all()` helper: `write()` may write fewer bytes than
requested, so the helper keeps writing from the current position in the buffer
until every byte is written.

## TODO

- [ ] `tees`: several output files
- [ ] `tees`: use `write_all()`
