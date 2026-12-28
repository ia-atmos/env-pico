# TODO

Everything that is pending: asked and not decided, reported and not
acknowledged, or known and not done. Keep it current: remove an item
when it is settled, add one whenever something is left open.

Last update: 2026-11-16 (after the migration to the pin rules of Atmos, the explicit `pico.open` again, and the roots as values).

## Index of items (`#N`)

Standing rule of the author (2026-11-18): everything put to him has a
number `#N`, unique in this session, in order, never reused or changed;
from another session it is `env-pico#N`. Older entries below keep their
section numbers for what was already written.

| # | Item | State |
|---|------|-------|
| #1 | `dim` in `pico.get.window()`: the real window size (the screen in fullscreen), for `pico-frescogo` | done (#1c): no new field; in fullscreen the window layer follows the display (its `dim` is the display size), previous `dim` restored on leave |
| #2 | Flaky timing checks of `c/tst/expert_fps.c` under valgrind on CI: widen the bounds | done: 100ms checks up to 150ms, 25ms up to 40ms, immediate up to 15ms (C and Atmos tests) |
| #3 | Scripted Ctrl/Shift/Alt in `PICO_ATM_KEYS` (and Caps Lock), for `pico-frescogo` | done: modifiers held by scripted dn/up of their keys, CapsLock toggles, `caps` in key events and `pico.get.keyboard()` (also in C) |
| #4 | Rename `pico.get/set.window` not to be confused with the window layer; screen size always available | done (#4d): `pico.get.app` / `pico.set.app` (C: `Pico_App`, `pico_*_app*`), read-only `screen` = display size |
| #5 | Text smoothing (anti-aliasing): text is drawn with hard edges (`_Solid`); `pico-frescogo` asks for smooth text (`_Blended`), maybe as a pencil option | done (#5b): pencil `smooth`, off by default (C: `pico_set_pencil_smooth`) |
| #6 | `fit`: keep the proportion of the world on the window with bars, instead of stretching (window resize and fullscreen). Proposed by `pico-slides` (2026-11-20), which computes the bars by hand meanwhile | done (#6a): scene field of any layer, `pico.set.scene [fit=:bars]` / `:stretch` (C: `pico_set_scene_fit`); `:crop` may come later |
| #7 | All enums are tags in Atmos (author, 2026-11-20) | done: colors, anchors, styles, flips, event names, fit written as tags in tests, games, docs (a tag is a string at runtime, old spelling still accepted); modes `'!'` `'%'` `'#'` and key names stay strings |
| #8 | CI flake again: `c/tst/expert.c` `dt<=150` failed under valgrind (run 21) | done (#8b): under valgrind (`PICO_VALGRIND`, set by `c/pico-sdl`) the C timing tests keep only their lower bounds |
| #9 | By the session, confirmed by the author (2026-11-22, "9 ok"; "work with no input", author in `atmos-lang`, 2026-11-20): under `atmos-pico -t` pico is headless by itself (dummy video and audio, software renderer) and `pico.test` is `true` (atmos-envs#3) | done on `main`, inert without `-t`; `tst/t-test.atm` |
| #10 | By the session: the loop emits the time in the unit of the build (`ATMOS_CLOCK=ms`); the field `us` of `:frame` stays in microseconds | done; `us` under `ms` reported to `atmos-float` (#14), his to decide |
| #11 | By the session: small validations in the binding (a mode of more than one character, a negative `pico.input.delay`, the message of a non-string `title=`) | done, `tst/open.atm` |
| #12 | By the session (confirmed by the author, 2026-11-22, "12 ok"), asked by `pico-slides`: `PICO_ATM_RESIZE=f:w:h,...` scripts a resize of the window with its `:window.resize` | done, `tst/env-resize.atm` |
| #13 | From `pico-slides`: text in more than one line (a `pico.get.text` / draw that takes a maximum width and breaks lines); it wraps by hand, word by word | todo (author, 2026-11-22): not now; options #13a nothing, #13b measure with a max width returning the lines (recommended), #13c draw.text wraps |
| #14 | From `pico-slides`: a text whose box has an exact height. The `h` of a text is the font size and the box is taller (`h=30` gives 35 with DejaVuSans); it searches the size by trial | todo (author, 2026-11-22): not now; options #14a document the relation (recommended now), #14b `h` is the box, #14c a pencil option |
| #15 | From `pico-slides`: the cache of texts drawn from strings only grows until `pico.close()` (one per size at each resize). Advice given: `pico.layer.text` with its own pins. A call or a limit to drop the cache is open (also B.8) | done (#15a, author 2026-11-22): no call or limit; `doc/api.md` sends changing texts to `pico.layer.text` |
| #16 | `pico.ctx.layer(l)`: pair `[enter, leave]` for the language's `context` (asked by `atmos-context`; the author's "Sim para ambos" in that session, 2026-11-22) | done, `tst/ctx-layer.atm`; replaces the dropped `pico.with.layer` (A.21) |
| #17 | Reopens #15 (the author in `pico-slides`, 2026-11-22: "poderia limpar automaticamente a cada resize (internamente)?" then "sim"): the cache drops its texts by itself when the `dim` of any layer changes (world, window, resize, fullscreen, any layer); images, fonts and sounds stay | done, `c/tst/text-cache.c` (`_pico_cache_count`) |
| #18 | From `pico-slides` (its #67a, author's approval there): bold and italic synthesized from one font file (`TTF_SetFontStyle`), e.g. pencil fields `bold=`, `italic=` (`style=` is taken by `:fill|:stroke`), for `draw.text`, `get.text`, `layer.text`, and in the cache key | done (#18a, author 2026-11-25): pencil `bold=`, `italic=`, text only; `tst/text-style.atm`, `c/tst/text-style.c` |
| #19 | By the session, from `pico-slides`: a text of 1 px with a TTF font and `smooth=true` aborted (`text raster exceeds reference cell`) | done: the cell grows to the raster at tiny sizes; `tst/text-sizes.atm` |
| #20 | Split the pencil in parts `shape` and `text` (author, 2026-11-25) | done (#20b, C and Atmos): `pico.set.pencil [color=, shape=[style=], text=[font=, smooth=, bold=, italic=]]`; C `Pico_Pencil_Shape`, `Pico_Pencil_Text`, `pico_*_pencil_shape_style`, `pico_*_pencil_text_*` |
| #21 | By the session: `pico_input_delay(100)` could return 99 (the SDL wait ends a tick early), which failed `c/tst/expert.c` once under valgrind | done: the wait goes on until the time asked has passed (`c/src/input.c`) |
| #22 | By the session: CI red (runs 38, 42) in `c/tst/expert_fps.c` `dt2>=25`: in expert mode the event comes at the deadline of the frame, and the dt returned is only what was left to wait (less than 25 if time passed since `pico_set_expert`, as under valgrind); the test was wrong, not the library | done: the test checks the deadline (`now` after - before >= 25), C and Atmos |
| #23 | Excerpt, idiomatic (`pico.ctx.layer`): `tst/ctx-layer.atm:45-50`, a task draws into its own layer inside `context ctx(map) { loop on :draw {...} }`, with no switching by hand | shown 2026-11-26 |
| #24 | Excerpt, bad (`pico.ctx.layer`): `tst/ctx-layer.atm:16-18`, a wrapper that counts switches takes the `[enter, leave]` pair apart by index (`c@0()`, `c@1(o)`) and rebuilds it. Why: the language has no way to wrap or extend a `context` pair; composing contexts (counting, logging, two states) means rebuilding the pair by hand | shown 2026-11-26 |
| #25 | By the session, asked by `env-web` (Rocks in the browser over pico, the author's wish there): the C library builds with clang/Emscripten | done: nested functions hoisted (`_sdl_enum`, `_clip_aux`), `SDL_Init(SDL_INIT_EVERYTHING)` natively, the subsystem list only under `#ifdef __EMSCRIPTEN__` (author in `env-web`, 2026-11-26: no builds here, only ifdefs set from outside), a cast for clang |
| #26 | `context` changed in the language (lang d0fe0ac, author's "sim" in `atmos-context`): a context is a value `:Context [enter=, leave=]` bound with `in X, cmd`; `context X {...}` is gone | done: `pico.ctx.layer` returns the value; `tst/ctx-layer.atm`, docs |
| #27 | Excerpt, idiomatic (context as a value): `tst/ctx-layer.atm`, `pin ts = in count(ctx(hud)), tasks()`: the pool is bound once and the tasks spawned into it need nothing | shown 2026-11-26 |
| #28 | Excerpt, bad (context as a value): `tst/ctx-layer.atm`, the counting wrapper still rebuilds a `:Context` by hand around `c.enter()` / `c.leave(o)`. Why: no way to derive a context from another; better than #24 (fields by name, not by index), but composing still means writing both functions again | shown 2026-11-26 |
| #29 | Excerpt (rocks, `watching` with a boolean first): `exs/rocks/battle.atm:56`, `val _, s = watching :any ships {...}` discards a boolean that is always false, since the body never terminates | shown 2026-11-26; the author: it follows `catch`; settled as a minor wart, no special form wanted, line kept |
| #30 | Single-buffer in the reactive style (author, 2026-11-27: draw a pixel per `await 1s`, as the landing of the original pico). Today the loop clears the world each frame, so the drawing vanishes; the imperative style already accumulates. Options: #30a world `pico.set.scene [clear=false]` skips the clear; #30b a field of the loop; #30c the loop follows the expert mode (off = single-buffer, no clear and no present; on = today's frames), the author's suggestion; breaks every reactive program that relies on the loop turning expert on | skipped (the author, 2026-12-10: "pula esses dois") |
| #31 | From `env-web` (its #74): in the browser, a PNG with no alpha (RGB, palette) is drawn black; RGBA works. pico loads images with `IMG_LoadTexture` (`c/src/mem.c:315`), which keeps the format of the file; the WebGL renderer seems not to take 24-bit textures. Proposed fix: `IMG_Load` + `SDL_ConvertSurfaceFormat(..., SDL_PIXELFORMAT_RGBA32)` + `SDL_CreateTextureFromSurface`, under `#ifdef __EMSCRIPTEN__` (or always: same pixels natively) | skipped (the author, 2026-12-10: "pula esses dois") |
| #32 | Step 1 of the author's include plan (atmos-lang#158/#162, resumed reduced #167, criteria atmos#56): `env.atm` + shim `pico.atm`, `env.cfg` that compiles `c/src` (pkg, cc.inc, cc.src), `:prelude.h` with the C door for modules, a `.cfg` per program, no Makefile and no `atmos-pico`, runner and docs with `atmos --env` | done 2026-12-02 (#33a): 75/75 plain and ASAN, games via their `.cfg`; `tst/import.atm` + `tst/mod/draw.atm`. Own includes (3) wait for the new `import` (#166); the shim goes at step 3 |

