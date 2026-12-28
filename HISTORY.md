v0.8 (xxx/xx)
-------------

Layout:

- repository root is the Atmos binding; the C library moved to `c/`
- `pico.atm`: binding for Atmos, replaces the Lua binding (`lua/`)
    - layers, fonts, sounds are values that belong to the block that
      pins them (`pin l = pico.layer.empty [...]`), under the pin rules
      of Atmos (no keys, no explicit free)
    - a pinned layer goes directly into a table argument (`[up=l]`); a
      child layer and a sub-layer belong to the block of their parent
      and source
    - `atmos-pico file.atm`: the compiler dedicated to pico (built by
      the root `Makefile`), which includes the binding; a program
      still opens the window itself, with `pico.open`
    - `pico.layer.world`, `pico.layer.window`: values (fields set by
      `pico.open`, `nil` while pico is closed), no longer functions
    - reactive programs run inside the loop of pico, which emits the
      time, `:draw`, and input events (`:key.dn`, `:mouse.button.dn`, ...)
    - the clear of each frame applies to the world
    - `:frame [n=, us=]` once per frame, for the logic, before `:draw`;
      a frame is: input, `:frame`, the time, `:draw`
    - `pico.set.pencil [font=true]`: built-in font (was `false`)
    - `pico.in.*` (was `pico.xin.*`)
    - `pico.get.image(path|layer [, dim|mode])`, `pico.get.text(text, dim)`,
      `pico.get.video(video [, rect|mode])`: the object first, as in the
      `draw.*` (was the dim, rect or mode first)
    - `pico.get.pixmap(layer|path [, rect])`: the pixels, `[w=, h=, data=bytes]`
      (RGBA); `pico.layer.pixmap [pixels=]` also takes that shape
    - key events: a key with a char and no tag has its char as `key` too
      (`'a'` gives `char='a'`, `key='a'`), so `match e.key` alone (was
      `e.key || e.char`)
    - `pico.get.keyboard()`: the keys held now, as the sets `keys`, `chars`,
      `keypads`, and `raws` (was the modifiers only, with `raw` always 0)
    - `pico.get.lines(texts, rect)`: the rects of texts one below the other
    - `pico.Collisions(as, bs)`: a task that emits `:collided, other` at the
      tasks of two sides whose rects overlap
    - headless runs: `PICO_ATM_FRAMES`, `PICO_ATM_KEYS`,
      `PICO_ATM_MOUSE`, `PICO_ATM_RESIZE`, `PICO_ATM_SHOT`
- a rotated or flipped layer that crosses the bounds of the target: the part
  that is out is taken after the rotation or flip (was before: the wrong part)
- a rotated or flipped layer whose `src` crosses its own bounds: the empty part
  turns and flips with the rest (was out of place)
- resizing a layer with live sub-layers is an error
- fullscreen: the window layer follows the display (its `dim` is the
  display size); the previous `dim` is restored on leave
- `pico.get.app`, `pico.set.app`: replace `pico.get.window`,
  `pico.set.window` (in C, `Pico_App`, `pico_get_app*`, `pico_set_app*`
  replace `Pico_Window`, `pico_get_window*`, `pico_set_window*`), not to
  be confused with the window layer
    - new read-only field `screen` (C: `pico_get_app_screen`): the size
      of the display, fullscreen or not
    - field `dim` (C: `pico_get/set_app_dim`): the size of the window,
      in pixels (`'!'`) or a fraction of the display (`'%'`);
      `pico.open [dim=]` creates the window and the world with it,
      `pico.set.app [dim=]` resizes the window only
- scene `fit` (C: `PICO_FIT`, `pico_get/set_scene_fit`): `:stretch`
  (default) or `:bars`, which keeps the proportion of the layer in its
  target (for the world, bars in a resized or fullscreen window)
- `atmos-pico -t`: pico is headless by itself (no display needed), and
  `pico.test` is `true`
- `pico.ctx.layer(l)`: a context (`:Context [enter=, leave=]`) that keeps
  `l` current for the code bound to it (`in pico.ctx.layer(l), spawn {...}`)
