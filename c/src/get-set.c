#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <alloca.h>

#include <SDL2/SDL.h>

#include "_pico.h"

///////////////////////////////////////////////////////////////////////////////
// GET
///////////////////////////////////////////////////////////////////////////////

Pico_Layer_Pencil pico_get_pencil (void) {
    _pico_guard();
    return G.layer->pencil;
}

Pico_Color pico_get_pencil_color (void) {
    _pico_guard();
    return G.layer->pencil.color;
}

Pico_Pencil_Shape pico_get_pencil_shape (void) {
    _pico_guard();
    return G.layer->pencil.shape;
}

Pico_Pencil_Text pico_get_pencil_text (void) {
    _pico_guard();
    return G.layer->pencil.text;
}

Pico_Font* pico_get_pencil_text_font (void) {
    _pico_guard();
    return G.layer->pencil.text.font;
}

int pico_get_pencil_text_bold (void) {
    _pico_guard();
    return G.layer->pencil.text.bold;
}

int pico_get_pencil_text_italic (void) {
    _pico_guard();
    return G.layer->pencil.text.italic;
}

int pico_get_pencil_text_smooth (void) {
    _pico_guard();
    return G.layer->pencil.text.smooth;
}

PICO_STYLE pico_get_pencil_shape_style (void) {
    _pico_guard();
    return G.layer->pencil.shape.style;
}

int pico_get_aids (void) {
    _pico_guard();
    return G.flags.aids;
}

int pico_get_expert (int* fps) {
    _pico_guard();
    if (fps != NULL) {
        *fps = G.expert.fps;
    }
    return G.flags.expert;
}

Pico_Abs_Dim pico_get_image_layer (Pico_Rel_Dim* rel, Pico_Layer* layer) {
    _pico_guard();
    if (rel == NULL) {
        return layer->scene.dim;
    } else if (rel->w==0 || rel->h==0) {
        return _pico_abs_dim(rel, NULL, &layer->scene.dim);
    } else {
        return _pico_abs_dim(rel, NULL, NULL);
    }
}

Pico_Abs_Dim pico_get_image (Pico_Rel_Dim* rel, const char* path) {
    _pico_guard();
    if (rel!=NULL && rel->w!=0 && rel->h!=0) {
        return _pico_abs_dim(rel, NULL, NULL);     // no need to load it
    }
    return pico_get_image_layer(rel, _pico_layer_image_path(path));
}


Pico_Layer* pico_get_layer (void) {
    _pico_guard();
    return G.layer;
}


Uint32 pico_get_now (void) {
    _pico_guard();
    return SDL_GetTicks();
}

Pico_Layer_Effect pico_get_effect (void) {
    _pico_guard();
    return G.layer->effect;
}

unsigned char pico_get_effect_alpha (void) {
    _pico_guard();
    return G.layer->effect.alpha;
}

Pico_Color pico_get_effect_color (void) {
    _pico_guard();
    return G.layer->effect.color;
}

PICO_FLIP pico_get_effect_flip (void) {
    _pico_guard();
    return G.layer->effect.flip;
}

int pico_get_effect_grid (void) {
    _pico_guard();
    return G.layer->effect.grid;
}

Pico_Rot pico_get_effect_rotate (void) {
    _pico_guard();
    return G.layer->effect.rotate;
}

Pico_Abs_Dim pico_get_text (Pico_Rel_Dim* rel, const char* text) {
    _pico_guard();
    if (text[0] == '\0') return (Pico_Abs_Dim){0, 0};

    assert(rel!=NULL && rel->h!=0);
    if (rel->w == 0) {
        // auto-width: report the NATIVE drawn size (same as
        // pico_output_draw_text blits) so measured == drawn. the
        // requested height only picks the ptsize; the box height is the
        // font's content-independent cell (>= requested).
        Pico_Rel_Dim rel_h = { rel->mode, {0, rel->h} };
        int h = _pico_abs_dim(&rel_h, NULL, NULL).h;
        Pico_Layer* layer = _pico_layer_text_fp(h, text);
        Pico_Abs_Dim nat = layer->scene.dim;
        *rel = _pico_rel_dim(nat, rel->mode);
        return nat;
    } else {
        return _pico_abs_dim(rel, NULL, NULL);
    }
}