| #33 | After an interruption, how to go on with the plan (a: go on, b: undo, c: leave) | the author: #33a |
| #34 | Excerpt, idiomatic (env as a directory): `exs/birds/birds-11.cfg`, `[ env=["../../"] ]`: the program is only its code, and `atmos birds-11` builds and runs it | shown 2026-12-02 |
| #35 | Excerpt, bad (module calling the C door): `tst/mod/draw.atm:5`, native code reads numbers as `$x.u.i`. Why: the native side must know the runtime's layout of a value (`u.i` for an integer; a float would be `u.f`), and nothing converts or checks it; a typed native parameter (`:int x`) or a helper in the binding would hide it | shown 2026-12-02 |
| #36 | New environment protocol (atmos-envs, lang faefe2d/9b93163/4b3d349, the author's #18c): env.atm ends with `nil` now (done); later, pico leaves its own C main for the table `[sleep=, wake=, step=, finalize=]` (sleep with SDL_WaitEventTimeout, wake with SDL_PushEvent); atmos-envs#19 (lang e4d4103): `sleep` may return the elapsed time, so PICO_ATM_FRAMES could return a fixed step there | done 2026-12-09 on `lang-next` 67f7ce25 (the author via `atmos-envs`, verified): sleep/wake/step/finalize, no own C main; `pico_input_wake` + `c/tst/wake.c`; API unchanged (sleep returns 0, step emits the time after `:frame`) |
| #37 | Excerpt, idiomatic (closed modules): `exs/storm/main.atm`, `val ts = import "ts.atm"` + `spawn ts.Car(G)`: the module already took everything through `G`, so only the prefix changed | shown 2026-12-02 |
| #38 | Excerpt, bad (closed modules): the end of `exs/rocks/ts.atm`, `[Meteor=Meteor, Shot=Shot, Ship=Ship]`. Why: each exported name is written twice, and a task added to the file is silently left out if forgotten; a shorthand that lists names as fields of the same name (language) would remove it | shown 2026-12-02 |
| #39 | Excerpt, idiomatic (lang-next, atmos#191): `doc/anims.atm:28` + `:53`, `[x=0.1, y=0.1, dir=:right, ...]` read as `dirs@(leg.dir)`: a direction is a tag, a key by name, with no text in between | shown 2026-12-09 |
| #40 | Excerpt, bad (lang-next, atmos#191): `exs/rocks/ts.atm:121`, `ships@(to.tag(V.img, true))`, with the table keyed `@(:"imgs/ship-L.gif")`. Why: a text is a key by identity, so a dictionary by a path needs the path made a tag; written with the text, the lookup gives `nil` silently. Better in the port: key the frames by the ship's own tag (`:L`/`:R`), not by its image path | shown 2026-12-09 |
| #41 | Push of the local branch `lang-next` (3 commits over main faf0e531: binding, mechanical pass, semantic round; 75/75 plain and ASAN, games by screenshots). The standing rule is main only; atmos#191 asks for the branch | done 2026-12-09 (the author: "#41 ok"): pushed as `origin/lang-next` at e8010eb1 |
| #42 | Modifier keys as hierarchical tags (atmos-envs#21, the author's "A"): `:Ctrl.Left/.Right`, `:Shift.*`, `:Alt.*`, `:Meta.*` (SDL GUI); other keys keep SDL's names; `key ?? :Ctrl`. On `lang-next`, after #36; scripts accept both forms; rocks uses `:Shift.Left/.Right` | done 2026-12-09: `lang-next` c44e327a, pushed after atmos-envs warned pico-frescogo and pico-slides; 75/75 plain and ASAN |
| #43 | Excerpt, idiomatic (#21): `tst/env-mods.atm:33`, `assert(lctrl.key ?? :Ctrl)`: the kind of a modifier is asked with `??`, with no list of names | shown 2026-12-09 |
| #44 | Excerpt, bad (#36): `env.atm:2740` (lang-next), `a_push(a_int(0));` in `sleep`, with the time emitted by `step`. Why: a workaround; the runtime emits time before `step` and none when no timer is pending, but pico emits each frame's time after `:frame`. Better in the runtime: time with no timer, or emitted after `step` | shown 2026-12-09 |
| #45 | Step split into pre/pos (atmos-envs#22): sleep waits up to the next timer (`pico_input_event_max`), pre handles input and `:frame`, pos draws; the runtime emits the time | done 2026-12-10: `lang-next` a54e17bc, merged into main df309f6d, CI pinned to lang 6a9118e7 (53ab4044); 76/76 plain and ASAN, C suite green; rocks frame 165 differs by one meteor (timer phase) |
| #46 | Excerpt, idiomatic (#22): `tst/expert-timer.atm:12`, `await 100ms` in expert mode with no fps: the timer wakes the program with no frame, so a program that waits for no input still runs on time | shown 2026-12-10 |
| #47 | Excerpt, bad (#22): `env.atm:3067`, ``pre = `:value a_func(_pico_atmos_step_pre, 0)` `` (and the four other entries). Why: each entry of the environment table is a C function wrapped by hand in native code, with its arity as a bare `0`; a way to name a C function as an Atmos value (environment or language) would make the table plain Atmos | shown 2026-12-10 |
| #48 | Key names as plain tags, no quoted tags (atmos#174, via atmos): keypad hierarchical (`:Keypad.Enter`), symbols by SDL keycode name (`:Minus`, `:Equals`), words without spaces (`:ACBack`), other characters `:U` + code point, no key `:Unknown` (was `:""`); rocks keys ship frames by `:L`/`:R` | done 2026-12-10: main d77d6f9; 77/77 plain and ASAN (lang 387e50bb); rocks screenshots unchanged but for a random meteor |
| #49 | Excerpt, idiomatic (#48): `exs/rocks/ts.atm:121`, `ships@(V.tag)`: the frames are keyed by the ship's own tag, so no text has to become a key (closes the bad #40) | shown 2026-12-10 |
| #50 | Excerpt, bad (#48): `tst/env-keynames.atm:32`, `loop _, k in [:Keypad.Enter, ...]`. Why: `loop k in [...]` gives the index, not the value, so the first try asserted `got@0` and failed with no hint; a one-variable loop over a vector that binds the value (language), or a warning when the index is used as a key, would avoid it | shown 2026-12-10 |
| #51 | `--cfg=<file>` in the compiler, so the 11 birds share one `birds.cfg` instead of 11 one-line `birds-NN.cfg` (the author, 2026-12-11: "--cfg") | done 2026-12-11: lang cb67940e (atmos-cli, atmos#213: the given cfg replaces x.cfg); one `exs/birds/birds.cfg`, `atmos --cfg=birds.cfg birds-NN` |
| #52 | Excerpt, idiomatic (pins in the smallest scope): `exs/birds/birds-11.atm:105-107`, `pin img`, `pin dim`, `pin r` in the branch of the pause, before its `loop`: the same values for every pause, built once, dead with the branch (first shown inside the `watching`, rebuilt at each pause; moved by #54) | shown 2026-12-11 |
| #53 | Excerpt, bad (pins in the smallest scope): `exs/birds/birds-11.atm:14`, `val rect`, also in `pub.rect`. Why: a `pin` stored in the task's own `pub` is an `invalid escape`, although `pub` dies with the task; the rect that lives exactly as long as the bird cannot say so (language: `pub` as a place of the task's scope) | shown 2026-12-11 |
| #54 | Rule for `IDIOMS.md` (Scopes & Pins) (the author, 2026-12-11, review of the `exs`): (1) a value that is the same for every instance of a task is pinned where the task is declared, not in its body: `pin pct = pico.get.image("%", "res/bird-up.png")` in the module of `birds-11`, next to `pin up` / `pin dn`, not inside `Bird`; (2) a constant used inside a loop may go before that loop while it stays in its own trail (the `par` branch or block that is about that one thing), as `pin img` / `pin dim` / `pin r` at the top of the pause branch of `birds-11` ("fica dentro da trilha certa"); (3) it does not go further out, to where it is a global with no context, as `START` / `PAUSE` before the main loop of `rocks` ("viravam globais sem contexto") | sent 2026-12-11, delivery not confirmed: the first form ("across instances and iterations", too broad in the iterations) to the session `atmos`; the conclusion (2)(3) to the session `atmos-review` |
| #55 | Excerpt, idiomatic (storm pins): `exs/storm/ts.atm:674-679`, `pin ds`, `pin xs`, ..., `pin grid` inside `if late == 0`: the vectors and the grid of a frame of collisions die with the frame | shown 2026-12-11 |
| #56 | Excerpt, bad (storm pins): `exs/storm/ts.atm:397-401`, `val old = [ r=phy.clr.r, g=phy.clr.g, b=phy.clr.b ]` to restore the color after the blink. Why: a copy field by field of a table that is replaced, not changed; `val old = phy.clr` holds the same table with no copy (the port: kept from the Céu original, which copied a struct) | shown 2026-12-11 |
| #57 | Excerpt, idiomatic (rocks pins): `exs/rocks/ts.atm:122,130,147-148`, `pin vel`, `pin acc` in `Ship`, and `set acc.x = 0` / `set acc.y = 0` on key up: the two vectors are the ship's own, changed in place, with no new table per key | shown 2026-12-11 |
| #58 | Excerpt, bad (rocks pins): `pin START = &[...]` and `pin PAUSE = &[...]` before the main `loop` of `exs/rocks/main.atm`, 10 and 35 lines away from the single draw that uses each. Why: taken out of every loop, the two constants left their trails and became globals with no context (#54.3); the port, not the language | shown 2026-12-11; the author: "devolva": back as `pin p = &[...]` in the block that draws each (`exs/rocks/main.atm:57`, `83`) |
| #59 | App dim (the author, 2026-12-11: "sim, fecha assim"): `pico.open [dim=]` creates the window and the world with it, `pico.set.app [dim=]` resizes the window only, `pico.set.dim` both, `get.app().dim` reads the window; unknown fields of `open` are not checked | done 2026-12-11: fcde392 (C), a9d94c6 (binding, `doc/api.md`), 180bd62 (13 exs); `tst/app-dim.atm`, `c/tst/app-dim.c`; CI green |
| #60 | Excerpt, idiomatic (app dim): `exs/birds/birds-01.atm:3`, `pico.open [ title="Birds - 01 (task)", dim=['!', w=640, h=480] ]`: the window is born with its title and size, no second call | shown 2026-12-11 |
| #61 | Excerpt, bad (app dim): `exs/birds/birds-01.atm:3`, the `['!', w=640, h=480]` inside `dim=`. Why: a size in pixels is a table with the mode as its first element, written by hand in every program; a literal for a dim in pixels (e.g. `640x480`) or a default mode `!` for `open` would make it `dim=640x480` (the environment, or the language) | shown 2026-12-11 |
| #62 | Window dim relative to the desktop: `'%'` in `pico.open [dim=]` / `pico.set.app [dim=]`, as a fraction of `get.app().screen` (the author, 2026-12-12: "50% poderia ser relativo ao desktop") | done 2026-12-12 ("vamos fazer"; atmos go, the author "sim"): 6bfa348c (C, `Pico_Rel_Dim`), ba768394 (binding, docs); `'#'` an error; Atmos 78/78 plain and ASAN; pico-frescogo to adopt it (relayed by atmos) |
| #63 | Layout of `exs/`: `pico.open [...]` one field per line, one blank line after it (the author, 2026-12-11) | done 2026-12-11: birds-01..11, rocks, storm (also no `W`/`H`, used once); `tst/` not asked |
| #64 | `pico.get.image("%", up)`: `get.image` to take a layer, like `get.video` (the author, 2026-12-11) | done 2026-12-12: 973eb21a (C, `pico_get_image_layer`), 61430f5b (binding); a mode is a char only, `"%"` an error (3959d780); then removed from birds and rocks: images resized to the game size, rects with `w`/`h` (bd274bc4, e9a7cd2f, 332c54c1) |
| #65 | A static argument made evident: `f(a) <-- &[...]` instead of `pin p = &[...]` + `f(a, p)` (the author, `exs/rocks/main.atm:18`, 2026-12-11); `<-` does not take `&` (below the unary level), `<--` does | done 2026-12-12: rocks (bg, score, start, pause), birds-10/11 (`base` inline with `,`, the author: no arrow there); asked `atmos` whether `<-` should take `&` and whether it is an idiom |
| #66 | Excerpt, idiomatic (static argument): `exs/rocks/main.atm:18`, `pico.output.draw.image("imgs/bg.png") <-- &['%', x=0.5, y=0.5]`: the fixed position sits on the call, no name, no `pin` away from its use | shown 2026-12-12 |
| #67 | Excerpt, bad (static argument): `exs/birds/birds-10.atm:96`, `pico.output.draw.line(bird.pub.rect) <-- &['%', x=0.5, y=1]`: the points were swapped to fit. Why: `<--` feeds only the last argument; a static first argument (the base of the line) must move, or keep a `pin` | shown 2026-12-12; withdrawn: the author keeps `,` there, `draw.line(&['%', x=0.5, y=1], bird.pub.rect)` |
| #68 | Excerpt, idiomatic (sizes in the rect): `exs/rocks/main.atm`, `pico.output.draw.image("imgs/pause.png") <-- &['%', x=0.5, y=0.5, w=0.3, h=0.4]`: the game chooses the size where it draws; no query of the image | shown 2026-12-12 |
| #69 | Excerpt, bad (sizes in the rect): `exs/birds/birds-08.atm:14`, `val rect = [ '%', x=0, y=y, w=0.1125, h=0.15 ]   ;; 72x72 px, the size of the image` (was `w=0.15`, 96x72, until 5a667fb4). Why: the fraction and the pixels of the file must agree, kept only by a comment; if the image or the window changes, the sprite is scaled with no warning. A check (or a debug note) when an image is drawn at a size other than its own would help (the environment) | shown 2026-12-12; a warning in debug mode noted in B.19; superseded by d982c505 (atmos-review, the author: sizes by height only, `w` from the image) |
| #70 | Other `get.*` with a layer, as inherent properties: `get.text` measured with a layer's font/size; `get.sound`, `get.font` (the author, 2026-12-12: only when there is a use) | deferred, no use yet |
| #71 | birds: `pub` is the rect; pools on top (`deads` unbounded); `math.randomseed()` next to the spawn loop (the author's 07/08, 2026-12-13) | done 2026-12-13: replicated in 04-11 (11 keeps its pools in `mute`); 04-11 run 20s each; also `if` with the collision test inline (07-11), `draw.line(bird.pub, &[...])` (10-11) |
| #72 | birds-11: a `task Main` (pools inside) and the pause outside, `mute main(true/false)` as in rocks; no `:Pause`, no `mute on` (the author, 2026-12-13) | done 2026-12-13: scripted `p` (frames 60/95): paused frames equal, and equal to the old version; birds resume |
| #73 | Pixels from Atmos (pico-slides #114, lang E6): `pico.get.pixmap(layer\|path [, rect]) -> [w=, h=, data=bytes]` (RGBA, rows top to bottom); `pico.layer.pixmap [pixels=]` also takes that shape, besides `[[Color]]` (measured: a 1920x1080 matrix of colors is 0.5 s and 620 MB, the bytes 8.3 MB). `get` reads with no side effect; this one copies the content (a layer stalls the GPU), documented (the author, 2026-12-14: "sim, get.pixmap e os dois aceitando bytes") | done 2026-12-14: dce85f32 (C `pico_get_pixmap`, `pico_get_pixmap_path`; binding; docs; `c/tst/pixmap.c`, `tst/get-pixmap.atm`; Atmos 79/79 plain and ASAN) |
| #74 | Constant pencils in frame loops (env-pico#76, atmos#214): a `pico.set.pencil` with only literals inside `loop on :draw` becomes `pico.set.pencil &[ color=:white ]`, so the table is not built every frame | done 2026-12-14: rocks (main 2, ts `:red`), storm (car, light); astar walls are a pixmap now (no pencil); dynamic colors and `color=SHOT_COLOR` (not literals only, built each time) kept |
| #75 | Excerpt, idiomatic (constant pencil): `exs/rocks/main.atm`, `pico.set.pencil &[ color=:white ]` in `loop on :draw`: one table for the program, no allocation per frame | shown 2026-12-14 |
| #76 | Excerpt, bad (constant pencil): `pico.set.pencil(&[...])` needed parentheses, since `f &[...]` was a binary `&` (same ambiguity as `f -x`) | closed 2026-12-14: atmos#214 (lang ad7b5987) moved the binary `&` to the module `bit`; `f &[...]` is a call, parentheses dropped |
| #77 | Constant tables where nothing writes: `pico.open &[...]`, `await`/`watching :key.dn &[...]`; a long `<-` breaks before `&[...]` (the author's rocks, 2026-12-14) | done 2026-12-14: birds-01..11, storm (main, car), astar (`pico.open`, with `W*T`: numbers are static) |
| #78 | rocks: the tag of a value instead of a field `tag=` (an ordinary key, manual 'The key `:tag`'): `l = :L [...]`, `shot = :l [...]`, `pub = :M [...]` / `tag([rect=rect], tag(V))`, tests by `??`; `V.pos` renamed `V.x`; shots `:L.shot`/`:R.shot` by a field `tag=` in `V` (`++` refuses a tag), same side never collides; `watching :any ships` gives the ship `t`, `match t.pub` (no tag returned by Ship); `shots = [L=tasks(3), R=tasks(3)]` (`:L =` does not parse) (the author, 2026-12-15) | done 2026-12-15: battle.atm, ts.atm; tagged entries in `&[...]`, `tag(v,t)` and `??` checked in a small file |
| #79 | rocks: two ships `[L=, R=]` instead of a pool; `val _, _, t = watching <ships.L \|\| ships.R>`, `match t` (`??` sees the task tag, no `tag(t)`); `V.l/V.r` tagged by a field `tag=` (as shots); the ship tags its own task (`tag(task, V.tag)`), returns nothing (the author, 2026-12-15) | done 2026-12-15: battle.atm, ts.atm; `--test` scratch: a left shot gives `:L`, a right one `:R` |
| #80 | Excerpt, idiomatic (two ships): `exs/rocks/battle.atm:41-47`, `pin ships = [L=spawn ..., R=spawn ...]` and `val _, _, t = watching <ships.L \|\| ships.R>` then `match t { :L => :R ... }`: the dead ship by its tag | shown 2026-12-15 |
| #81 | Excerpt, bad (task tag): `exs/rocks/ts.atm:115`, `tag(task, V.tag)` inside `Ship`: a task instance has a tag, but no syntax gives it at the spawn (`spawn :L T()` does not exist); `tag(spawn T(), :L)` comes after the body has already run up to its first await (too late for `pub`) | done 2026-12-15: atmos#216 (lang d9b78216), `spawn [@ts] :L T()` and `spawn :L {...}` |
| #82 | rocks written for the language to come (the author, 2026-12-15: "adaptar a linguagem a eles", no fixes): `spawn :L/:R/:M T()`, `skip (cnd)`, `t ?? :L` by the task tag, `pub` is the rect (Ship, Shot, Meteor), shot tagged by its ship (`tag(shot, me)`), Shot takes `dx`; ship parameters inside `ts.ships` (no `V`, no `&`), found by the task tag, `val V = ships@me` | done 2026-12-15: `skip (cnd)` atmos#217 (lang e1b9518c); tag from a value declined (atmos#218), `tag(shot, me)` stays; rocks compiles on lang ae148ba1 (`--test`: shots give `:L`/`:R`, 30s of meteors) |
| #83 | `math.clamp(v, min, max)` instead of the `between(min, v, max)` of rocks (ts.atm:9, also env-sdl): the name in C++, C#, Java, Rust, GLSL, Godot; `between` reads as a boolean test (SQL, Ruby) (the author, 2026-12-15) | done 2026-12-15: atmos#219 (lang ae148ba1), `math.clamp(v, min, max)`, error if min > max, no `math.between` |
| #84 | `math.random [1,-1]`: a vector gives one of its elements (`[true,false]`, tags); replaces `random_signal()` of rocks (ts.atm:17); empty or a dictionary raise an error (the author, 2026-12-15) | done 2026-12-15: atmos#220 (lang ae148ba1); empty vector or dictionary is an error |
| #85 | rocks crashes at quit after shots (Alt-F4 in the game, the author 2026-12-15): ASAN heap-use-after-free in `frame_free` (task.c:1367) at `node_abort` of `:quit`; the freed block is an interned tag of battle.atm (`a_tagn`), freed before by another `frame_free`; suspects `spawn :L` (atmos#216) or `tag(shot, me)`; repro by `PICO_ATM_KEYS`/`PICO_ATM_FRAMES=900:16 --debug=asan,syms` | done 2026-12-15: atmos#221 (lang 141559ad), `math.random(v)` (#220) pushed the element with no incref; checked: 0 ASAN errors at 8 quit frames, 8 plain runs ok |
| #86 | rocks, three bugs from the review (the author, 2026-12-15: "primeiro os bug fixes"): the 4th shot crashed (`tag(nil, me)`, pool full); a key of one player changed the other ship; a key released in the pause was lost | done 2026-12-15: Shot tags itself (`me`); one task `Key` per move key (4 spawns), each awaits its press and its release, `acc` by `+=`/`-=` (diagonals), shots in their own branch, no `var key`; `mute <!:key.up> battle(true)` |
| #87 | From the same review: simplifications in rocks (`skip (tag(t1) == tag(t2))`, pause by `watching`, `math.sqrt`, `+=`: done 2026-12-15); `until (pub.x > 1)` in birds-05..11 and `+=` in 01..11: done 2026-12-15 (8 frames of each step equal to the old version, same seed); changes to IDIOMS (6 stale, 2 moves, 9 additions, 3 traps) taken by `atmos` (lang 8c9988d9, 19 of 20: the IUP and pico entries stay in IDIOMS); atmos#218 not reopened (Shot tags itself) | done 2026-12-15: also `+=` in storm (`car.atm`, `rain.atm`); no `math.clamp` there, its places have one limit only; and in astar (`astar.atm`, `main.atm`) |
| #88 | Assets by the directory of the program: `atmos exs/rocks/main` from another directory fails (`cannot open file "imgs/meteor.gif"`), the `import`s do not; options: #88a pico resolves relative paths from the directory of the program (needs the directory from the language), #88b the language gives the directory of the module; no `chdir`; #88c nothing changes (2026-12-15) | closed 2026-12-15, #88c (the author: "c. nada muda"): a program runs from its own directory |
| #89 | Events `:mute`/`:unmute` by the language (the author, 2026-12-15): `mute t(true)` emits `:mute` to `t` before it silences, `mute t(false)` emits `:unmute` after; rocks: `Key` undoes its `acc` in a `defer`, the four start again at `await :mute` | rocks done with `emit @battle :mute` by hand (main.atm:60), to drop when the language emits it; proposal sent to `atmos` 2026-12-15, not confirmed read |
| #90 | Tests of rocks in `exs/rocks/test.atm` (keys, pause, shots, winner), and `tst/run.sh` also runs every `exs/*/test.atm` (rocks, astar), so the CI does (the author, 2026-12-15: "sim. a"); birds and storm have none | done 2026-12-15: each of 6 bugs put back on purpose fails the test |
| #91 | Excerpt, idiomatic (fields, lang a18129be): `exs/birds/birds-11.atm:20`, `set task.rect.x += speed*us/1000000`: the data of the task is a field named after what it holds; others read `b.rect` | shown 2026-12-17 |
| #92 | Excerpt, bad (which task ended): `exs/rocks/battle.atm:44-45`, `await <ships.L \|\| ships.R>` then `if ships.L ?? :xtask.done => :R => :L`. Why: `<t1 \|\| t2>` gives only the values, so the program asks again which task ended (and `?? :dead` is still false there). What would help: the combination giving the task that held, as `await :any ts` does, or a pool `[L=,R=]` usable with `:any` | shown 2026-12-17 |
| #93 | Excerpt, idiomatic (general review, step 2): `exs/storm/rain.atm:76-79`, `::fall::` / `await :drop.hit` / `::decay::` / `await (DROPS_DECAY_MS * 1ms)`: the phases of a drop are code, `Collisions` orders with `emit @d1 :drop.hit` and reads `d1 ?? ::decay::`; the flag `has_collided` and its poll on every event went | shown 2026-12-19 |
| #94 | Excerpt, bad (general review, step 1): `tst/life.atm:84`, `assert(is.deep(redraw("1-drop"), both))`. Why: `??` no longer compares the contents of two strings (lang MIGRATE 9), so every comparison of two screenshots, titles or files is a call; 60 sites in `tst/`. What would help: an operator for equal contents (or `??` by content when both sides are bytes) | shown 2026-12-19; moot the same day: lang sub (atmos-sub) gave back `??` by content, and the `is.deep` were reverted |
| #95 | birds-08..11: `::done::` written by hand as the last statement (manual: valid there), the phases spaced by blank lines, the collision test named `ok` (the author's 08, 2026-12-20) | done 2026-12-20: replicated in 09-11 |
| #96 | birds-08..11: drop `val rect = pub.rect` in `Bird` and read `pub.rect` inside the drawing spawn, once a pinned `spawn {}` sees the owner as `pub` on lang main (the author's decision B, atmos 8b5ab3ba, relayed by atmos-review 2026-12-20); nothing else changes | done 2026-12-20 on lang 53481da8 |
| #97 | birds-09..11: label `::dead::` -> `::fall::`, as `::blink::` also follows the death, and the comments on the `goto` lines dropped (the label says it); 08 keeps both. The `watching :collided` tried in birds-07 was reverted by the author (author, 2026-12-21) | done 2026-12-21, not run yet |
| #98 | Excerpt, idiomatic (birds-07): `exs/birds/birds-07.atm:17`, `watching :collided { ... }`: the abort condition is the head of the block, not one more branch | shown 2026-12-21; moot the same day: the change in 07 was reverted (#97) |
| #99 | Excerpt, bad (birds-07): `exs/birds/birds-07.atm:18`, `par :any { loop ... until (x>1) } with { loop on :draw {...} }` still inside the `watching`. Why: the drawing loop never ends, so leaving the screen needs a `:any` only to kill it; 08 on solve it with `pin draw = spawn {...}` (port: could come to 07) | shown 2026-12-21; moot the same day: the change in 07 was reverted (#97) |
| #100 | `pico.get.keyboard()`: the keys held now, as the sets `keys`, `chars`, `keypads`, `raws` (the form approved by the author in pico-lessmilk, 2026-12-23) | done 2026-12-23 |
| #101 | Excerpt, idiomatic: `tst/env-held.atm`, `all.keys[:Ctrl.Left] && all.keys['a']`: a held key is an index in a set, with no table kept from `:key.dn`/`:key.up` | shown 2026-12-23 |
| #102 | Excerpt, bad: `tst/env-held.atm`, `func size (t) { var n = 0 ; loop _ in t { set n += 1 } ; n }`. Why: `#t` counts only the indexes from 0, so the size of a set is a loop by hand (language: a count of the keys in the library) | shown 2026-12-23 |
| #103 | `pico.get.lines(texts, rect)`: the rects of texts one below the other (proposed by pico-lessmilk; approved by the author, texts first, 2026-12-25); breaking lines by a width stays in #13 | done 2026-12-25 |
| #104 | `pico.Collisions(as, bs)`, after the `Collisions` of the kit of pico-lessmilk, and rocks uses it (asked by the author through atmos-pin#40, 2026-12-28) | done 2026-12-28; birds and storm keep their own loops |
| #105 | Excerpt, idiomatic: `exs/rocks/battle.atm`, `spawn pico.Collisions([[ships.L], shots.L], [[ships.R], shots.R])`: the sides are declared once, and the pools are walked with no copy | shown 2026-12-28 |
| #106 | Excerpt, bad (removed): `exs/rocks/battle.atm`, `pin objs = [ships.L, ships.R] ++ shots.L ++ shots.R ++ meteors`, with `tag(t1)!=tag(t2)`. Why: a copy of every task at each frame, and the rule of who collides hidden in the tags (port) | shown 2026-12-28 |
| astar#1 | Excerpt, idiomatic (session `pico-astar`, A* in threads): `exs/astar/main.atm:54-56`, `set a.path = thread (&map, from, to) { move astar.path(map, W, from, to) }`: the frozen map is lent with no copy, and the path the thread made comes back by `move`, with no await written | shown 2026-12-14 |
| astar#2 | Excerpt, bad (session `pico-astar`): `exs/astar/main.atm:52-53`, `val from = a.at` and `val to = a.goal` only to name them in the list of the thread. Why: the list takes only names (`thread (a.at)` and `thread (at=a.at)` are syntax errors); a binding in the list, `thread (&map, from=a.at, to=a.goal)` (language), would remove the two lines | closed 2026-12-14: the list of a thread takes only names (the author, relayed by `atmos-threads`); the two lines stay |
| astar#3 | Excerpt, idiomatic (the race, session `pico-astar`): `exs/astar/main.atm:58-61`, a thread takes the frozen map, the frozen flags and the shared false flags; it picks its flag under `lock falses (at, &flags) { nearest(...) }` and gives back the path by `move` | shown 2026-12-14 |
| astar#4 | Excerpt, bad (the race): `exs/astar/main.atm:62`, `val flag = a.path@(#a.path - 1)`: the flag the thread picked is read back from the end of the path. Why: the thread gives one value; giving two (`flag, move path`) or a table `move [flag, path]` (an extra wrapping) would say it directly; a thread gives one value: `return(7, 8)` gives `7, nil` with no error, and `move` only on the whole last expression (`return(7, move t)` is refused) | shown 2026-12-14; closed 2026-12-14: a thread gives one value (the author, relayed by `atmos-threads`); more is an error on lang `multi` ("several go as 'move [a, b]'"); the example keeps reading the flag from the path |
| astar#5 | Excerpt, idiomatic (the world in a thread): `exs/astar/main.atm:184-198`, `val _, n = par :all { ...the goal blinks 1s... } with { await World() }`: the next map is made in parallel with the pause, with no flag or polling | shown 2026-12-14 |
| astar#6 | Excerpt, bad (the world in a thread): `exs/astar/main.atm:53`, `math.randomseed(seed)` as the first line of the thread, with a seed drawn by the program. Why: a thread starts its generator from a fixed seed, whatever `math.randomseed()` did in the program (two threads draw the same numbers, at every run); a seed derived from the program's state at the creation of the thread (language) would remove it; reported to `atmos-threads` | shown 2026-12-14; closed 2026-12-14: a thread now starts from a seed the program draws (the author, lang 928bd29c); the seed left the example |

