#ifndef _LCOM_PAUSE_H_
#define _LCOM_PAUSE_H_

typedef enum {
    PAUSE_CONTINUE = 0,
    PAUSE_MENU,
    PAUSE_OPTION_COUNT
} PauseOption;

PauseOption pause_get_selected();

void pause_move_up();
void pause_move_down();

void draw_pause(PauseOption selected);

#endif
