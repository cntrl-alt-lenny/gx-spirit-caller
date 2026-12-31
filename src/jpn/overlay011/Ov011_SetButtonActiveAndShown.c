#include "../game/ov011_core.h"

void Ov011_SetButtonActiveAndShown(int button, int activeAndShown) {
    Ov000_SetButtonActive(&gOv011_Map.buttons[button], activeAndShown);
    Ov000_ShowButton(&gOv011_Map.buttons[button], activeAndShown);
}

/* Runs and draws the buttons. BUTTON_BACK is only there in an area. */
void Ov011_UpdateButtons(void) {
    MapWork *map = &gOv011_Map;
    u32 i;
    Ov000Button *button = gOv011_Map.buttons;

    for (i = 0; i < BUTTONS; i++) {
        if (i == BUTTON_BACK) {
            if (map->view == VIEW_ISLAND) {
                Ov011_SetButtonActiveAndShown(i, 0);
            } else {
                Ov011_SetButtonActiveAndShown(i, 1);
            }
        }
        if (map->step == STEP_READY && map->menuButton == 0) {
            Ov000_UpdateButton(button);
        }
        Ov000_DrawButton(button);
        button++;
    }
}
