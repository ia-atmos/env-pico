# A* in threads

Six agents in a random maze. Each one searches its path with A* in a thread
of its own, all in parallel, while the program keeps drawing. A click on a
tile adds or removes a wall, and the agents plan again from where they are.

| File | What it is |
|------|------------|
| [`astar.atm`](astar.atm) | A* on a grid, a frozen function (no `print`, no pico), so that a thread may call it |
| [`main.atm`](main.atm)   | The map, the agents, the rounds of plan and walk |
| [`test.atm`](test.atm)   | A* in threads with no window |

# Run

Threads need `atm = [thread=true]` in the `.cfg` of the program (POSIX
only), and the compiler on its branch `threads` until `main` has it.

```
$LANG/atmos main                    # the window
$LANG/atmos --cfg=test.cfg test     # the search alone
```

# How it works

A round has two phases.

**Plan.** The map is built at run time, so it is not a constant: it is
frozen with `data.freeze(map)` and lent to the threads by `&map`, which
read it with no copy. Each agent has a task `Plan` in a pool; the task
runs the search in a thread and waits for its value, the path, which the
thread made and gives back by `move`:

```
set a.path = thread (&map, from, to) {
    move astar.path(map, W, from, to)
}
```

The program awaits all of them (`await :all plans`) while it goes on
drawing, and then writes the map again (`data.unfreeze(map)`).

**Walk.** Each agent takes one tile at a time from the head of its path.
The phase ends when all of them arrive (they get new goals), or at a click,
which toggles a wall.

What a thread may reach: its list (`&map`, the numbers `from` and `to`),
the constant globals declared before it (`W`), and frozen functions
(`astar.path`, from `val astar = &import "astar.atm"`). No pico call and
no `print` inside a thread: the drawing stays in the program.
