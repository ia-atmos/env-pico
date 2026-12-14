#include <string.h>
#include "pico.h"
#include "../check.h"

static int same (const Pico_Color* a, const Pico_Color* b, int n) {
    return memcmp(a, b, n * sizeof(Pico_Color)) == 0;
}

int main (void) {
    pico_open(NULL);
    pico_set_app_title("Pixmap");

    // an image file: decoded, no texture
    Pico_Abs_Dim all;
    Pico_Color* img = pico_get_pixmap_path("../res/open.png", NULL, &all);
    assert(all.w==48 && all.h==48);
    {
        // a region: the top-left quarter
        Pico_Rel_Rect r = { '!', {0,0, 24,24}, PICO_ANCHOR_NW };
        Pico_Abs_Dim d;
        Pico_Color* q = pico_get_pixmap_path("../res/open.png", &r, &d);
        assert(d.w==24 && d.h==24);
        for (int y=0; y<24; y++) {
            assert(same(&q[y*24], &img[y*48], 24));
        }
        free(q);
    }
    {
        // the same region in percent of the image
        Pico_Rel_Rect r = { '%', {0,0, 0.5,0.5}, PICO_ANCHOR_NW };
        Pico_Abs_Dim d;
        free(pico_get_pixmap_path("../res/open.png", &r, &d));
        assert(d.w==24 && d.h==24);
    }
    {
        // the layer of the same image: the same pixels, alpha included
        Pico_Layer* l = pico_layer_image(NULL, "../res/open.png");
        Pico_Abs_Dim d;
        Pico_Color* p = pico_get_pixmap(l, NULL, &d);
        assert(d.w==48 && d.h==48);
        assert(same(p, img, 48*48));
        free(p);
        pico_layer_free(l);
    }

    // a pixmap layer: the round trip gives the same pixels
    {
        Pico_Color px[] = {
            {0xFF,0x00,0x00,0xFF}, {0x00,0xFF,0x00,0xFF}, {0x00,0x00,0xFF,0xFF},
            {0x10,0x20,0x30,0x80}, {0xFF,0xFF,0xFF,0x00}, {0x00,0x00,0x00,0xFF},
        };
        Pico_Layer* l = pico_layer_pixmap(NULL, (Pico_Abs_Dim){3,2}, px);
        Pico_Abs_Dim d;
        Pico_Color* p = pico_get_pixmap(l, NULL, &d);
        assert(d.w==3 && d.h==2);
        assert(same(p, px, 6));
        free(p);
        pico_layer_free(l);
    }

    // the world: what was drawn
    {
        pico_set_effect_color(PICO_COLOR_WHITE);
        pico_set_pencil_color((Pico_Color){0xFF,0x00,0x00,0xFF});
        pico_output_clear();
        pico_output_draw_rect((Pico_Rel_Rect){ '!', {0,0, 2,2}, PICO_ANCHOR_NW });
        Pico_Rel_Rect r = { '!', {0,0, 3,1}, PICO_ANCHOR_NW };
        Pico_Abs_Dim d;
        Pico_Color* p = pico_get_pixmap(pico_layer_world(), &r, &d);
        assert(d.w==3 && d.h==1);
        assert(p[0].r==0xFF && p[0].g==0x00 && p[0].b==0x00);
        assert(p[1].r==0xFF && p[1].g==0x00 && p[1].b==0x00);
        assert(!(p[2].r==0xFF && p[2].g==0x00 && p[2].b==0x00));
        free(p);
    }

    free(img);
    pico_close();
    return 0;
}
