# Examples

Games written in [Atmos][atmos] with the [pico](../) binding.

| Game | What it is | Run |
|------|------------|-----|
| [`birds/`](birds/) | A tutorial in 11 steps (`birds-01.atm` .. `birds-11.atm`): tasks, pools, collisions, pause. | `$LANG/atmos --cfg=birds.cfg birds-11` |
| [`rocks/`](rocks/) | A spaceship shooter for 2 simultaneous players. | `$LANG/atmos main` |
| [`storm/`](storm/) | Clouds, rain, lightning and a car: a port of `ceu-sdl-storm`. | `$LANG/atmos main` |
| [`astar/`](astar/) | A* in threads: agents race for a flag in a maze; paths searched in parallel, false flags shared. | `$LANG/atmos main` |

Each game is run from its own directory, since it loads its images and
sounds with relative paths:

```
cd birds/
$LANG/atmos --cfg=birds.cfg birds-11
```

`$LANG` is a checkout of the compiler, and `--env=../../` the root of this
repository, the environment of pico (see the [main README](../README.md),
which also lists the SDL2 packages). Each game also has a `.cfg` beside it
(`[ env=["../../"] ]`): `main.cfg` in rocks, storm and astar, read by `$LANG/atmos main`,
and one `birds.cfg` shared by the 11 birds, given with `--cfg=birds.cfg`.

A game does not include the binding: `--env` makes the table `pico`
available.
A game opens the window explicitly, as its first statement:

```
pico.open()
```

# Running without a display

The loop of the binding has a test mode, driven by environment
variables (see the header of [`env.atm`](../env.atm)):

```
PICO_TESTS=1 SDL_AUDIODRIVER=dummy              \
PICO_ATM_FRAMES=200:33                          \
PICO_ATM_KEYS=100:dn:P,150:dn:P                 \
PICO_ATM_SHOT=120:/tmp/birds.png                \
xvfb-run -a $LANG/atmos --cfg=birds.cfg birds-11
```

It runs 200 frames of 33ms each, presses `P` at frames 100 and 150, saves
the window at frame 120, and then quits.

[atmos]: https://github.com/ia-atmos/lang
