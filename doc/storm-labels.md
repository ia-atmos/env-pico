# storm: the phases of a drop

From the general review of 2026-12-19 (lang PORTS.md, section 0). Rule 3A
is suspended for this review: the table and the skeleton are written here
and the code follows; the author reads them at the end.

## Before

`Drop` (`exs/storm/rain.atm`) kept a flag `pub.has_collided`:

- set by the drop when it bounces off the ground, and by `Collisions`
  (`exs/storm/collisions.atm`) when it lands on the car;
- polled by the drop every event (`watching true -> filter \{
  pub.has_collided }`) to start its decay;
- read by `Collisions` to push a decaying drop aside when two drops touch.

## Transitions

| From       | Event                              | To         |
|------------|------------------------------------|------------|
| `::fall::` | `:drop.hit` (ground, from itself)  | `::decay::`|
| `::fall::` | `:drop.hit` (car, from Collisions) | `::decay::`|
| `::decay::`| `:drop.hit`                        | (ignored)  |
| `::decay::`| `DROPS_DECAY_MS`                   | end        |
| any        | out of the screen                  | end        |

## Skeleton

```
task Drop (cloud_phy) {
    ...
    par :any {
        loop on :clock {
            ...                             ;; ground: bounce, emit :drop.hit
            until <out of the screen>
            ...                             ;; stretch
        }
    } with {
        ::fall::
        await :drop.hit
        ::decay::
        await (DROPS_DECAY_MS * 1ms)
    }
}
;; Collisions: emit @d1 :drop.hit         (lands on the car)
;;             d1 ?? ::decay::            (pushed aside by another drop)
```

The flag, its poll on every event and its two writers go. The bounce on
the car still changes the physics of the drop in `Collisions`; only the
order to change phase is an event.
