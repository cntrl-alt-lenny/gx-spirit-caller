#include "../game/ov015_core.h"

/* Takes the touch to the next state, calls the callback and adds the sprite. A button counts as
 * touched when the touch starts on it, and as long as it stays there. */
int Ov015_UpdateButton(TouchButton *button, SpriteManager *manager, Sprite **out) {
    int x, y;
    int room = NNS_G2dGetOamManagerOamCapacity(&manager->oam);
    int count = 0;
    int call = 0;

    if (Touch_IsHeld()) {
        Touch_GetPoint(&x, &y);
        if (x >= button->x && x <= button->x + button->width && y >= button->y
            && y <= button->y + button->height) {
            if (button->state == PUSH_UP) {
                if (Touch_IsPressed()) {
                    button->touched = 1;
                }
            } else {
                button->touched = 1;
            }
        }
    }
    switch (button->kind) {
    case BUTTON_PUSH:
        if (button->touched == 1) {
            if (button->state == PUSH_UP && button->callWhen == CALL_ON_TOUCH) {
                call = 1;
            }
            button->state = PUSH_DOWN;
        } else {
            if (button->state == PUSH_DOWN) {
                if (button->callWhen == CALL_ON_RELEASE) {
                    call = 1;
                }
                button->state = PUSH_LET_GO;
            } else {
                button->state = PUSH_UP;
            }
        }
        break;
    case BUTTON_SWITCH:
        if (button->touched == 1) {
            if (button->state == SWITCH_OFF) {
                if (button->callWhen == CALL_ON_TOUCH) {
                    call = 1;
                }
                button->state = SWITCH_TURNS_ON;
            } else if (button->state == SWITCH_ON) {
                if (button->callWhen == CALL_ON_TOUCH) {
                    call = 1;
                }
                button->state = SWITCH_TURNS_OFF;
            }
        } else {
            if (button->state == SWITCH_TURNS_ON) {
                if (button->callWhen == CALL_ON_RELEASE) {
                    call = 1;
                }
                button->state = SWITCH_ON;
            } else if (button->state == SWITCH_TURNS_OFF) {
                if (button->callWhen == CALL_ON_RELEASE) {
                    call = 1;
                }
                button->state = SWITCH_OFF;
            }
        }
        break;
    default:
        break;
    }
    if (call == 1 && button->callWhen > CALL_NEVER) {
        button->callback(button->state);
    }
    button->touched = 0;
    count += Ov015_AddButtonSprite(button, out, &room);
    return count;
}