void pico_get_scene (Pico_Layer_Scene* view) {
    _pico_guard();
    *view = G.layer->scene;
}

Pico_Rel_Rect pico_get_scene_clip (void) {
    _pico_guard();
    return G.layer->scene.clip;
}

Pico_Abs_Dim pico_get_scene_dim (void) {
    _pico_guard();
    return G.layer->scene.dim;
}

Pico_Rel_Rect pico_get_scene_dst (void) {
    _pico_guard();
    return G.layer->scene.dst;
}

PICO_FIT pico_get_scene_fit (void) {
    _pico_guard();
    return G.layer->scene.fit;
}

int pico_get_scene_clear (void) {
    _pico_guard();
    return G.layer->scene.clear;
}

Pico_Rel_Rect pico_get_scene_src (void) {
    _pico_guard();
    return G.layer->scene.src;
}

Pico_Abs_Dim pico_get_scene_tile (void) {
    _pico_guard();
    return G.layer->scene.tile;
}

Pico_App pico_get_app (void) {
    _pico_guard();
    return (Pico_App) {
        .fs    = G.window.pub.fs,
        .show  = SDL_GetWindowFlags(G.window.win) & SDL_WINDOW_SHOWN,
        .title = SDL_GetWindowTitle(G.window.win),
        .screen = pico_get_app_screen(),
        .dim    = { '!', { G.window.layer.scene.dim.w, G.window.layer.scene.dim.h } },
    };
}

Pico_Abs_Dim pico_get_app_dim (void) {
    _pico_guard();
    return G.window.layer.scene.dim;
}

int pico_get_app_fs (void) {
    _pico_guard();
    return G.window.pub.fs;
}

// The size of a display.
Pico_Abs_Dim _pico_screen (int display) {
    SDL_DisplayMode dm;
    pico_assert(0 == SDL_GetCurrentDisplayMode(display, &dm));
    return (Pico_Abs_Dim) { dm.w, dm.h };
}

Pico_Abs_Dim pico_get_app_screen (void) {
    _pico_guard();
    int i = SDL_GetWindowDisplayIndex(G.window.win);
    pico_assert(i >= 0);
    return _pico_screen(i);
}

// The size of the window for `dim`: in pixels ('!'), or a fraction of
// the display ('%'), whose proportion fills a missing w or h; {0,0} for
// a zero dim (no change).
Pico_Abs_Dim _pico_app_dim (Pico_Rel_Dim dim, int display) {
    if (dim.w==0 && dim.h==0) {
        return (Pico_Abs_Dim) { 0, 0 };
    }
    switch (dim.mode) {
        case '!':
            return (Pico_Abs_Dim) { dim.w, dim.h };
        case '%': {
            Pico_Abs_Dim  s = _pico_screen(display);
            Pico_Abs_Rect b = { 0, 0, s.w, s.h };
            return _pico_abs_dim(&dim, &b, &s);
        }
        default:
            assert(0 && "invalid app dim mode: expected '!' or '%'");
            return (Pico_Abs_Dim) { 0, 0 };
    }
}

int pico_get_app_show (void) {
    _pico_guard();
    return SDL_GetWindowFlags(G.window.win) & SDL_WINDOW_SHOWN;
}

const char* pico_get_app_title (void) {
    _pico_guard();
    return SDL_GetWindowTitle(G.window.win);
}

///////////////////////////////////////////////////////////////////////////////
// SET
///////////////////////////////////////////////////////////////////////////////

void pico_set_dim (Pico_Rel_Dim dim) {
    _pico_guard();
    assert(G.window.layer.subs==0 && G.world.subs==0
        && "cannot resize a layer with live sub-layers");
    Pico_Layer* old = _pico_set_layer(&G.window.layer);
    pico_set_scene_dim(dim);
    _pico_set_layer(&G.world);
    pico_set_scene_dim(dim);
    _pico_set_layer(old);
}

