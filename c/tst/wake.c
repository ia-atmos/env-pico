#include <assert.h>
#include "pico.h"

// pico_input_wake, from another thread, ends a paced wait (expert mode):
// the wait returns with no event, and the frame keeps its deadline.

static int _waker (void* data) {
    (void) data;
    SDL_Delay(100);
    pico_input_wake();
    return 0;
}

int main (void) {
    pico_open(NULL);
    pico_set_expert(1, 1);                      // frames of 1000ms
    pico_input_event(NULL, PICO_EVENT_ANY);     // the first frame

    // woken before the deadline, with no event
    Uint32 t0 = pico_get_now();
    SDL_Thread* t = SDL_CreateThread(_waker, "waker", NULL);
    Pico_Event e;
    pico_input_event(&e, PICO_EVENT_ANY);
    int dt = pico_get_now() - t0;
    SDL_WaitThread(t, NULL);
    assert(e.type == PICO_EVENT_NONE);
    assert(dt < 500);

    // the same frame goes on up to its deadline
    pico_input_event(&e, PICO_EVENT_ANY);
    int all = pico_get_now() - t0;
    assert(e.type == PICO_EVENT_NONE);
    assert(all>=900 && all<1500);

    pico_close();
    return 0;
}
