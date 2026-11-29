# C-fun

A playground of small, single-file C23 programs. Drop in a `.c` file with its
own `main` — `cfun.sh` builds it with `-std=c23 -Wall -Wextra -Wpedantic`
(override the compiler with `CC=...` if needed).

```sh
./cfun.sh run program.c  # build and run
./cfun.sh program.c      # build only -> build/program
```

Need a library? Put its `pkg-config` name on the first line, e.g.
`// cfun: raylib`. Separate multiple names with spaces. For Raylib on macOS:
`brew install pkgconf raylib`.

## Programs

- [`fizzbuzz.c`](fizzbuzz.c) — as fast a FizzBuzz as I can write (64 KB buffered `write`s, ASCII digit counter, 15-step cycle)
