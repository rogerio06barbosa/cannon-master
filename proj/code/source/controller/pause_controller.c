#include "model/pause.h"
#include "model/font.h"
#include "assets/assets.h"
#include "controller/pause_controller.h"

void pause_move_up() {
    PauseOption selected = pause_get_selected();

    if (selected == 0)
        selected = PAUSE_OPTION_COUNT - 1;
    else
        selected--;
}

void pause_move_down() {
    PauseOption selected = pause_get_selected();

    selected = (selected + 1) % PAUSE_OPTION_COUNT;
}
