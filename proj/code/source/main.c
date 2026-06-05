#include <stdio.h>
#include <stdlib.h>

#include "int.h"
#include "rtc.h"
#include "timer.h"
#include "keyboard.h"
#include "mouse.h"
#include "graphics.h"
#include "utils.h"

#include "controller/state.h"
#include "assets/assets.h"
#include "model/menu.h"
#include "model/level.h"
#include "model/leaderboard.h"
#include "model/name_input.h"
#include "model/pause.h"

#include "serial_port.h"

// Game Configurations
#define GAME_FPS             60
#define INITIAL_MOUSE_X      400
#define INITIAL_MOUSE_Y      300

// Interrupts Status
#define INT_STATUS_READY     0xFF

int(proj_main_loop)(int argc, char* argv[]) {
    IntData *int_data = get_int_data();
    TimerData *timer_data = get_timer_data();
    KeyboardData *kbd_data = get_kbd_data();
    MouseData *mouse_data = get_mouse_data();
    GraphicsData *graphics_data = get_graphics_data();

    mouse_enable_data_reporting();

    if (timer_set_frequency(0, GAME_FPS) != 0) {
        return 1;
    }
    
    if (timer_subscribe_int(&timer_data->bit_no) != 0) {
        return 1;
    }
    if (kbd_subscribe_int(&kbd_data->bit_no) != 0) {
        return 1;
    }
    if (mouse_subscribe_int(&mouse_data->bit_no) != 0) {
        return 1;
    }

    bit_no_to_irq_set(&timer_data->irq_set, timer_data->bit_no);
    bit_no_to_irq_set(&kbd_data->irq_set, kbd_data->bit_no);
    bit_no_to_irq_set(&mouse_data->irq_set, mouse_data->bit_no);

    uint32_t sp_irq_set = BIT(get_sp_data()->hook_id);
    setup_sp();
    
    GameState *gs = get_game_state();
    gs->current_state = MENU;
    gs->running = 1;
    gs->mouse_x = INITIAL_MOUSE_X;
    gs->mouse_y = INITIAL_MOUSE_Y;

    graphics_data->mode = VBE_MODE_4;
    access_vram();
    set_graphics_mode(graphics_data->mode);

    load_all_assets();
    leaderboard_load();

    while (gs->running != 0) {
        switch (int_data->r = get_irq_set(&int_data->irq_set)) {
            case INT_STATUS_READY: {
                // READY
                if (int_data->irq_set & sp_irq_set) {
                    sp_ih();                      
                    process_serial_port_data();
                }

                handle_timer_int_cb(timer_cb, (UserData) gs, &int_data->irq_set, &timer_data->irq_set);
                handle_kbd_int_cb(kbd_cb, (UserData) gs, &int_data->irq_set, &kbd_data->irq_set);
                handle_mouse_int_cb(mouse_cb, (UserData) gs, &int_data->irq_set, &mouse_data->irq_set);
                
                if (gs->current_state == EXIT) {
                    gs->running = 0;
                }
                else if (int_data->irq_set & timer_data->irq_set) {
                    switch (gs->current_state) {
                        case MENU:
                            clear_double_buffer();
                            draw_menu();
                            copy_buffer_to_vram();
                            break;
                        case LEVEL:
                            clear_double_buffer();
                            draw_level(level_get_selected(), gs->mouse_x, gs->mouse_y);
                            copy_buffer_to_vram();
                            break;
                        case NAME_INPUT:
                            clear_double_buffer();
                            draw_name_input(get_level_state()->score);
                            copy_buffer_to_vram();
                            break;
                        case LEADERBOARD:
                            clear_double_buffer();
                            draw_leaderboard();
                            copy_buffer_to_vram();
                            break;
                        case PAUSE:
                            clear_double_buffer();
                            draw_pause(pause_get_selected());
                            copy_buffer_to_vram();
                            break;
                        default:
                            break;
                    }
                }
            } break;

            case 0: {
                // NOT READY
                // do nothing
            } break;

            default: {
                // ERROR
                printf("driver_receive failed with: %d", int_data->r);
            }
        }
    }

    timer_unsubscribe_int();
    kbd_unsubscribe_int();
    mouse_unsubscribe_int();
    sp_unsubscribe_int();

    mouse_disable_data_reporting();

    if (graphics_data->double_buffer != NULL) {
        free(graphics_data->double_buffer);
        graphics_data->double_buffer = NULL;
    }

    vg_exit();

    return 0;
}

int main(int argc, char* argv[]) {
    // sets the language of LCF messages (can be either EN-US or PT-PT)
    lcf_set_language("EN-US");

    // enables to log function invocations that are being "wrapped" by LCF
    // [comment this out if you don't want/need it]
    lcf_trace_calls("/home/lcom/labs/shared/proj/code/trace.txt");

    // enables to save the output of printf function calls on a file
    // [comment this out if you don't want/need it]
    lcf_log_output("/home/lcom/labs/shared/proj/code/output.txt");

    // handles control over to LCF
    // [LCF handles command line arguments and invokes the right function]
    if (lcf_start(argc, argv))
        return 1;

    // LCF clean up tasks
    // [must be the last statement before return]
    lcf_cleanup();

    return 0;
}
