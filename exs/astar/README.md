# A* in threads

Twelve agents race for a flag in a random maze. Each round draws a new map
and 60 flags (a map of 256x192 tiles, its walls drawn once in a layer);
only one of them is the goal, and no agent knows which. An
agent goes to the flag nearest to it in a straight line that is not known
to be false, along a path that a thread searches with A*. A false flag
that an agent reaches is shared with all of them (dark blue). The first
agent that reaches the goal scores; the round is aborted, threads
included, and a new one starts.

| File | What it is |
|------|------------|
| [`astar.atm`](astar.atm) | A* and a flood fill on a grid, frozen functions (no `print`, no pico), so that a thread may call them |
| [`main.atm`](main.atm)   | The rounds, the agents, the drawing |
| [`test.atm`](test.atm)   | A* in threads with no window |

# Run

Threads need `atm = [thread=true]` in the `.cfg` of the program (POSIX
only).

```
$LANG/atmos main                    # the window
$LANG/atmos --cfg=test.cfg test     # the search alone
```

# How it works

**The map is lent.** It is built at run time, so it is not a constant: it
is frozen with `data.freeze` and lent to the threads by `&map`, which
read it with no copy. Each round has a new map, instead of
`data.unfreeze` of the old one: an aborted thread may still hold the old
map for a moment, and it is released when the last one ends.

**The false flags are shared.** `pin falses = share []` is a table that
the program and the threads change together, only inside
`lock falses (...) { ... }`. The thread of an agent picks its flag under
the lock, so it sees the flags that the others found false up to that
moment, and gives back the path it made, by `move`:

```
set a.path = thread (&map, &flags, &falses, at) {
    val f = lock falses (at, &flags) { nearest(flags, falses, at) }
    move astar.path(map, W, at, f)
}
```

While it walks, the agent checks under the lock whether another one found
its flag false, and then picks again.

**The world is made by a thread.** A thread draws the next map, its
region of reachable tiles, the flags and the places of the agents, and
the walls as pixels (`pico.layer.pixmap` makes the layer in one call),
while the goal of the last round blinks:
`par :all { ...blink... } with { await World() }`. A thread starts with a
random state of its own, the same at every run, so it takes a seed from
the program (`math.randomseed(seed)`). The map and the flags come back
frozen, ready to be lent to the threads of A*.

**The race is a pool.** Each agent is a task in a pool that lives in a
block; `await :any race` gives the first one that reaches the goal, and
the end of the block aborts the others, and their threads.

What a thread may reach: its list (`&map`, `&flags`, `&falses`, the number
`at`), the constant globals declared before it (`W`), and frozen functions
(`astar.path`, from `val astar = &import "astar.atm"`, and `nearest`). No
pico call and no `print` inside a thread: the drawing stays in the program.
