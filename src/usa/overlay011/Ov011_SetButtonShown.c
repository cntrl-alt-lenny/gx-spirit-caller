#include "../game/ov011_core.h"

void Ov011_SetButtonShown(int button, int shown) {
    Ov000_SetButtonActive(&gOv011_Buttons[button], shown);
    Ov000_ShowButton(&gOv011_Buttons[button], shown);
}

/* Runs and draws the buttons. BUTTON_BACK is only there in an area. */
void Ov011_UpdateButtons(void) {
    MapWork *map = &gOv011_Map;
    u32 i;
    Ov000Button *button = gOv011_Buttons;

    for (i = 0; i < BUTTONS; i++) {
        if (i == BUTTON_BACK) {
            if (map->view == VIEW_ISLAND) {
                Ov011_SetButtonShown(i, 0);
            } else {
                Ov011_SetButtonShown(i, 1);
            }
        }
        if (map->step == STEP_READY && map->menuButton == 0) {
            Ov000_UpdateButton(button);
        }
        Ov000_DrawButton(button);
        button++;
    }
}
