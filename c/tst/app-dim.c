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
    pico_open(&(Pico_App){ .show=1, .title="App Dim", .dim={'!',{320,240}} });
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
    pico_set_app_dim((Pico_Rel_Dim){'!',{400,300}});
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
    pico_set_app((Pico_App){ .fs=0, .show=1, .title="App Dim", .dim={'!',{200,150}} });
    {
        Pico_Abs_Dim d = pico_get_app_dim();
        assert(d.w==200 && d.h==150);
    }

    // '%': a fraction of the display; a missing h follows its proportion
    pico_set_app_dim((Pico_Rel_Dim){'%',{0.5,0.25}});
    {
        Pico_Abs_Dim s = pico_get_app_screen();
        Pico_Abs_Dim d = pico_get_app_dim();
        assert(d.w==(s.w+1)/2 && d.h==(s.h+2)/4);
        Pico_Abs_Dim w = pico_get_scene_dim();      // the world: unchanged
        assert(w.w==320 && w.h==240);
    }
    pico_set_app_dim((Pico_Rel_Dim){'%',{0.5,0}});
    {
        Pico_Abs_Dim s = pico_get_app_screen();
        Pico_Abs_Dim d = pico_get_app_dim();
        assert(d.w==(s.w+1)/2 && d.h==(s.h+1)/2);
    }
    pico_close();

    // open with '%': the window and the world, of the primary display
    pico_open(&(Pico_App){ .show=1, .title="App Dim", .dim={'%',{0.75,0.75}} });
    {
        Pico_Abs_Dim s = pico_get_app_screen();
        Pico_Abs_Dim d = pico_get_app_dim();
        Pico_Abs_Dim e = { (int)(s.w*0.75f+0.5f), (int)(s.h*0.75f+0.5f) };
        assert(d.w==e.w && d.h==e.h);
        Pico_Abs_Dim w = pico_get_scene_dim();
        assert(w.w==e.w && w.h==e.h);
    }
    pico_close();
    puts("ok");
    return 0;
}
