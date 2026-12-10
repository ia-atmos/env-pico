#include <assert.h>
#include "pico.h"

// pico_input_wake, from another thread, ends a paced wait (expert mode):
// the wait returns with no event, and the frame keeps its deadline; and
// pico_input_event_max bounds the wait, with no frame if it ends first.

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

    // pico_input_event_max: a wait bounded before the deadline is no frame
    pico_input_event(NULL, PICO_EVENT_ANY);     // the next frame
    t0 = pico_get_now();
    int frame = -1;
    pico_input_event_max(&e, PICO_EVENT_ANY, 100, &frame);
    dt = pico_get_now() - t0;
    assert(e.type==PICO_EVENT_NONE && frame==0);
    assert(dt>=100 && dt<500);
    pico_input_event_max(&e, PICO_EVENT_ANY, -1, &frame);
    all = pico_get_now() - t0;
    assert(e.type==PICO_EVENT_NONE && frame==1);
    assert(all>=900 && all<1500);

    // with no fps, a bounded wait with no event is no frame
    pico_set_expert(1, 0);                      // block on event
    t0 = pico_get_now();
    pico_input_event_max(&e, PICO_EVENT_ANY, 50, &frame);
    dt = pico_get_now() - t0;
    assert(e.type==PICO_EVENT_NONE && frame==0 && dt>=50);

    pico_close();
    return 0;
}
