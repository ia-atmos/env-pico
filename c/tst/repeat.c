#include <SDL2/SDL.h>
#include "pico.h"
#include "../check.h"

// A key held down is not repeated: the auto-repeat key-downs of SDL
// are dropped, the first press and the release come through.

static void push (Uint32 type, SDL_Keycode key, int repeat) {
    SDL_Event e = {0};
    e.type = type;
    e.key.keysym.sym = key;
    e.key.repeat = repeat;
    SDL_PushEvent(&e);
}

int main() {
    pico_open(NULL);
    Pico_Event e;

    push(SDL_KEYDOWN, SDLK_a, 0);
    push(SDL_KEYDOWN, SDLK_a, 1);
    push(SDL_KEYDOWN, SDLK_a, 1);
    push(SDL_KEYUP,   SDLK_a, 0);

    pico_input_event_timeout(&e, PICO_EVENT_ANY, 0);
    assert(e.type == PICO_EVENT_KEY_DN);
    assert(e.keyboard.key == SDLK_a);

    pico_input_event_timeout(&e, PICO_EVENT_ANY, 0);
    assert(e.type == PICO_EVENT_KEY_UP);
    assert(e.keyboard.key == SDLK_a);

    pico_input_event_timeout(&e, PICO_EVENT_ANY, 0);
    assert(e.type == PICO_EVENT_NONE);

    // a repeat does not end a wait for a key-down
    push(SDL_KEYDOWN, SDLK_b, 1);
    pico_input_event_timeout(&e, PICO_EVENT_KEY_DN, 50);
    assert(e.type == PICO_EVENT_NONE);

    pico_close();
    return 0;
}