void pico_set_pencil (Pico_Layer_Pencil pencil) {
    _pico_guard();
    G.layer->pencil = pencil;
}

void pico_set_pencil_color (Pico_Color color) {
    _pico_guard();
    G.layer->pencil.color = color;
}

void pico_set_pencil_shape (Pico_Pencil_Shape shape) {
    _pico_guard();
    G.layer->pencil.shape = shape;
}

void pico_set_pencil_text (Pico_Pencil_Text text) {
    _pico_guard();
    G.layer->pencil.text = text;
}

void pico_set_pencil_text_font (Pico_Font* font) {
    _pico_guard();
    G.layer->pencil.text.font = font;
}

void pico_set_pencil_text_font_path (const char* path) {
    _pico_guard();
    if (path == NULL) {
        G.layer->pencil.text.font = NULL;
        return;
    }
    int n = strlen("/font/") + strlen(path) + 1;
    char* key = alloca(n);
    snprintf(key, n, "/font/%s", path);
    Pico_Font* font = (Pico_Font*) _pico_cache_get(key);
    if (font == NULL) {
        font = _pico_mem_font_new(1, path);
        _pico_cache_put(key, PICO_CACHE_FONT, font);
    }
    G.layer->pencil.text.font = font;
}

void pico_set_pencil_text_bold (int on) {
    _pico_guard();
    G.layer->pencil.text.bold = !!on;
}

void pico_set_pencil_text_italic (int on) {
    _pico_guard();
    G.layer->pencil.text.italic = !!on;
}

void pico_set_pencil_text_smooth (int on) {
    _pico_guard();
    G.layer->pencil.text.smooth = !!on;
}

void pico_set_pencil_shape_style (PICO_STYLE style) {
    _pico_guard();
    G.layer->pencil.shape.style = style;
}

void pico_set_aids (int on) {
    _pico_guard();
    G.flags.aids = !!on;
}

int pico_set_expert (int on, int fps) {
    _pico_guard();
    assert(fps >= -1);
    G.flags.expert = !!on;
    G.expert.fps = fps;
    {
        if (fps == 0) {
            G.expert.ms = -1;
        } else if (fps == -1) {
            G.expert.ms = 0;
        } else {
            G.expert.ms = 1000 / fps;
        }
        G.expert.t0 = SDL_GetTicks();
    }
    G.world.effect.grid = 0;
    return G.expert.ms;
}

Pico_Layer* pico_set_layer (Pico_Layer* layer) {
    _pico_guard();
    assert(layer!=NULL && "layer required");
    //assert(layer->type!=PICO_LAYER_SUB && "cannot set render target to sub-layer");
    return _pico_set_layer(layer);
}


void pico_set_effect (Pico_Layer_Effect effect) {
    _pico_guard();
    pico_set_effect_alpha (effect.alpha);
    pico_set_effect_color (effect.color);
    pico_set_effect_flip  (effect.flip);
    pico_set_effect_grid  (effect.grid);
    pico_set_effect_rotate(effect.rotate);
}

void pico_set_effect_alpha (unsigned char alpha) {
    _pico_guard();
    G.layer->effect.alpha = alpha;
    _pico_output_present(0);
}

void pico_set_effect_color (Pico_Color color) {
    _pico_guard();
    Pico_Layer* L = G.layer;
    L->effect.color = color;
    // repaint the background of a cascade-clear layer immediately, so its
    // effect color takes effect without an explicit pico_output_clear
    if (L->scene.clear && L->hier.up!=NULL) {
        assert(L->type != PICO_LAYER_SUB); // clear would corrupt parent
        SDL_SetRenderTarget(G.window.ren, L->tex);
        SDL_SetRenderDrawColor(G.window.ren, color.r, color.g, color.b, color.a);
        SDL_RenderClear(G.window.ren);
        SDL_SetRenderTarget(G.window.ren, G.layer->tex);
    }
    _pico_output_present(0);
}

void pico_set_effect_flip (PICO_FLIP flip) {
    _pico_guard();
    G.layer->effect.flip = flip;
    _pico_output_present(0);
}

