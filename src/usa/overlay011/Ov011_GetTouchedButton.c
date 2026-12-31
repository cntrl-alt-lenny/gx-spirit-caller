#include "../game/ov011_core.h"

/* The button that is pressed or chosen, or 0. */
Ov000Button *Ov011_GetTouchedButton(void) {
    Ov000Button *button = gOv011_Map.buttons;
    int i;

    for (i = 0; i < BUTTONS; i++) {
        if (Ov000_IsButtonPressed(button) || Ov000_IsPenOnButton(button)
                || Ov000_IsButtonChosen(button)) {
            return button;
        }
        button++;
    }
    return 0;
}

/* No button is chosen any more. */
void Ov011_ResetButtons(void) {
    MapWork *map = &gOv011_Map;
    Ov000Button *button = gOv011_Map.buttons;
    int i;

    for (i = 0; i < BUTTONS; i++) {
        Ov000_ClearButtonChosen(button);
        Ov000_SetButtonState(button, 0);
        button++;
    }
    map->busy = 0;
}

/* mode: as for SpriteList_AddCell. FRAME_RUNNING lets the animation run. */
void Ov011_AddButtonSprites(int animation, int frame, int priority, int order, int *position,
        int mode) {
    CellAnimation *sprite = gOv011_Map.buttonSprites[animation];

    if (frame != FRAME_RUNNING) {
        CellAnimation_SetFrame(sprite, frame);
    }
    SpriteList_AddCell(ENGINE_MAIN, sprite->cell, position, 0, 0, 0, order, priority, 0x2000, 0x40, mode,
        0);
    if (frame != FRAME_RUNNING) {
        return;
    }
    CellAnimation_SetActive(sprite, 1);
    NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
}

/* A pressed button has another frame, and a chosen one a frame around it that blinks. */
int Ov011_DrawButton(Ov000Button *button) {
    int position[2];
    u16 frame = button->frame;
    int pressed;

    position[0] = FX(button->x);
    position[1] = FX(button->y);
    pressed = 0;
    if (button->state == BUTTON_PRESSED) {
        pressed = 1;
    }
    if (pressed) {
        Ov011_AddButtonSprites(button->animation, frame + 1, 2, 16, position, 0);
    } else {
        Ov011_AddButtonSprites(button->animation, frame, 2, 16, position, 0);
    }
    if (Ov000_IsButtonChosen(button)) {
        /* The button at the left is wider than the others. */
        Ov011_AddButtonSprites((button->animation != 0) + ANIMATION_CHOSEN_BUTTON,
            FRAME_RUNNING, 2, 16, position, 0);
    }
    return 0;
}
