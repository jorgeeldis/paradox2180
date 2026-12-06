/**
 * Paradox 2180 - PC simulator (LVGL + SDL2)
 *
 * Mouse = touchscreen.  Keyboard shortcuts:
 *   1 2 3 4  -> R G B W quick buttons (photo, flashlight, talk, hub)
 *   F1       -> hazard detected          F2 -> device picked up (anti-theft)
 *   F3       -> fall detected            F4 -> heat spike (climate alert)
 *   F5       -> bump on the table        Esc -> quit
 */
#include <stdio.h>
#include <stdlib.h>
#define SDL_MAIN_HANDLED
#include <SDL.h>
#include "lvgl.h"
#include "../ui/ui.h"
#include "sim_data.h"

static void keys_tick(lv_timer_t *t)
{
    (void)t;
    static const SDL_Scancode K[] = {
        SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3, SDL_SCANCODE_4,
        SDL_SCANCODE_F1, SDL_SCANCODE_F2, SDL_SCANCODE_F3, SDL_SCANCODE_F4, SDL_SCANCODE_F5, SDL_SCANCODE_ESCAPE,
    };
    static bool prev[sizeof K / sizeof *K];
    const Uint8 *ks = SDL_GetKeyboardState(NULL);
    for (size_t i = 0; i < sizeof K / sizeof *K; i++) {
        bool down = ks[K[i]] != 0;
        if (down && !prev[i]) {
            switch (i) {
            case 0: case 1: case 2: case 3: ui_button_pressed((ui_btn_t)i); break;
            case 4: sim_hazard_burst(); break;
            case 5: ui_guard_pickup(); break;
            case 6: ui_fall_detected(); break;
            case 7: sim_heat_spike(); break;
            case 8: ui_guard_bump(); break;
            case 9: exit(0);
            }
        }
        prev[i] = down;
    }
}

int main(int argc, char **argv)
{
    (void)argc; (void)argv;
    SDL_SetMainReady();
    lv_init();
    lv_display_t *disp = lv_sdl_window_create(800, 480);
    lv_sdl_window_set_title(disp, "Paradox 2180 - simulator");
    lv_sdl_mouse_create();

    ui_init();
    sim_data_init();
    lv_timer_create(keys_tick, 30, NULL);

    printf("Paradox 2180 simulator\n"
           "  1-4: R G B W buttons   F1 hazard   F2 pick-up   F3 fall   F4 heat spike   F5 bump   Esc quit\n");

    while (1) {
        uint32_t wait = lv_timer_handler();
        SDL_Delay(wait < 5 ? wait : 5);
    }
    return 0;
}