### Proposal #81 (to `atmos`): tag at the spawn

- Before (`exs/rocks/ts.atm:115`), the task tags itself:
    - `task Ship (V, shots) { tag(task, V.tag) ... }`
- Problem: `tag(spawn T(), :L)` is too late
    - the body already ran up to its first await
    - e.g. `set pub = tag([...], tag(task))` sees `nil`
- After: `spawn [@ts] :L T(...)`
    - the instance is born with `:L`, before its body
    - default stays the tag of the prototype
    - `pin ships = [ L = spawn :L Ship(...), ... ]`
- Open: also `spawn :L { ... }` for blocks promoted to tasks?

## A. Decisions waiting for an answer

1. **Packaged binary.** `atmos -o` already gives a native executable with
   the runtime and `libpico-sdl.a` linked statically; SDL2 and its
   satellite libraries are dynamic. To decide: targets (Linux AppImage or
   static SDL; Windows exe + DLLs via mingw), and how resources (images,
   fonts, sounds) travel with the binary.
2. **Android / Termux.** Not tried. Plausible inside Termux with the
   `x11-repo` SDL2 packages and Termux:X11; not a native APK.
   `SDL2_gfx` availability unknown.
3. **Tables returned by the binding are fresh** (pin rules of
   2026-11-15): `pin e = pico.input.event()`, `pin d = pico.get.scene().dim`,
   `pin p = pico.get.mouse('!')`, and a variable cannot follow the last
   result (`set m = pico.get.mouse('!')` became two assignments of
   fields in `doc/rects.atm`). Options: operations that fill a table
   given by the program (as `pico.cv.*` already do), or results as
   plain numbers. Not decided.