void pico_set_effect_grid (int on) {
    _pico_guard();
    G.layer->effect.grid = on;
    _pico_output_present(0);
}

void pico_set_effect_rotate (Pico_Rot rotate) {
    _pico_guard();
    G.layer->effect.rotate = rotate;
    _pico_output_present(0);
}

void pico_set_scene (Pico_Layer_Scene view) {
    _pico_guard();
    Pico_Layer* L = G.layer;
    assert(L->subs==0 && "cannot resize a layer with live sub-layers");
    if (L->tex != NULL) {
        SDL_DestroyTexture(L->tex);
    }
    if (L->scene.dim.w!=view.dim.w || L->scene.dim.h!=view.dim.h) {
        _pico_cache_drop_texts();
    }
    L->scene = view;
    L->tex = _pico_tex_create(view.dim);
    pico_output_clear();
    _pico_output_present(0);
}

void pico_set_scene_clip (Pico_Rel_Rect clip) {
    _pico_guard();
    Pico_Layer* L = G.layer;
    L->scene.clip = clip;
    _pico_set_layer(L);
    _pico_output_present(0);
}

// swap the window layer's texture to follow the real window, which
// already has this size (user resize, entering/leaving fullscreen)
void _pico_window_follow (Pico_Abs_Dim di) {
    Pico_Layer* L = &G.window.layer;
    if (L->scene.dim.w==di.w && L->scene.dim.h==di.h) {
        return;
    }
    assert(L->subs==0 && "cannot resize a layer with live sub-layers");
    _pico_cache_drop_texts();
    L->scene.dim = di;
    assert(L->tex != NULL);
    SDL_DestroyTexture(L->tex);
    L->tex = _pico_tex_create(di);
    _pico_output_present(0);
}

// apply an already-resolved abs dim: swap the texture and refresh
static void _apply_scene_dim (Pico_Layer* L, Pico_Abs_Dim di) {
    if (L == &G.window.layer) {
        assert(!G.window.pub.fs && "cannot resize the window in fullscreen");
        SDL_SetWindowSize(G.window.win, di.w, di.h);
        _pico_window_follow(di);
        _pico_output_present(0);
        return;
    }
    assert(L->subs==0 && "cannot resize a layer with live sub-layers");
    if (L->scene.dim.w!=di.w || L->scene.dim.h!=di.h) {
        _pico_cache_drop_texts();
    }
    L->scene.dim = di;
    assert(L->tex != NULL);
    SDL_DestroyTexture(L->tex);
    L->tex = _pico_tex_create(di);
    pico_output_clear();
}

void pico_set_scene_dim (Pico_Rel_Dim dim) {
    _pico_guard();
    assert(dim.mode != '%');
    Pico_Abs_Dim di = _pico_abs_dim(&dim, NULL, NULL);
    _apply_scene_dim(G.layer, di);
}

// joint dim+tile setter (see plans/260710-tiles.md §7); either may be
// NULL. tile-only resolves against the current scene.dim.
void pico_set_scene_dim_tile (const Pico_Rel_Dim* dim, const Pico_Rel_Dim* tile) {
    _pico_guard();
    Pico_Layer* L = G.layer;
    if (dim != NULL) {
        // both / dim-only: '%' forbidden (no parent frame in set.scene)
        assert(dim->mode != '%');
        Pico_Abs_Dim di, ti;
        _pico_resolve_dim_tile(*dim, tile, NULL, &di, &ti);
        _apply_scene_dim(L, di);
        if (tile != NULL) {
            L->scene.tile = ti;
        }
    } else if (tile != NULL) {
        // tile-only: resolve against the current scene.dim
        Pico_Abs_Rect base = { 0, 0, L->scene.dim.w, L->scene.dim.h };
        Pico_Rel_Dim keep = _pico_rel_dim(L->scene.dim, '!');
        Pico_Abs_Dim di, ti;
        _pico_resolve_dim_tile(keep, tile, &base, &di, &ti);
        L->scene.tile = ti;
    }
    _pico_output_present(0);
}

