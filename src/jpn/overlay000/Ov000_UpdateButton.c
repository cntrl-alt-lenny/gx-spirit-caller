#include "../game/ov000_core.h"

void Ov000_UpdateButton(Ov000Button *button) {
    int x, y;
    int hit = 0;

    if (!button->active) {
        button->penOn = 0;
        return;
    }
    Touch_GetPoint(&x, &y);
    if (Touch_IsHeld() || Touch_IsReleased()) {
        int height = button->height;

        if (!height) {
            int radius = button->width >> 1;
            int dy = y - (button->y + radius);
            int dx = x - (button->x + radius);

            if (dx * dx + dy * dy < radius * radius) {
                hit = 1;
            }
        } else {
            if ((u32)x > button->x && (u32)x < button->x + button->width && (u32)y > button->y
                && (u32)y < button->y + height) {
                hit = 1;
            }
        }
    }
    if (hit) {
        if (Touch_IsPressed()) {
            button->held = 1;
            button->penOn = 1;
        }
        if (!button->held) {
            return;
        }
        if (Touch_IsHeld()) {
            button->state = BUTTON_PRESSED;
            return;
        }
        if (Touch_IsReleased()) {
            button->chosen = 1;
            button->state = BUTTON_IDLE;
        }
    } else {
        if (!Touch_IsHeld() || button->cleared) {
            button->state = BUTTON_IDLE;
            button->held = 0;
            button->cleared = 0;
        }
        button->penOn = 0;
    }
}
