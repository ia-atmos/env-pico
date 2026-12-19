# Doubts of the general review (2026-12-19)

The review of env-pico asked by the author in the session `atmos`
(2026-12-19): migrate to lang 171ba765, review against PORTS.md section 0,
then the idioms. Each doubt was decided on the conservative side, to be
read by the author at the end.

## 1. The frame of a sprite in rocks (`exs/rocks/ts.atm`)

- What: `Meteor` keeps `var frame` (from the distance it moved) and `Ship`
  keeps `var frame` (the image of the key held, back to 0 at the release,
  in a `defer`). PORTS.md section 2 lists "current frame" as sprite state,
  removed from the user.
- Options: (a) keep them; (b) make each drawing a task that awaits the
  key and draws its own image.
- Chosen: (a).
- Why: no `if` or `match` reads them to decide what runs next; they only
  choose the image to draw, as data. rocks is the author's own code, the
  model of style (PORTS.md section 3).

## 2. The rate of a cloud in storm (`exs/storm/rain.atm`)

- What: `Cloud` keeps `var freq_cur` and `var ty`, and `Clouds` keeps
  `var dps_cur`.
- Chosen: kept, as data.
- Why: they are quantities that move toward a target (the rate of drops,
  the height and the color that follow from it), not phases.

## 3. The image of a bird (`exs/birds/birds-*.atm`)

- What: `var img` is `up` or `dn`, from the angle of the flight.
- Chosen: kept, as data.
- Why: it is computed every step from the position, and only drawn.

## 4. The next world in astar (`exs/astar/main.atm`)

- What: `var next` holds the world that a thread made during the last
  round.
- Chosen: kept, as data.
- Why: it is the value carried from one round to the next, not a phase.

## 5. What was reviewed

- What: section 0 asks for the whole project.
- Chosen: `env.atm` (the binding), `exs/` and the programs of `doc/`
  (`anims.atm`, `rects.atm`, which make the images of the guide). The
  tests in `tst/` were left out of step 2.
- Why: the Atmos of `env.atm` is a table of natives and the contexts, with
  no task; the programs of `doc/` draw a fixed image. The tests check the
  binding, one feature at a time, and are not models of style.

## 6. The idiom `pico-height` (240 hits of the SHOULD signal)

- What: IDIOMS.md asks to size a pico image or rectangle by its height in
  `%`, the width following the aspect ratio. Its signal hits every
  `['%', ..., w=...]`.
- Options: (a) drop the `w` where the shape follows the aspect ratio of an
  image; (b) leave them.
- Chosen: (b), no change.
- Why: the hits are rectangles with a width and a height of their own (the
  tests of geometry, anchors, clips, the bar of the score in astar), the
  map of astar that fills the window, and two frames in `doc/anims.atm`
  whose images in the guide would change. None is an image sized by its
  height. The signal could skip `['%', ...]` with both `w` and `h`.

## 7. The idioms `step-on-clock` and `no-unused-val` in tests

- What: five tests await `:frame` (`ctx-layer`, `env-mods`, `env-resize`,
  `expert-timer`, `frame`), and `tst/guide.atm` has `val _ = :black`.
- Chosen: kept, with `;; idiom-ok <id>: <reason>`.
- Why: the tests count or check the event `:frame` of the environment
  itself; `_` is the name of the black pixel in the matrix of a pixmap.
