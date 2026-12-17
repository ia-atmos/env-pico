#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

#include <SDL2/SDL.h>

#include "_pico.h"

///////////////////////////////////////////////////////////////////////////////
// INPUT
///////////////////////////////////////////////////////////////////////////////

static Pico_Keyboard _keyboard (int key, SDL_Keymod mod) {
    return (Pico_Keyboard) {
        .key   = key,
        .ctrl  = !!(mod & KMOD_CTRL),
        .shift = !!(mod & KMOD_SHIFT),
        .alt   = !!(mod & KMOD_ALT),
        .caps  = !!(mod & KMOD_CAPS),
    };
}

Pico_Keyboard pico_get_keyboard (void) {
    _pico_guard();
    return _keyboard(0, SDL_GetModState());
}
Pico_Mouse pico_get_mouse (Pico_Layer* layer, Pico_Rel_Pos* pos) {
    _pico_guard();
    assert((pos->mode=='!' || pos->mode=='%' || pos->mode=='#'));

    SDL_Point phy;
    Uint32 masks = SDL_GetMouseState(&phy.x, &phy.y);

    Pico_Mouse m = {
        .mode   = pos->mode,
        .anchor = pos->anchor,
        .left   = !!(masks & SDL_BUTTON(SDL_BUTTON_LEFT)),
        .right  = !!(masks & SDL_BUTTON(SDL_BUTTON_RIGHT)),
        .middle = !!(masks & SDL_BUTTON(SDL_BUTTON_MIDDLE)),
    };

    pico_cv_pos (
        layer, pos, &G.window.layer,
        &(Pico_Rel_Pos){'!', {phy.x, phy.y}, PICO_ANCHOR_NW}
    );
    m.x = pos->x;
    m.y = pos->y;

    return m;
}
void pico_set_mouse (Pico_Layer* layer, Pico_Rel_Pos pos) {
    _pico_guard();
    Pico_Rel_Pos w = {'!', {}, PICO_ANCHOR_NW};
    pico_cv_pos(&G.window.layer, &w, layer, &pos);
    Pico_Abs_Pos wi = _pico_abs_pos(w, NULL);
    SDL_WarpMouseInWindow(G.window.win, wi.x, wi.y);
    SDL_PumpEvents();
}

// Handles auto aids: quit/exit, window resize, ctrl+zoom/scroll/grid.
// Toggled via pico_set_aids.
//

