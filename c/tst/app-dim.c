#include "pico.h"
#include "../check.h"

// Pico_App.dim: the size of the window (the dim of the window layer).
// In pico_open, the window and the world are both created with it; in
// pico_set_app, it resizes the window only.
int main (void) {
    // default: a 500x500 window, a 100x100 world
    pico_open(NULL);
    {
        Pico_Abs_Dim d = pico_get_app_dim();
        assert(d.w==500 && d.h==500);
        assert(pico_get_app().dim.w == 500);
        Pico_Abs_Dim w = pico_get_scene_dim();      // the world
        assert(w.w==100 && w.h==100);
    }
    pico_close();

    // open with dim: both
    pico_open(&(Pico_App){ .show=1, .title="App Dim", .dim={320,240} });
    {
        Pico_Abs_Dim d = pico_get_app_dim();
        assert(d.w==320 && d.h==240);
        Pico_Abs_Dim w = pico_get_scene_dim();
        assert(w.w==320 && w.h==240);
        int ww, wh;
        SDL_GetWindowSize(SDL_GetWindowFromID(1), &ww, &wh);
        assert(ww==320 && wh==240);
    }

    // set_app dim: the window only
    pico_set_app_dim((Pico_Abs_Dim){400,300});
    {
        Pico_Abs_Dim d = pico_get_app_dim();
        assert(d.w==400 && d.h==300);
        Pico_Abs_Dim w = pico_get_scene_dim();
        assert(w.w==320 && w.h==240);
    }

    // set_app with {0,0}: no change; roundtrip: no change
    pico_set_app((Pico_App){ .fs=0, .show=1, .title="App Dim" });
    pico_set_app(pico_get_app());
    {
        Pico_Abs_Dim d = pico_get_app_dim();
        assert(d.w==400 && d.h==300);
    }

    // fullscreen keeps dim on leave
    pico_set_app((Pico_App){ .fs=1, .show=1, .title="App Dim" });
    pico_set_app((Pico_App){ .fs=0, .show=1, .title="App Dim", .dim={200,150} });
    {
        Pico_Abs_Dim d = pico_get_app_dim();
        assert(d.w==200 && d.h==150);
    }
    pico_close();
    puts("ok");
    return 0;
}
