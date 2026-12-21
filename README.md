# pico

<img src="c/res/logo.png" width="200" align="right">

[![Tests][badge]][tests]

[badge]: https://github.com/ia-atmos/env-pico/actions/workflows/tests.yml/badge.svg
[tests]: https://github.com/ia-atmos/env-pico/actions/workflows/tests.yml

A 2D graphics library for [Atmos][atmos], built on [pico-sdl](c/).

- [`env.atm`](env.atm): the Atmos binding and environment (its header
  documents the API), with [`env.cfg`](env.cfg), what its build needs.
- [`doc/guide.md`](doc/guide.md): a tutorial;
  [`doc/api.md`](doc/api.md): the reference.
- [`tst/`](tst/): tests of the binding (`ATMOS=/path/to/lang tst/run.sh`).
- [`c/`](c/): the C library (`pico-sdl`), with its tests and documentation.
- Games:
    - [`exs/birds/`](exs/birds/): a tutorial in 11 steps
    - [`exs/rocks/`](exs/rocks/): a spaceship shooter for 2 players
    - [`exs/storm/`](exs/storm/): a port of `ceu-sdl-storm`

[atmos]: https://github.com/ia-atmos/lang

# Run

```
sudo apt-get install libsdl2-dev libsdl2-image-dev libsdl2-mixer-dev libsdl2-ttf-dev libsdl2-gfx-dev
git clone https://github.com/ia-atmos/lang
make -C lang
cd exs/birds/
../../lang/atmos --cfg=birds.cfg birds-11   # birds.cfg: [ env=["../../"] ]
```

The root of this repository is the environment of the program: `env.atm`
comes before the program, and `env.cfg` says what the build needs (the SDL2
packages, and the C of `c/src`, compiled once and kept in `build/`).
A program is only its own code, with nothing to load the binding: with no
`.cfg` beside it, it runs with `atmos --env=/path/to/env-pico/ prog.atm`.

```
pico.open()
spawn {
    loop on :draw {
        pico.output.draw.rect <- ['%', x=0.5, y=0.5, w=0.5, h=0.5]
    }
}
await :key.dn
```

# C library

```
sudo apt-get install libsdl2-dev libsdl2-image-dev libsdl2-mixer-dev libsdl2-ttf-dev libsdl2-gfx-dev
cd c/
./pico-sdl tst/cross.c
make tests
```

See [`c/README.md`](c/README.md).