static int _event_handler (Pico_Event* pico, int do_exit) {
    switch (pico->type) {
        case PICO_EVENT_QUIT: {
            if (G.flags.aids && !G.flags.expert && do_exit && !G.flags.loop) {
                pico_close();
                exit(0);
            }
            break;
        }

        case PICO_EVENT_WINDOW_RESIZE: {
            // the window already has this size: the layer follows it
            _pico_window_follow((Pico_Abs_Dim){pico->window.w, pico->window.h});
            break;
        }

        case PICO_EVENT_KEY_DN: {
            if (!G.flags.aids || !pico->keyboard.ctrl) {
                break;
            }
            switch (pico->keyboard.key) {
                case SDLK_0: {
                    return 1;
                }
                case SDLK_MINUS: {
                    assert(G.layer == &G.world);
                    Pico_Rel_Rect pct = {'%', {0}, PICO_ANCHOR_C};
                    pico_cv_rect(NULL, &pct, NULL, &G.layer->scene.src);
                    pct.w += 0.1;
                    pct.h += 0.1;
                    Pico_Rel_Rect r = G.layer->scene.src;
                    pico_cv_rect(NULL, &r, NULL, &pct);
                    pico_set_scene_src(r);
                    return 1;
                }
                case SDLK_EQUALS: {
                    assert(G.layer == &G.world);
                    Pico_Rel_Rect pct = {'%', {0}, PICO_ANCHOR_C};
                    pico_cv_rect(NULL, &pct, NULL, &G.layer->scene.src);
                    pct.w -= 0.1;
                    pct.h -= 0.1;
                    Pico_Rel_Rect r = G.layer->scene.src;
                    pico_cv_rect(NULL, &r, NULL, &pct);
                    pico_set_scene_src(r);
                    return 1;
                }
                case SDLK_LEFT: {
                    assert(G.layer == &G.world);
                    Pico_Rel_Rect pct = {'%', {0}, PICO_ANCHOR_C};
                    pico_cv_rect(NULL, &pct, NULL, &G.layer->scene.src);
                    pct.x -= 0.1;
                    Pico_Rel_Rect r = G.layer->scene.src;
                    pico_cv_rect(NULL, &r, NULL, &pct);
                    pico_set_scene_src(r);
                    return 1;
                }
                case SDLK_RIGHT: {
                    assert(G.layer == &G.world);
                    Pico_Rel_Rect pct = {'%', {0}, PICO_ANCHOR_C};
                    pico_cv_rect(NULL, &pct, NULL, &G.layer->scene.src);
                    pct.x += 0.1;
                    Pico_Rel_Rect r = G.layer->scene.src;
                    pico_cv_rect(NULL, &r, NULL, &pct);
                    pico_set_scene_src(r);
                    return 1;
                }
                case SDLK_UP: {
                    assert(G.layer == &G.world);
                    Pico_Rel_Rect pct = {'%', {0}, PICO_ANCHOR_C};
                    pico_cv_rect(NULL, &pct, NULL, &G.layer->scene.src);
                    pct.y -= 0.1;
                    Pico_Rel_Rect r = G.layer->scene.src;
                    pico_cv_rect(NULL, &r, NULL, &pct);
                    pico_set_scene_src(r);
                    return 1;
                }
                case SDLK_DOWN: {
                    assert(G.layer == &G.world);
                    Pico_Rel_Rect pct = {'%', {0}, PICO_ANCHOR_C};
                    pico_cv_rect(NULL, &pct, NULL, &G.layer->scene.src);
                    pct.y += 0.1;
                    Pico_Rel_Rect r = G.layer->scene.src;
                    pico_cv_rect(NULL, &r, NULL, &pct);
                    pico_set_scene_src(r);
                    return 1;
                }
                case SDLK_g: {
                    assert(G.layer == &G.world);
                    pico_set_effect_grid(!G.world.effect.grid);
                    return 1;
                }
                case SDLK_s: {
                    pico_output_screenshot(&G.window.layer, NULL, NULL);
                    return 1;
                }
            }
            break;
        }
        default:
            break;
    }
    return 0;
}

// the pico type of an SDL event
static PICO_EVENT _sdl_enum (SDL_Event* sdl) {
    switch (sdl->type) {
        case SDL_QUIT:
            return PICO_EVENT_QUIT;
        case SDL_KEYDOWN:
            // a key held down is not repeated (as env-sdl, env-web, env-ray)
            return sdl->key.repeat ? PICO_EVENT_NONE : PICO_EVENT_KEY_DN;
        case SDL_KEYUP:
            return PICO_EVENT_KEY_UP;
        case SDL_MOUSEMOTION:
            return PICO_EVENT_MOUSE_MOTION;
        case SDL_MOUSEBUTTONDOWN:
            return PICO_EVENT_MOUSE_BUTTON_DN;
        case SDL_MOUSEBUTTONUP:
            return PICO_EVENT_MOUSE_BUTTON_UP;
        case SDL_WINDOWEVENT:
            if (sdl->window.event == SDL_WINDOWEVENT_RESIZED) {
                return PICO_EVENT_WINDOW_RESIZE;
            } else {
                return PICO_EVENT_NONE;
            }
        default:
            return PICO_EVENT_NONE;
    }
}

static void _sdl_to_pico (SDL_Event* sdl, Pico_Event* pico) {
    assert(sdl!=NULL && pico!=NULL && "bug found");

    pico->type = _sdl_enum(sdl);
    switch (pico->type) {
        case PICO_EVENT_NONE:
            break;              // TODO: complete with all possible events

        case PICO_EVENT_QUIT:
            break;
        case PICO_EVENT_WINDOW_RESIZE:
            pico->window = (typeof(pico->window)) { sdl->window.data1, sdl->window.data2 };
            break;

        case PICO_EVENT_KEY_DN:
        case PICO_EVENT_KEY_UP:
            pico->keyboard = _keyboard(sdl->key.keysym.sym, sdl->key.keysym.mod);
            break;

        case PICO_EVENT_MOUSE_MOTION:
        case PICO_EVENT_MOUSE_BUTTON_DN:
        case PICO_EVENT_MOUSE_BUTTON_UP: {
            // report mouse pos in window pixels regardless of current layer
            Pico_Rel_Pos tmpl = { .mode='!', .anchor=PICO_ANCHOR_C };
            pico->mouse = pico_get_mouse(&G.window.layer, &tmpl);
            break;
        }

        default:
            printf(">>> %d\n", pico->type);
            assert(0 && "bug found");
            break;
    }
}

