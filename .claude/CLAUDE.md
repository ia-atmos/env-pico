# CLAUDE.md

- The repository root is the Atmos binding; the C library lives in `c/`.
- In `c/valgrind.supp`, last clause `sdl-init`, line `src:pico.c:N`.
    - `src:pico.c:N` points to file `c/src/pico.c` at line `N`
    - `N` is the line in `pico_open` that calls `SDL_Init`
    - **update `N` whenever `c/src/pico.c` changes**

## Build & Run

### C Programs

Compile and run a C program (from `c/`):

```bash
cd c/
./pico-sdl path/to/program.c
```

Manual compilation:

```bash
gcc /path/to/program.c -I c/src -L c/src -lpico-sdl \
    -lm -lSDL2 -lSDL2_ttf -lSDL2_image -lSDL2_mixer -lSDL2_gfx
```

### Atmos Programs

The binding is `env.atm`, with `env.cfg` (what its build needs); the root is
the environment of a program. The compiler is https://github.com/ia-atmos/lang.

```bash
cd dir/of/program && /path/to/lang/atmos --env=/path/to/env-pico/ program.atm
cd exs/rocks && /path/to/lang/atmos main        # reads main.cfg
cd exs/birds && /path/to/lang/atmos --cfg=birds.cfg birds-11
```

No Makefile and no dedicated compiler: the C of `c/src` is compiled with the
program (once, kept in `build/`). There is no `include` in Atmos: a program's
own files are modules (`val m = import "m.atm"`).

Before writing Atmos, read the idioms that came out of the author's reviews:
`.claude/plans/IDIOMS.md` of https://github.com/ia-atmos/lang (author,
2026-11-26). A general rule that comes out of a review here goes to the
session `atmos`, with a before and an after.

## Tests

### Running

```bash
cd c/ && make tests                     # C library
ATMOS=/path/to/lang tst/run.sh [name]   # Atmos binding (tst/*.atm)
```

### Visual Regression

Visual tests use `check.h` to compare rendered output against expected images.

```bash
cd c/
make int  T=<app>   # inspect
make gen  T=<app>   # generate asr/
make test T=<app>   # check
```

## Reports

- At each big step (a milestone, a feature that changes what is on screen),
  show the author a few screenshots in the report (author, 2026-11-26).
- For each group of changes, show one pair of short Atmos excerpts from that
  work, with file and line: one idiomatic, one bad (awkward, verbose, a
  workaround) (author, 2026-11-26).
    - Number each excerpt with the session's own `#N` sequence and list it
      in the index of `.claude/plans/TODO.md`.
    - For each bad one, say why: what makes it awkward, and what is missing
      or would make it better (the language, the environment, or the port).

## Replies to the author (the author, 2026-12-10, atmos#206)

- Much shorter replies and progress messages: the outcome first, in a
  few lines; no recap of what he already knows.
- What is pending on him goes in **bold**, so it stands out: a question,
  a decision, an approval.
- Tables only for facts that are a list; no long explanations unless he
  asks ("explique").
- Reply in Portuguese; documents, commits and code in English.