- the texts drawn from strings are dropped from the cache when the `dim`
  of a layer changes (e.g. a resize of the window)
- pencil `text.bold` and `text.italic`: text styles synthesized from one font
  file
- the pencil is split in parts: `color` (every drawing), `shape` (`style`)
  and `text` (`font`, `smooth`, `bold`, `italic`):
  `pico.set.pencil [ color=:red, text=[bold=true] ]`; in C,
  `Pico_Pencil_Shape`, `Pico_Pencil_Text`, `pico_set_pencil_shape_style`,
  `pico_set_pencil_text_font[_path]`, `pico_set_pencil_text_smooth/bold/italic`
- the environment is the root of the repository: `env.atm` (was `pico.atm`,
  now a shim that includes it) and `env.cfg`; a program runs with
  `atmos --env=<root>/ prog.atm`, or `atmos prog` with a `prog.cfg`; the C of
  `c/src` is compiled with the program (cached in `build/`); no Makefile and no
  `atmos-pico` (`make env`); the C door for modules is in `:prelude.h`
- text is UTF-8 (was Latin-1)
- pencil `text.smooth`: text with smooth
  (anti-aliased) edges, off by default
- enums are tags in Atmos: `:red`, `:NW`, `:fill`, `:horizontal`,
  `:key.dn` (a tag is a string, so the old spelling still works)
- games copied in: `exs/birds/`, `exs/rocks/`, `exs/storm/`

Modifications (C API):