// the code of the user event pushed by `pico_input_wake`
#define PICO_WAKE_CODE 0x5057414B   // "PWAK"

// a wait that ended by `pico_input_wake`, not by its deadline
static int _woken = 0;

void pico_input_wake (void) {
    SDL_Event e;
    SDL_zero(e);
    e.type = SDL_USEREVENT;
    e.user.code = PICO_WAKE_CODE;
    SDL_PushEvent(&e);
}

int pico_input_event_timeout (Pico_Event* evt, int type, int timeout) {
    _pico_guard();
    int t0 = SDL_GetTicks();
    int ti = t0;
    int total = timeout;
    while (1) {
        Pico_Event out;
        SDL_Event sdl;
        int has = (timeout == -1) ? SDL_WaitEvent(&sdl) : SDL_WaitEventTimeout(&sdl, timeout);
        int tn = SDL_GetTicks();
        if (!has && timeout!=-1 && tn-t0<total) {
            // the wait may end a tick early: wait for the rest
            timeout = total - (tn - t0);
            ti = tn;
            continue;
        }
        if (!has && timeout!=-1) {
            if (evt != NULL) {
                evt->type = PICO_EVENT_NONE;
            }
            return tn - t0;
        }

        if (has && sdl.type==SDL_USEREVENT && sdl.user.code==PICO_WAKE_CODE) {
            _woken = 1;
            if (evt != NULL) {
                evt->type = PICO_EVENT_NONE;
            }
            return tn - t0;
        }

        _sdl_to_pico(&sdl, &out);
        if (_event_handler(&out, 1)) {
            // continue
        } else if (out.type == PICO_EVENT_NONE) {
            // continue
        } else if (type==PICO_EVENT_ANY || out.type==type) {
            if (evt != NULL) {
                *evt = out;
            }
            return tn - t0;
        } else {
            // continue
        }

        if (timeout != -1) {
            int dt = tn - ti;
            timeout = MAX(0, timeout-dt);
            ti = tn;
        }
    }
}

int pico_input_event_max (Pico_Event* evt, int type, int max, int* frame) {
    _pico_guard();
    Pico_Event xevt;
    if (evt == NULL) {
        evt = &xevt;
    }
    int xframe;
    if (frame == NULL) {
        frame = &xframe;
    }
    *frame = 1;

    // no pacing: poll (ms==0), or block until an event (ms==-1), up to max
    if (G.expert.ms == 0) {
        return pico_input_event_timeout(evt, type, 0);
    }
    if (G.expert.ms == -1) {
        _woken = 0;
        int dt = pico_input_event_timeout(evt, type, max);
        *frame = (evt->type != PICO_EVENT_NONE);
        _woken = 0;
        return dt;
    }

    // late frame: resync t0, tick now with no event
    int now = SDL_GetTicks();
    int cur = (G.expert.t0 + G.expert.ms) - now;
    if (cur <= 0) {
        while (G.expert.t0+G.expert.ms <= now) {
            G.expert.t0 += G.expert.ms;
        }
        evt->type = PICO_EVENT_NONE;
        return 0;
    }

    // wait until the deadline, or up to max: NONE at the deadline is the
    // tick of the frame, so t0 advances; NONE before it (max, or a wake)
    // is no frame
    int bounded = (max>=0 && max<cur);
    _woken = 0;
    int dt = pico_input_event_timeout(evt, type, bounded ? max : cur);
    if (evt->type == PICO_EVENT_NONE) {
        if (_woken || bounded) {
            *frame = 0;
        } else {
            G.expert.t0 += G.expert.ms;
        }
    }
    _woken = 0;
    return dt;
}

int pico_input_event (Pico_Event* evt, int type) {
    return pico_input_event_max(evt, type, -1, NULL);
}

int pico_input_delay (int ms) {
    _pico_guard();
    return pico_input_event_timeout(NULL, PICO_EVENT_NONE, ms);
}

void pico_input_loop (void) {
    _pico_guard();
    G.flags.loop = 1;
    pico_input_event(NULL, PICO_EVENT_QUIT);
    G.flags.loop = 0;
}

