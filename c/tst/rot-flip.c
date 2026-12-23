#include "pico.h"
#include "../check.h"

int main (void) {
    pico_open(NULL);
    pico_set_app_title("Rotate / Flip");
    pico_set_effect_color((Pico_Color){0xFF,0xFF,0xFF, 0xFF});

    // Create a layer from image for rotation/flip tests
    Pico_Layer* img = pico_layer_image(NULL, "../res/open.png");

    // ROTATION - center anchor
    {
        puts("rotate 0 degrees (no rotation)");
        pico_output_clear();
        Pico_Layer* old = pico_set_layer(img);
        Pico_Rot rot = {0, PICO_ANCHOR_C};
        pico_set_effect_rotate(rot);
        pico_set_layer(old);
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        pico_output_draw_layer(img, &r);
        _pico_check("rot-flip-01");
    }
    {
        puts("rotate 45 degrees");
        pico_output_clear();
        Pico_Layer* old = pico_set_layer(img);
        Pico_Rot rot = {45, PICO_ANCHOR_C};
        pico_set_effect_rotate(rot);
        pico_set_layer(old);
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        pico_output_draw_layer(img, &r);
        _pico_check("rot-flip-02");
    }
    {
        puts("rotate 90 degrees");
        pico_output_clear();
        Pico_Layer* old = pico_set_layer(img);
        Pico_Rot rot = {90, PICO_ANCHOR_C};
        pico_set_effect_rotate(rot);
        pico_set_layer(old);
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        pico_output_draw_layer(img, &r);
        _pico_check("rot-flip-03");
    }
    {
        puts("rotate 180 degrees");
        pico_output_clear();
        Pico_Layer* old = pico_set_layer(img);
        Pico_Rot rot = {180, PICO_ANCHOR_C};
        pico_set_effect_rotate(rot);
        pico_set_layer(old);
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        pico_output_draw_layer(img, &r);
        _pico_check("rot-flip-04");
    }

    // ROTATION - corner anchor (NW)
    {
        puts("rotate 45 degrees, anchor NW");
        pico_output_clear();
        Pico_Layer* old = pico_set_layer(img);
        Pico_Rot rot = {45, PICO_ANCHOR_NW};
        pico_set_effect_rotate(rot);
        pico_set_layer(old);
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        pico_output_draw_layer(img, &r);
        _pico_check("rot-flip-05");
    }

    // Reset rotation for flip tests
    {
        Pico_Layer* old = pico_set_layer(img);
        Pico_Rot rot = {0, PICO_ANCHOR_C};
        pico_set_effect_rotate(rot);
        pico_set_layer(old);
    }

    // FLIP - horizontal
    {
        puts("flip horizontal");
        pico_output_clear();
        Pico_Layer* old = pico_set_layer(img);
        PICO_FLIP flip = PICO_FLIP_HORIZONTAL;
        pico_set_effect_flip(flip);
        pico_set_layer(old);
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        pico_output_draw_layer(img, &r);
        _pico_check("rot-flip-06");
    }
    {
        puts("flip vertical");
        pico_output_clear();
        Pico_Layer* old = pico_set_layer(img);
        PICO_FLIP flip = PICO_FLIP_VERTICAL;
        pico_set_effect_flip(flip);
        pico_set_layer(old);
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        pico_output_draw_layer(img, &r);
        _pico_check("rot-flip-07");
    }
    {
        puts("flip both");
        pico_output_clear();
        Pico_Layer* old = pico_set_layer(img);
        PICO_FLIP flip = PICO_FLIP_BOTH;
        pico_set_effect_flip(flip);
        pico_set_layer(old);
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        pico_output_draw_layer(img, &r);
        _pico_check("rot-flip-08");
    }

    // COMBINED - rotate + flip
    {
        puts("rotate 45 + flip horizontal");
        pico_output_clear();
        Pico_Layer* old = pico_set_layer(img);
        Pico_Rot rot = {45, PICO_ANCHOR_C};
        PICO_FLIP flip = PICO_FLIP_HORIZONTAL;
        pico_set_effect_rotate(rot); pico_set_effect_flip(flip);
        pico_set_layer(old);
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        pico_output_draw_layer(img, &r);
        _pico_check("rot-flip-09");
    }

    // ANIMATED ROTATION - center anchor (default)
    {
        puts("animated rotation - center anchor");
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        for (int angle = 0; angle < 360; angle += 5) {
            pico_output_clear();
            Pico_Layer* old = pico_set_layer(img);
            Pico_Rot rot = {angle, PICO_ANCHOR_C};
            pico_set_effect_rotate(rot);
            pico_set_layer(old);
            pico_output_draw_layer(img, &r);
            if (angle == 180) {
                _pico_check("rot-flip-10");
            }
            pico_input_delay(10);
        }
    }

    // ANIMATED ROTATION - anchor outside (1.1, 1.1)
    {
        puts("animated rotation - anchor outside (1.1, 1.1)");
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        for (int angle = 0; angle < 360; angle += 5) {
            pico_output_clear();
            Pico_Layer* old = pico_set_layer(img);
            Pico_Rot rot = {angle, {1.1, 1.1}};
            pico_set_effect_rotate(rot);
            pico_set_layer(old);
            pico_output_draw_layer(img, &r);
            if (angle == 180) {
                _pico_check("rot-flip-11");
            }
            pico_input_delay(10);
        }
    }

    // ANIMATED ROTATION - anchor negative (-0.1, -0.1)
    {
        puts("animated rotation - anchor negative (-0.1, -0.1)");
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        for (int angle = 0; angle < 360; angle += 5) {
            pico_output_clear();
            Pico_Layer* old = pico_set_layer(img);
            Pico_Rot rot = {angle, {-0.1, -0.1}};
            pico_set_effect_rotate(rot);
            pico_set_layer(old);
            pico_output_draw_layer(img, &r);
            if (angle == 180) {
                _pico_check("rot-flip-12");
            }
            pico_input_delay(10);
        }
    }

    // OUT OF THE BOUNDS - the part that is out is taken after the rotation/flip
    {
        puts("rotate 90 degrees, half out at the right");
        pico_output_clear();
        Pico_Layer* old = pico_set_layer(img);
        pico_set_effect_rotate((Pico_Rot){90, PICO_ANCHOR_C});
        pico_set_effect_flip(PICO_FLIP_NONE);
        pico_set_layer(old);
        Pico_Rel_Rect r = {'!', {100, 50, 48, 48}, PICO_ANCHOR_C};
        pico_output_draw_layer(img, &r);
        _pico_check("rot-flip-13");
    }
    {
        puts("flip horizontal, half out at the right");
        pico_output_clear();
        Pico_Layer* old = pico_set_layer(img);
        pico_set_effect_rotate((Pico_Rot){0, PICO_ANCHOR_C});
        pico_set_effect_flip(PICO_FLIP_HORIZONTAL);
        pico_set_layer(old);
        Pico_Rel_Rect r = {'!', {100, 50, 48, 48}, PICO_ANCHOR_C};
        pico_output_draw_layer(img, &r);
        _pico_check("rot-flip-14");
    }

    // SRC OUT OF THE LAYER - the empty part of src turns/flips with the rest:
    // src starts at the middle, so that its right half is out of the layer
    {
        Pico_Layer* old = pico_set_layer(img);
        pico_set_scene_src((Pico_Rel_Rect){'%', {0.5, 0, 1, 1}, PICO_ANCHOR_NW});
        pico_set_layer(old);
        Pico_Rel_Rect r = {'!', {50, 50, 48, 48}, PICO_ANCHOR_C};
        struct { const char* msg; int angle; PICO_FLIP flip; const char* chk; } T[] = {
            { "src out, plain",               0, PICO_FLIP_NONE,       "rot-flip-15" },
            { "src out, rotate 90 degrees",  90, PICO_FLIP_NONE,       "rot-flip-16" },
            { "src out, flip horizontal",     0, PICO_FLIP_HORIZONTAL, "rot-flip-17" },
            { "src out, rotate 90 and flip", 90, PICO_FLIP_HORIZONTAL, "rot-flip-18" },
        };
        for (int i=0; i<4; i++) {
            puts(T[i].msg);
            pico_output_clear();
            old = pico_set_layer(img);
            pico_set_effect_rotate((Pico_Rot){T[i].angle, PICO_ANCHOR_C});
            pico_set_effect_flip(T[i].flip);
            pico_set_layer(old);
            pico_output_draw_layer(img, &r);
            _pico_check(T[i].chk);
        }
    }

    pico_layer_free(img);
    pico_close();
    return 0;
}