4. **Event vocabulary across bindings.** Decided: unprefixed tags, and
   `:frame [n=, us=]` once per frame before `:draw` in every environment
   with frames (author, 2026-11-17, "Mantém frame"; done in pico, aligned
   with env-sdl). Order inside a frame, for every environment (author,
   2026-11-18, "sim", in `atmos-envs`): input events, `:frame`, the time,
   `:draw`; done in pico. Open: the fields of key and mouse events (item 46 of
   the compiler's TODO); pico's are the recommended ones. Also open, not
   asked yet: moving `pico.atm` to `atmos.env [step, quit, mode]` (lang
   81986e7).
5. **Children of image / pixmap / screenshot layers.** Rejected today
   (C asserts at attach; Atmos raises an error). See
   `260710-image-pixmap-target-bug.md`.
6. **Binding functions as Atmos `func`s.** They are C `AFn`s because a
   native literal could not fail; the compiler now supports it
   (`st = a_error(..)`). Rewrite in the style of `lib/sdl.atm`, or keep.
7. **Tests of the games with `test { }` blocks.** Reported to the
   compiler session: needs `-t` through `atmos-pico`, and a way to
   script a run (frames, input, screenshots) from inside the program.
8. **Documentation site and releases of this repository.** The version
   branches were deleted here; `c/README.md` (badge, versions, Doxygen)
   still points to `fsantanna/pico-sdl`.
10. **Programs no longer run from their own directory automatically**
    (the old script did a `cd`): run them from there, as the READMEs say.
11. **Self-contained download.** `atmos-pico` is now a real executable
    (`make ATMOS=/path/to/lang`, through `make env` of the compiler),
    but it still needs the compiler's checkout (runtime), a C compiler
    and the SDL development packages on the user's machine. A download
    that needs none of them is open (also on the compiler's list).
16. **Relaxing the games for expressiveness** (author's rule for every
    port, relayed by the compiler session): once a game is faithful to
    its original, exactness-only code may go, as long as the original
    intent stays. An option for `exs/` (birds, rocks, storm); mark the
    faithful version first, one small commit per relaxation.
12. **Storm: the car has no screen limit** (holding Left/Right drives it
    off screen for good). As in the port.
13. **`'%'` crops surviving a resize.** Resizing a layer with live
    sub-layers is rejected for every crop mode. An exception for `'%'`
    crops (sub-layers reading through their source) was discussed and
    not taken.

17. **Back to `val`/`var` where `pin` was forced** (pin rules of
    2026-11-17, allowed, not required): read-once results
    (`pin e = pico.input.event()`), `var pos` + `set pos = pico.get.mouse()`
    (about 80 lines in the tests), the rects built by 12 tasks, the save and
    restore of a field in storm. Ask the author; keep tests identical.
18. **Screen size**: done (#1c, 2026-11-19). In fullscreen the window
    layer's `dim` is the display size (`pico.get.scene().dim` on
    `pico.layer.window`); restored on leave.
19. **Flaky C timing tests in CI**: `expert_fps` aborted in run 6
    (timing window under valgrind on GitHub), with no related change.

20. **Scripted modifiers** (asked by `pico-frescogo`, which is driven by
    CTRL+key): `PICO_ATM_KEYS` always emits `ctrl/shift/alt=false`.
    Proposal: the scripted loop keeps the modifier state from scripted
    `dn`/`up` of the Ctrl/Shift/Alt keys and fills the following scripted
    events with it (same format, no new syntax). Also: no Caps Lock in
    `pico.get.keyboard()` and the key events (minor).
21. **Layer helper dropped**: no `pico.with.layer`; pico waits for the
    language's `context` (session `atmos-context`, which got pico's case:
    `leave` receiving what `enter` returned, enter/leave per resume).

## B. Work that is known and not done

1. **Window close in imperative programs.** With aids on and expert off,
   the C library calls `pico_close(); exit(0)` from inside
   `pico_input_event` (`c/src/input.c`), so an Atmos program blocked
   there ends without running its `defer` blocks. Needs a way to disable
   that exit alone. The reactive loop is not affected.
2. **CI on `ubuntu-latest`**: the workflow is pinned to `ubuntu-24.04`,
   where both the C suite and the Atmos suite (with `atmos-pico` built
   in the job) pass. On `ubuntu-latest` the C test `text-sizes` aborts
   (the runner has SDL 2.32 "sdl2-classic"; the exact assertion was not
   read from the log). A run takes about 45 minutes, nearly all of it
   the C suite under valgrind.
3. **Binding: smaller defects noticed and not fixed**:
   - `PICO_ATM_KEYS`: malformed entries and unknown key names are
     ignored or emitted as they are; the `PICO_ATM_SHOT` path is not
     checked;
   - `PICO_ATM_MOUSE`: left button only; a `dn`/`up` emits no motion;
   - `pico.open`: `fs=`/`show=` accept any value by truthiness;
   - `pico.input.delay` truncates fractional ms;
   - `pico.check` creates only the last directory level (`out`).
4. **C library: real mouse events read position and buttons from
   `SDL_GetMouseState` at conversion time**, not from the event: a
   queued quick click can arrive as `:mouse.button.dn` with `left=false`,
   and queued motions all report the latest position.
5. **`c/tst/todo/*.c`** only had `pico_init` renamed; they do not build.
6. **Reference images with no test**: `c/tst/asr/push-*.png` (the
   push/pop test is gone).
7. **C library: a freed `Pico_Font*` still referenced by a pencil** is
   undefined behaviour and is not detected (the Atmos binding prevents
   it; C programs are on their own).
8. **C library: the text cache is unbounded** until `pico_close` (as
   decided); a changing string drawn with `pico_output_draw_text` grows
   memory.
9. **C library: no queries** for "is pico open", "has children", "has
   live sub-layers"; the Atmos binding tracks them itself and cannot
   notice a close it did not make.
10. **C library: argument errors are `assert`s** (bad Y4M header,
    `IMG_SavePNG` into a missing directory, invalid dim/tile modes, ...).
    The binding pre-checks the ones it can see.
11. **A freed or cleared child stays visible** in its parent's texture
    until the parent is cleared (children are composited into the
    parent; outside expert mode every clear presents).
14. **Window resize with a live sub-layer of the window**: a real resize
    event (or a fullscreen toggle) resizes the window layer inside
    `pico_input_event` and now hits the C assert "cannot resize a layer
    with live sub-layers"; the binding cannot turn that into an error.
15. **`pico.atm` prelude formatting**: after the rename to
    `_pico_atmos_`, 155 lines are over 80 columns and the macro
    backslashes are misaligned.
17. **Binding: the counters of the layers could be simplified.** Since
    `ia-atmos/lang` `9e42d13`, a native keeps a reference to what it
    holds (`a_nat_holds`) and a held native is finalized after its
    holders, wherever each is pinned. The struct of a layer still keeps
    `rc`/`up`/`sup` to postpone the free; for a child and its parent,
    and a sub-layer and its source, that is now redundant. Partly
    settled (2026-11-19, `atmos-pin#2`, see item 18): the counting for
    the current layer and the font of a pencil is gone (and the counter
    of a font or sound), so `rc` only counts the box, the children and
    the sub-layers. Still open: dropping `rc`/`up`/`sup` themselves; not
    done, it touches the core of the lifetimes for little visible gain.
18. **Current layer and font of a pencil**: settled (2026-11-19,
    approved by the author of the language, `atmos-pin#2`). The
    finalizers reset the global state instead of postponing the release:
    a layer released while it is current gives the place back to the
    world (in the binding and in pico), and a font released while a
    pencil uses it sends that pencil back to the built-in font.
    `pico.get.layer()` is never `nil` while pico is open, and
    `pico.get.pencil().font` is `nil` (built-in) after the release. A
    layer that was never pinned and is only the current one still lives
    while the binding refers to it, as a name does, and comes back fresh
    from `pico.set.layer`. Tests: `tst/life.atm` (cases 4 and 7),
    `tst/life-loop.atm` (`:frame` and `:draw`).
12. **`.claude/plans/`** still describes realms, keys and push/pop
    (historical; nothing was updated).
19. **Warn when an image is drawn at a size other than its own** (#69;
    the author, 2026-12-12: "anotar alguma forma de avisar em modo
    debug"). pico has no debug mode yet (only aids and expert). Options
    to discuss:
    - a debug flag (`pico.set.debug(true)`, or `PICO_DEBUG=1` read at
      `pico_open`), off by default;
    - with it on, `draw.image`/`draw.layer` print once per image (or
      layer) and size, on stderr: `pico: "imgs/x.png" 90x72 drawn at
      96x72 (x1.07, x1.00)`; a ratio of 1 or an exact integer (pixel
      art scaled up) could stay silent;
    - or, instead of text, an overlay (a red outline on the sprite),
      which shows which sprite it is but is visual noise.
    Mechanism decided in atmos-lang (the author, 2026-12-13, lang
    af7219e2): `atmos --debug=on` sets `_G.DEBUG = true` before the
    first module (env.atm included) runs; the warning goes under
    `if _G.DEBUG { ... }`. Format (text or outline) still open. Not
    implemented: on hold (the author, 2026-12-13: "ainda nao", do
    nothing for now).
13. **Release**: `HISTORY.md` has the `v0.8` entry open; version strings
    (`pico-sdl --version` prints `v0.7`).

## C. Reported and not acknowledged

Changes made on judgement during the port, reported once, with no answer.

1. **A layer lives as long as the block that owns its value** (Atmos,
   `pin`): an attached child that is not pinned is freed and disappears;
   a parent and a sub-layer source are kept alive by what depends on
   them; the current layer and a pencil's font are not (since
   2026-11-19: the world becomes current, the pencil goes back to the
   built-in font, B.18).
2. **`pico.set.scene [dim=..]` with live sub-layers is an error even
   when the size does not change** (the C code replaces the texture
   anyway).
3. **`'default'` can never be a font path** (`font=:default` is that
   string; use `'./default'`); `pico.get.pencil().font` is `nil` for the
   built-in font.
4. **`pico.xin.*` is `pico.in.*`**; `pico.get.expert()` was added.
5. **`pico.get.video(layer)` / `pico_get_video_path`** naming.
6. **Tests changed in form**:
   - `c/tst/layers.c`: three key-reuse sections removed;
   - `c/tst/get-set.c`: loads `res/tiny.ttf` (it stored an unloaded
     path string before);
   - `c/tst/stack.c` -> `free.c`, `push-pop-recycle.c` -> `free-recycle.c`,
     `text-dyn.c` -> `text-cache.c`, `unique.c` deleted; new `close.c`,
     `quit-aid.c`;
   - `tst/sheet.atm`: asserts count/type of the returned layers, not key
     names; `tst/guide.atm` 7.5 has no push/pop.
7. **`tst/lsan.supp`** suppresses the SDL start-up leak (libdbus) under
   `ATMOS_ASAN`, as `c/valgrind.supp` does for valgrind.
8. **Storm README** was written from scratch (it was only a title).
9. **Pin rules of 2026-11-15** (migration done, reported to the
   compiler session): a layer holds its parent and its source
   (`a_nat_holds`), so that a child cannot be stored outside the block
   of its parent, which was valid (and postponed the parent) before.
10. **Storm rework**: drop-vs-drop and drop-vs-car collisions run once
    per frame, with a grid in plain Atmos filtering near pairs; a drop
    may travel up to one frame further before reacting. Boom pushes stay
    per clock piece.
11. **`PICO_ROOT`** is exported by `atmos-pico`; `$name` inside a
    `:prelude` block is Atmos interpolation, even in a C comment.
12. **Runtime behaviour to keep in mind**: `loop us on :clock` wakes at
    every piece of time (one per pending timer instant), not once per
    frame; per-frame logic goes on `:draw`.

## D. Older items (before the Atmos port; to review)

Written for the Lua binding. Obsolete at first sight: 5 (realms), 9
(pico-lua), 10 (done), 15 (done).

1. Support `'transparent'` as color string
    - `PICO_COLOR_TRANSPARENT` is `Pico_Color_A` (4 bytes)
    - `c_color_s` casting to `Pico_Color*` reads only `{0,0,0}`
    - Needs RGBA consumer — `set.color.draw` and `set.color.clear` use RGB only

2. Guide: use input `dt` in animations
    - Animation examples should use `dt` from `pico.input.event`
    - Currently uses fixed increments

3. Guide: `pico.get.now` never introduced
    - Used in section 9.2 but never formally introduced

4. Support percentage mode for alpha
    - `pico.set.alpha('%', 0.5)` — normalized 0.0–1.0
    - Currently only raw 0–255

5. Document realm hash table / resource management
    - The realm hash table (Lua-side resource registry) is undocumented
    - Unclear how resources are managed / when they are released
    - Document in HISTORY.md
    - Document in `lua/doc/guide.md`

6. Group all drawing state under `pico.set.draw.*`
    - Move color, style, alpha, font under `pico.set.draw`
    - Consider `pico.draw { ... }` block with auto push/pop

7. Review and complete guide
    - [#103](https://github.com/fsantanna/pico-sdl/issues/103)

8. `pico.set` vs multi-arg setters
    - `set` dispatch calls `field(v)` with single argument
    - Multi-arg setters (`expert`, `video`) lose extra arguments
    - See `.claude/plans/set.md`
    - [#102](https://github.com/fsantanna/pico-sdl/issues/102)

9. README pico-lua cross image
    - [#101](https://github.com/fsantanna/pico-sdl/issues/101)

10. Support screenshots of layers
    - [#98](https://github.com/fsantanna/pico-sdl/issues/98)

11. Non-blocking video I/O
    - See `.claude/plans/select.md`
    - [#93](https://github.com/fsantanna/pico-sdl/issues/93)

12. Help aid
    - [#72](https://github.com/fsantanna/pico-sdl/issues/72)

13. Expert mode should disable all aids
    - [#71](https://github.com/fsantanna/pico-sdl/issues/71)

14. Fullscreen vs accelerated rendering
    - Redraw does not work in fullscreen + accelerated
    - Send example `bug.c` to SDL mailing list
    - [#65](https://github.com/fsantanna/pico-sdl/issues/65)

15. Create a logo for the project
    - [#46](https://github.com/fsantanna/pico-sdl/issues/46)

16. ThorVG integration
    - Replace SDL2_gfx (and later SDL2_ttf) with ThorVG
    - SwCanvas renders to ARGB8888, uploaded to SDL_Texture
    - Adds SVG, anti-aliasing, gradients, bezier, stroke, transforms
    - Phase 2: thickness / stroke width for drawing primitives
      ([#62](https://github.com/fsantanna/pico-sdl/issues/62))
    - See `.claude/plans/thorvg.md` (4 phases)

17. Networking support (`pico-sdl-net`)
    - SDL3 needed due to blocking calls in SDL2_net

18. Layout system
    - Dispatch mechanism
    - Click handling

19. Default DejaVu font
    - Consider replacing Tiny font
      (WIP on branch `2026-04-font-pixel-operator` — see
      `.claude/plans/2026-04-pixel-operator.md` on that branch)
    - Decide default font size
    - Predefined font options (tiny, dejavu, etc)
    - Test other fonts (done — see `done/2026-04-dejavu-font.md`)

21. `pico_get_image/text` should accept ref parameter
    - See `lua/tst/image_pct` commented tests

23. Layer scene graph (up-layer)
    - **BLOCKER**: realm frees keys on remove
      (`src/realm.hc:74`), so borrowed id pointers in
      `up`/`dn`/`nxt` dangle — `realm_get` would `memcmp`
      freed memory.
      Need id interning, refcount, arena, or eager detach.
      See `.claude/plans/up-layer.md` §10.
    - Explicit `up` (parent) id at create; realm-as-sole-owner
    - Auto-composite traversal in `pico_output_present`
    - Free-mode `output.draw.layer` for detached layers only
    - String-keyed `pico.mouse.get/set(layer)` and `pico.vs(l1, l2)`
    - Post-composite clear with per-type `view.keep` defaults
    - Closes #22 (`'w'` vs `r` divergence)
    - Depends on `sub-layer-parent.md` (eliminates `Pico_Layer.parent`)
    - See `.claude/plans/up-layer.md`, `.claude/plans/sub-layer-parent.md`

24. Consider splitting `pico_set_view` into separate setters
    - Currently an all-in-one with 9 optional params
    - Alternatives: `pico_set_alpha`, `pico_set_target`, etc.
    - See item 6 (`pico.set.draw.*` group)

25. `pico.layer.text` dim: implement `w`-given combinations
    - Contract: all `dim` w/h combinations valid, except `w=h=0`
      (permanent error); missing ones raise "not implemented"
    - Implement in C (`pico_layer_text_mode`, layer.c) — the dim
      resolve already lives there; Lua binding passes `dim` through
    - `w!=0, h=0` (optimal-h): probe render at reference height,
      `h = w * h_probe / w_probe`, re-render (approximate `w`;
      fonts are not linear across sizes)
    - `w!=0, h!=0` (forced box): render at `h`, occupy exactly
      `w` — needs a bake/resample step (or compose with target)
    - Consider symmetric support in `pico.get.text`
      (currently asserts `h!=0`)

26. `lua/Makefile`: `../src/libpico-sdl.a` has no source deps
    - Editing `src/*.c` then running only `cd lua && make tests`
      links `pico_native.so` against a stale `.a` (silent ABI
      mismatch when signatures change; bit during layer-create work)
    - Add prerequisite on `../src/*.c ../src/*.h` (or always
      recurse)

22. `'w'` vs `r`-relative divergence near edges
    - `pico_output_draw_pixel({'w', ...})` snaps through screen log grid
      (5 win px / log px) while collision via `up = &r` is continuous
    - Near edges of a distorted `r`, render and collision disagree
    - Repro: `tst/mouse-w-click.c` (mouse `'w' (400, 382)`)
    - See `.claude/plans/w-bug.md` open follow-ups for fix options