void pico_set_scene_dst (Pico_Rel_Rect dst) {
    _pico_guard();
    // stored raw; resolved lazily at each use (draw + cv/vs walks)
    // with the layer's dim as aspect ratio for w/h==0
    G.layer->scene.dst = dst;
    _pico_output_present(0);
}

void pico_set_scene_fit (PICO_FIT fit) {
    _pico_guard();
    G.layer->scene.fit = fit;
    _pico_output_present(0);
}

void pico_set_scene_clear (int on) {
    _pico_guard();
    Pico_Layer* L = G.layer;
    if (L->scene.clear != on) {
        assert(L != &G.world           && "cannot set clear on world");
        assert(L != &G.window.layer    && "cannot set clear on window");
        assert(L->type!=PICO_LAYER_SUB && "cannot set clear on sub-layer");
    }
    L->scene.clear = on;
}

void pico_set_scene_src (Pico_Rel_Rect src) {
    _pico_guard();
    G.layer->scene.src = src;
    _pico_output_present(0);
}

void pico_set_scene_tile (Pico_Abs_Dim tile) {
    _pico_guard();
    G.layer->scene.tile = tile;
    _pico_output_present(0);
}

void pico_set_app (Pico_App win) {
    _pico_guard();
    // the window cannot be resized in fullscreen: resize it before
    // entering, or after leaving
    if (win.fs) {
        pico_set_app_dim(win.dim);
        pico_set_app_fs(1);
    } else {
        pico_set_app_fs(0);
        pico_set_app_dim(win.dim);
    }
    pico_set_app_show(win.show);
    pico_set_app_title(win.title);
}

// The size of the window only (the dim of the window layer), not of the
// world; a zero dim or the current size changes nothing.
void pico_set_app_dim (Pico_Rel_Dim rel) {
    _pico_guard();
    int i = SDL_GetWindowDisplayIndex(G.window.win);
    pico_assert(i >= 0);
    Pico_Abs_Dim dim = _pico_app_dim(rel, i);
    Pico_Abs_Dim cur = G.window.layer.scene.dim;
    if (dim.w<=0 || dim.h<=0 || (dim.w==cur.w && dim.h==cur.h)) {
        return;
    }
    assert(G.window.layer.subs==0 && "cannot resize a layer with live sub-layers");
    _apply_scene_dim(&G.window.layer, dim);
}

// In fullscreen, the window layer follows the display: its dim is the
// display size, and the previous dim is restored on leave.
void pico_set_app_fs (int fs) {
    _pico_guard();
    if (fs == G.window.pub.fs) {
        return;
    }
    Pico_Abs_Dim di;
    if (fs) {
        G.window.old = G.window.layer.scene.dim;
        if (getenv("PICO_TESTS") != NULL) {
            // a headless display has no window manager to make the
            // window fullscreen: SDL reports the display size, but the
            // real window keeps its size. Resize it by hand first.
            SDL_DisplayMode dm;
            pico_assert(0 == SDL_GetCurrentDisplayMode(0, &dm));
            SDL_SetWindowPosition(G.window.win, 0, 0);
            SDL_SetWindowSize(G.window.win, dm.w, dm.h);
        }
        int ret = SDL_SetWindowFullscreen(G.window.win, SDL_WINDOW_FULLSCREEN_DESKTOP);
        pico_assert(ret == 0);
        G.window.pub.fs = 1;
        pico_input_delay(50);    // TODO: required for some reason
        SDL_GetWindowSize(G.window.win, &di.w, &di.h);
    } else {
        pico_assert(0 == SDL_SetWindowFullscreen(G.window.win, 0));
        G.window.pub.fs = 0;
        di = G.window.old;
        SDL_SetWindowSize(G.window.win, di.w, di.h);
    }
    _pico_window_follow(di);
    _pico_output_present(0);
}

void pico_set_app_show (int on) {
    _pico_guard();
    if (on) {
        SDL_ShowWindow(G.window.win);
        _pico_output_present(0);
    } else {
        SDL_HideWindow(G.window.win);
    }
}

void pico_set_app_title (const char* title) {
    _pico_guard();
    SDL_SetWindowTitle(G.window.win, title);
    _pico_output_present(0);
}


