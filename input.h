#ifndef INPUT_H
#define INPUT_H

#include <SDL.h>
#include "body.h"
#include "render.h"

typedef struct {
    int mouse_x, mouse_y;
    int mouse_down_x, mouse_down_y;
    int left_button_down;
    int dragging;
    int quit;
    int paused;
    int show_energy;
    int reset_requested;
} InputState;

void input_init(InputState* state);
void input_handle_events(InputState* state, RenderContext* render_ctx, Body** bodies, int* body_count, int* capacity);

#endif
