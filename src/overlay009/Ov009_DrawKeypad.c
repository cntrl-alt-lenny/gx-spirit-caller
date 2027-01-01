#include "game/ov009_core.h"

/* Cells of pw_sita. All but the last two have a second one for the pen on it; "Erase all" has
 * two for each language. */
enum {
    CELL_OK_JAPANESE = 24, CELL_ERASE_ALL_JAPANESE = 26,
    CELL_OK = 28, CELL_ERASE_ALL = 28,
    CELL_PAGE = 40, CELL_BACK = 42, CELL_MONEY_ICON = 44, CELL_MONEY_BOX
};

/* attr2: the digits of /Getpack/obj_num_dp, then "DP"; and /Password/cursor_sita in palette 1. */
#define TILE_NUMBER 0x800
#define TILE_DP 0x80a
#define CURSOR_KEY 0x100c
#define CURSOR_LARGE 0x101c         /* the upper edge, also the lower one; two pieces are inside */
#define CURSOR_LARGE_LEFT 0x101e
#define CURSOR_LARGE_RIGHT 0x101f

static inline void drawCell(Keypad *keypad, int cell, int *place, int list, int priority) {
    SpriteList_AddCell(ENGINE_SUB, CELL(keypad, cell), place, 0, 0, 0, list, priority, 0x2200, 0,
        0, 0);
}

/* The DS indexes across separately labelled objects at 12-byte intervals. Compute the
 * address as an integer so the digit array itself is never indexed past its end. */
static inline Button *buttonAt(int index, Button *base) {
    return (Button *)((int)base + index * (int)sizeof(Button));
}