- a key held down is not repeated: the auto-repeat key-downs of SDL are
  dropped (`PICO_EVENT_KEY_DN`, `:key.dn`), as in env-sdl, env-web, env-ray
  (atmos#226)
- Resources are explicit handles with alloc/free (realms removed):
    - `Pico_Layer*`: `pico_layer_*` constructors return a handle (was
      a key) and take no `key`; release with `pico_layer_free`
    - `Pico_Font*`: `pico_font_load`, `pico_font_free`
    - `Pico_Sound*`: `pico_sound_load`, `pico_sound_free`
    - every function that received a layer name receives a
      `Pico_Layer*` (`pico_set_layer`, `pico_output_draw_layer`,
      `pico_output_screenshot`, `pico_get/set_mouse`,
      `pico_get/set_video`, `pico_cv_*`, `pico_vs_*`)
    - `pico_layer_world`, `pico_layer_window`: root layer handles
      (were the names `"world"`, `"window"`)
- `pico_open(win)`, `pico_close()`: replace `pico_init(on)`
    - `pico_open` receives the initial window state (`NULL` for
      defaults), e.g., to start hidden
    - `pico_close` frees all handles still alive
- `pico_output_draw_text`: renamed from `pico_output_draw_text_fix`
- `pico_set_pencil_font`, `pico_output_sound`, `pico_get_video`:
  receive a handle
    - `pico_set_pencil_font_path`, `pico_output_sound_path`,
      `pico_get_video_path`: receive a path (loaded once, released at
      `pico_close`)
- `pico_get_pixmap(layer, rect, dim)`, `pico_get_pixmap_path(path, rect,
  dim)`: the RGBA pixels of a layer or of an image file (malloc'ed)

Removals (C API):

- `pico_push`, `pico_pop`, `pico_unique`
- all `*_mode` variants (`'!'`, `'='`, `'~'`)
- `pico_output_draw_text_dyn`: use `pico_output_draw_text` or a
  `pico_layer_text` handle
- `pico_output_draw_pixmap`: use `pico_layer_pixmap`

Fixes:

- quit event:
    - clean shutdown before exit (was skipping teardown)
    - `pico.input.loop`: just escapes the loop (was exiting the process)

v0.7 (aug/26)
-------------

Additions:

- `pico.unique`: unique monotonic id
- `pico.get/set.aids`: enable/disable aids

Modifications:

- `pico.output.draw.text.{fix,dyn}`: sufix is mandatory
- Tiles:
    - require positioning mode
    - new combinations between `dim x tile`
- Layers:
    - defaults to transparent background (was black)
    - constructor:
        - new table format arguments (was positional)
        - text `dim` argument (was height)
        - returns the layer key (was void)
        - `key` is optional (defaults to unique `/unique/N`)
    - target:
        - detached assumes current layer as parent
        - both attached/detached with lazy evaluation (w/h=0) at request time

Fixes:

- window clip: was not clipping at all
- text rendering: now uses reasonable native height
- layer attach: parent texture must be targetable
- event flooding: generate tick regardless

v0.6 (jun/26)
-------------

Additions:

- `pico.push` / `pico.pop`: explicit memory scopes with bulk deallocation
- `pico.layer.screenshot`: capture layer into new layer
- `pico.color.transparent` (was missing)

Modifications:

- Layer hierarchy:
    - no more automatic clear
    - `pico.output.clear` traverses and clears

PATCHES:

- `0.6-3`: check `realm_put`,  don't check layers limits (ignore)
- `0.6-2`: fix clip in expert mode

v0.5 (may/26)
-------------

Additions:

- Layers as a tree hierarchy:
    - window <- world <- custom layers
    - `up` parameter on layer constructors
    - composite hierarchy:
        - explicit: `pico.output.draw.layers`
        - implicit: `pico.output.present` (non expert or explicit argument)
- `pico.xin.*`: nest child onto parent `Rect`
- `pico.set.mouse`: warp cursor
- `pico.color.hex`: `0xRRGGBBAA` format
- CLI: `--version`, `--help` for `pico-sdl` and `pico-lua`

Modifications:

- `{Rect,Dim,Pos}`: flattened, `up` chain removed
- Views split in three APIs:
    - `scene` (clip, dim, dst, src, tile, clear)
    - `effect` (alpha, color, flip, grid, rotate)
    - `pencil` (color, font, style)
- Layers
    - constructors: optional trailing `Rect` as scene target
    - `pico.layer.buffer` -> `pico.layer.pixmap`
    - `pico.set.layer`: returns previous layer name
    - tile grid overlay
- Getters/Setters:
    - `pico.set.expert(on, fps) -> ms`:
        - `ms`: -1 block, 0 immediate, N>0 frame period
    - `pico.get.mouse`: accepts mode or `Pos` template, and layer
    - `pico.get/set.window` (fs, show, title)
    - `pico.get.{image,video,text}`: refactor parameters and return
- `pico.output.screenshot`: accepts layer parameter
- `pico.{cv,vs}.*`: extended to handle layers

Removals:

- `'w'` window mode (now a regular layer)
- C:
    - type `Pico_Color_A`
- Lua:
    - `pico.push` / `pico.pop` (retained by layers)
    - `pico.set { ... }` (multiple pico.set.* APIs)

v0.4 (xxx/xx)
-------------

Skipped to use `v0.5` as a major update.

v0.3 (mar/26)
-------------

Additions:

- layers: empty, buffer, image, text
    - independent views for compositing
    - `pico.layer.sub`: sub-layers from crop regions (sprite sheets)
    - `pico.layer.images`: batch sub-layer creation from image
- tiles: `#` mode for grid-based positioning
- colors: `'%'` mode, `pico_color_alpha`, `pico.color.mix`
- `pico.cv.*`: all combinations
    - pos, rect, dim
    - rel->abs, abs->rel, rel->rel
- `pico.push/pop`: save/restore drawing state
- `pico.set {}`: all-at-once setter for Lua
- video: step-based playback

Modifications:

- view:
    - only handles world, window goes to pico_window_*
    - handles grid, target, source, flip, rotate, clip
    - target, source, clip stored as relative
- rotate and flip: moved from global state to per-layer show
- renamed `ref` -> `base` parameter in conversion functions
- renamed `pico.get.ticks` -> `pico.get.now`
- `pico.set.expert`: accepts FPS (0, -1/true, N>0)
- `pico.input.*`: all inputs return `dt` (ms elapsed)

Removals:

- colors: (r,g,b) three-argument form in Lua

Documentation:

- guide to pico-lua: `lua/doc/guide.md`

v0.2 (jan/26)
-------------

- (no history)

v0.1 (nov/25)
-------------

- (no history)