/* Draws the cursor, the buttons and the player's money. */
int Ov009_DrawKeypad(Keypad *keypad) {
    int place[2];
    Sprite sprite;
    Ov009CursorColours colours = gOv009_CursorColours;
    int index, address;
    Button *button;
    u16 *picture;                   /* a Button, but the original reads it as numbers */
    int i, touched, language, x, money;
    int buttonX, buttonY;

    if (keypad->step == STEP_TYPE && Touch_IsHeldRaw() == 0) {
        /* Ov009_GetKeyCode gives no key while besideKeys is set, but the cursor stays on the last
         * one. */
        if (keypad->besideKeys != 0) {
            keypad->besideKeys = 0;
            if ((Ov009_GetKeyCode(keypad) & 15) != (KEY_CODE_EMPTY & 15)) {
                index = Ov009_GetKeyCode(keypad) & 15;
                address = (int)gOv009_Buttons;
            } else {
                index = keypad->row + BUTTON_CURSOR;
                address = (int)gOv009_Buttons;
            }
            address += index * (int)sizeof(Button);
            keypad->besideKeys = 1;
        } else {
            if ((Ov009_GetKeyCode(keypad) & 15) != (KEY_CODE_EMPTY & 15)) {
                address = (int)gOv009_Buttons +
                        (Ov009_GetKeyCode(keypad) & 15) * (int)sizeof(Button);
            } else {
                address = (int)gOv009_Buttons + (keypad->row + BUTTON_CURSOR) * (int)sizeof(Button);
            }
        }
        button = (Button *)address;
        buttonX = button->x;
        buttonY = button->y;
        place[0] = buttonX - 4;
        place[1] = buttonY - 4;
        if (keypad->column > 0) {
            sprite.attr01 = ATTR01_X(buttonX - 4) | (ATTR01_Y(buttonY - 4) | ATTR01_64X64);
            sprite.attr2 = CURSOR_KEY;
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
        } else if (keypad->row <= 1) {
            /* The large button: its cursor has four parts. */
            sprite.attr01 = ATTR01_X(buttonX - 4)
                | (ATTR01_Y(buttonY - 4) | ATTR01_64X32);
            sprite.attr2 = CURSOR_LARGE;
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
            sprite.attr01 = ATTR01_X(place[0]) | ATTR01_Y(place[1] + 30);
            sprite.attr2 = CURSOR_LARGE_LEFT;
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
            sprite.attr01 = ATTR01_X(place[0] + 32)
                | (ATTR01_Y(place[1] + 30) | ATTR01_32X8);
            sprite.attr2 = CURSOR_LARGE_RIGHT;
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
            sprite.attr01 = ATTR01_X(place[0])
                | (ATTR01_Y(place[1] + 38) | ATTR01_64X32);
            sprite.attr01 |= ATTR01_FLIP_Y;
            sprite.attr2 = CURSOR_LARGE;
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
        } else {
            sprite.attr01 = ATTR01_X(buttonX - 4) | (ATTR01_Y(buttonY - 4) | ATTR01_64X64);
            sprite.attr2 = CURSOR_LARGE;
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
        }
        Ov009_PulseColours(keypad, DB_OBJ_PALETTE(1) + 11, colours.colours, 5, 0x00600100);
    }

    for (i = 0; i < KEYS; i++) {
        button = buttonAt(i, gOv009_Buttons);
        place[0] = FX(button->x + 1);
        place[1] = FX(button->y + 1);
        touched = keypad->step != STEP_TYPE ? 0 : Ov009_IsButtonTouched(keypad, button);
        drawCell(keypad, touched + i * 2, place, button->list, button->priority);
    }

    button = &gOv009_OkButton;
    language = gSave.language;
    place[0] = FX(button->x + 1);
    place[1] = FX(button->y + 1);
    touched = keypad->step != STEP_TYPE ? 0 : Ov009_IsButtonTouched(keypad, button);
    if (language == LANGUAGE_JAPANESE) {
        drawCell(keypad, touched + CELL_OK_JAPANESE, place, button->list, button->priority);
    } else {
        drawCell(keypad, touched + CELL_OK, place, button->list, button->priority);
    }

    button = &gOv009_EraseAllButton;
    place[0] = FX(button->x + 1);
    place[1] = FX(button->y + 1);
    touched = keypad->step != STEP_TYPE ? 0 : Ov009_IsButtonTouched(keypad, button);
    if (language == LANGUAGE_JAPANESE) {
        drawCell(keypad, touched + CELL_ERASE_ALL_JAPANESE, place, button->list,
            button->priority);
    } else {
        drawCell(keypad, touched + (language + CELL_ERASE_ALL / 2) * 2, place, button->list,
            button->priority);
    }

    button = &gOv009_BackButton;
    place[0] = FX(button->x);
    place[1] = FX(button->y);
    touched = keypad->step != STEP_TYPE ? 0 : Ov009_IsButtonTouched(keypad, button);
    drawCell(keypad, touched + CELL_BACK, place, button->list, button->priority);

    picture = (u16 *)&gOv009_MoneyIcon;
    place[0] = FX(picture[0]);
    place[1] = FX(picture[1]);
    drawCell(keypad, CELL_MONEY_ICON, place, picture[5], picture[4]);
    picture = (u16 *)&gOv009_MoneyBox;
    place[0] = FX(picture[0]);
    place[1] = FX(picture[1]);
    drawCell(keypad, CELL_MONEY_BOX, place, picture[5], picture[4]);

    x = 228;
    sprite.attr01 = ATTR01_X(x) | (ATTR01_16X16 | ATTR01_Y(2));
    sprite.attr2 = TILE_DP;
    MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
    money = gSave.points;
    x -= 14;
    do {
        sprite.attr01 = ATTR01_X(x) | (ATTR01_16X16 | ATTR01_Y(2));
        sprite.attr2 = (money % 10) | TILE_NUMBER;
        MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
        money /= 10;
        x -= 11;
    } while (money > 0);

    if (CardText_HasMore() != 0) {
        button = &gOv009_PageButton;
        place[0] = FX(button->x);
        place[1] = FX(button->y);
        touched = keypad->step != STEP_RESULT ? 0 : Ov009_IsButtonTouched(keypad, button);
        drawCell(keypad, touched + CELL_PAGE, place, button->list, button->priority);
    }
    return 1;
}
