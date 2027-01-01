#include "game/ov004_values.h"
#include "game/ov004_cursor_moves.h"
#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

const UiPoint gOv004_FunctionKeyCorners[KEYBOARD_FUNCTION_KEYS] = {
    { 4, 103 }, { 4, 125 }, { 4, 147 }, { 220, 81 }
};

const UiPoint gOv004_FunctionKeySizes[KEYBOARD_FUNCTION_KEYS] = {
    { 27, 18 }, { 32, 18 }, { 40, 18 }, { 32, 18 }
};

const UiPoint gOv004_KeyCorners[KEYBOARD_CHAR_KEYS] = {
    {4, 81}, {22, 81}, {40, 81}, {58, 81},
    {76, 81}, {94, 81}, {112, 81}, {130, 81},
    {148, 81}, {166, 81}, {184, 81}, {202, 81},
    {32, 103}, {50, 103}, {68, 103}, {86, 103},
    {104, 103}, {122, 103}, {140, 103}, {158, 103},
    {176, 103}, {194, 103}, {212, 103}, {230, 103},
    {37, 125}, {55, 125}, {73, 125}, {91, 125},
    {109, 125}, {127, 125}, {145, 125}, {163, 125},
    {181, 125}, {199, 125}, {217, 125}, {235, 125},
    {45, 147}, {63, 147}, {81, 147}, {99, 147},
    {117, 147}, {135, 147}, {153, 147}, {171, 147},
    {189, 147}, {207, 147}, {225, 147},
};

const UiPoint gOv004_KeyboardCursorPositions[] = {
    { 2, 79 },
    { 20, 79 },
    { 38, 79 },
    { 56, 79 },
    { 74, 79 },
    { 92, 79 },
    { 110, 79 },
    { 128, 79 },
    { 146, 79 },
    { 164, 79 },
    { 182, 79 },
    { 200, 79 },
    { 30, 101 },
    { 48, 101 },
    { 66, 101 },
    { 84, 101 },
    { 102, 101 },
    { 120, 101 },
    { 138, 101 },
    { 156, 101 },
    { 174, 101 },
    { 192, 101 },
    { 210, 101 },
    { 228, 101 },
    { 35, 123 },
    { 53, 123 },
    { 71, 123 },
    { 89, 123 },
    { 107, 123 },
    { 125, 123 },
    { 143, 123 },
    { 161, 123 },
    { 179, 123 },
    { 197, 123 },
    { 215, 123 },
    { 233, 123 },
    { 43, 145 },
    { 61, 145 },
    { 79, 145 },
    { 97, 145 },
    { 115, 145 },
    { 133, 145 },
    { 151, 145 },
    { 169, 145 },
    { 187, 145 },
    { 205, 145 },
    { 223, 145 },
    { 2, 101 },
    { 2, 123 },
    { 2, 145 },
    { 218, 79 },
    { 2, 168 },
    { 130, 168 },
};

/* Stylus release on the on-screen keyboard. The key under the stylus is pressed only if it is the
 * one first touched. */
void Ov004_HandleKeyReleased(void) {
    UiRect rect;
    const UiPoint *size;
    const UiPoint *pos;
    int i;

    gOv004_Keyboard->typed = 0;
    if (!Ov004_IsRectReleased(&gOv004_WholeScreen)) {
        return;
    }

    for (i = 0; i < KEYBOARD_CHAR_KEYS; i++) {
        Ov004_MakeRect(&gOv004_KeyCorners[i], &gOv004_KeySize, &rect);
        if (Ov004_IsRectReleased(&rect)) {
            if (gOv004_Keyboard->touchedKey != i) {
                return;
            }
            gOv004_Keyboard->typed = gOv004_KeyboardCodes[gOv004_Keyboard->layout][i];
            if (gOv004_Keyboard->layout == KEYBOARD_SHIFTED) {
                Ov004_SetKeyboardLayout(KEYBOARD_PLAIN);
            }
            gOv004_Keyboard->selectedKey = i;
            Ov004_ShowKeyboardCursor();
            return;
        }
    }

    /* The first two of the four wide keys switch the page and come last. */
    size = &gOv004_FunctionKeySizes[KEY_SPACE - KEY_CAPS];
    pos = &gOv004_FunctionKeyCorners[KEY_SPACE - KEY_CAPS];
    for (i = KEY_SPACE - KEY_CAPS; i < KEYBOARD_FUNCTION_KEYS; i++, size++, pos++) {
        Ov004_MakeRect(pos, size, &rect);
        if (Ov004_IsRectReleased(&rect)) {
            if (gOv004_Keyboard->touchedKey != i + KEY_CAPS) {
                return;
            }
            gOv004_Keyboard->typed = gOv004_FunctionKeyCodes[i];
            if (gOv004_Keyboard->layout == KEYBOARD_SHIFTED) {
                Ov004_SetKeyboardLayout(KEYBOARD_PLAIN);
            }
            gOv004_Keyboard->selectedKey = i + KEY_CAPS;
            Ov004_ShowKeyboardCursor();
            return;
        }
    }

    for (i = 0; i < KEYBOARD_BUTTONS; i++) {
        Ov004_MakeRect(&gOv004_KeyboardButtonCorners[i], &gOv004_KeyboardButtonSize, &rect);
        if (Ov004_IsRectReleased(&rect)) {
            if (gOv004_Keyboard->touchedKey != i + KEY_BUTTONS) {
                return;
            }
            gOv004_Keyboard->typed = gOv004_KeyboardButtonCodes.values[i];
            gOv004_Keyboard->selectedKey = i + KEY_BUTTONS;
            Ov004_ShowKeyboardCursor();
            return;
        }
    }

    Ov004_MakeRect(&gOv004_FunctionKeyCorners[0], &gOv004_FunctionKeySizes[0], &rect);
    if (Ov004_IsRectReleased(&rect)) {
        if (gOv004_Keyboard->touchedKey != KEY_CAPS) {
            return;
        }
        Ov004_ToggleCaps();
        gOv004_Keyboard->selectedKey = KEY_CAPS;
        Ov004_ShowKeyboardCursor();
        return;
    }

    Ov004_MakeRect(&gOv004_FunctionKeyCorners[KEY_SHIFT - KEY_CAPS],
                   &gOv004_FunctionKeySizes[KEY_SHIFT - KEY_CAPS], &rect);
    if (Ov004_IsRectReleased(&rect)) {
        if (gOv004_Keyboard->touchedKey != KEY_SHIFT) {
            return;
        }
        Ov004_ToggleShift();
        gOv004_Keyboard->selectedKey = KEY_SHIFT;
        Ov004_ShowKeyboardCursor();
    }
}

void Ov004_ToggleCaps(void) {
    Ov004_SetKeyboardLayout(gOv004_Keyboard->layout == KEYBOARD_CAPS ? KEYBOARD_PLAIN
                                                                     : KEYBOARD_CAPS);
    Ov004_PlaySound(UI_SOUND_TYPE);
}

/* The comparison is the new layout: KEYBOARD_PLAIN is 0, KEYBOARD_SHIFTED 1. */
void Ov004_ToggleShift(void) {
    Ov004_SetKeyboardLayout(gOv004_Keyboard->layout != KEYBOARD_SHIFTED);
    Ov004_PlaySound(UI_SOUND_TYPE);
}

/* Lights the key under the stylus as long as it is the one first touched, and
  * repeats the delete key. The code has each of the two endings once and jumps
 * to them from all three loops. Endings written out in the loops, or loops in
 * an inline function that returns which ending applies, give other code, so
 * the gotos stay. */
void Ov004_HandleKeyHeld(void) {
    UiRect rect;
    int i;
    const UiPoint *size;
    const UiPoint *corner;

    if (Ov004_IsRectHeld(&gOv004_WholeScreen)) {
        for (i = 0; i < KEYBOARD_CHAR_KEYS; i++) {
            Ov004_MakeRect(&gOv004_KeyCorners[i], &gOv004_KeySize, &rect);
            if (Ov004_IsRectHeld(&rect)) {
                if (gOv004_Keyboard->touchedKey != i) {
                    goto clearKeyHighlight;
                }
                Ov004_LightKey(i);
                goto resetHold;
            }
        }
        size = &gOv004_FunctionKeySizes[KEY_SPACE - KEY_CAPS];
        corner = &gOv004_FunctionKeyCorners[KEY_SPACE - KEY_CAPS];
        for (i = KEY_SPACE - KEY_CAPS; i < KEYBOARD_FUNCTION_KEYS; i++, size++, corner++) {
            Ov004_MakeRect(corner, size, &rect);
            if (Ov004_IsRectHeld(&rect)) {
                if (gOv004_Keyboard->touchedKey != i + KEY_CAPS) {
                    goto clearKeyHighlight;
                }
                Ov004_LightKey(i + KEY_CAPS);
                if (i != KEY_DELETE - KEY_CAPS) {
                    return;
                }
                gOv004_Keyboard->heldFrames++;
                if (gOv004_Keyboard->heldFrames < REPEAT_DELAY) {
                    return;
                }
                if (!gOv004_Keyboard->canDelete) {
                    Ov004_PlaySound(UI_SOUND_REFUSED);
                    gOv004_Keyboard->touchedKey = -1;
                    return;
                }
                gOv004_Keyboard->typed = TYPED_DELETE;
                gOv004_Keyboard->heldFrames -= REPEAT_INTERVAL;
                return;
            }
        }
        for (i = 0; i < KEYBOARD_BUTTONS; i++) {
            Ov004_MakeRect(&gOv004_KeyboardButtonCorners[i], &gOv004_KeyboardButtonSize, &rect);
            if (Ov004_IsRectHeld(&rect)) {
                if (gOv004_Keyboard->touchedKey != i + KEY_BUTTONS) {
                    goto clearKeyHighlight;
                }
                Ov004_LightKey(i + KEY_BUTTONS);
                goto resetHold;
            }
        }
    }
clearKeyHighlight:
    Ov004_LightKey(-1);
resetHold:
    gOv004_Keyboard->heldFrames = 0;
}

void Ov004_LightKey(int a) {
    if (a == gOv004_Keyboard->litKey) {
        return;
    }
    Ov004_SetKeyLit(a, 1);
    Ov004_SetKeyLit(gOv004_Keyboard->litKey, 0);
    gOv004_Keyboard->litKey = a;
}

/* Works the keyboard with the console's buttons. */
void Ov004_ReadKeyboardButtons(void) {
    if (Ov004_IsKeyRepeated(UI_KEY_LEFT)) {
        Ov004_MoveKeyboardCursor(UI_MOVE_LEFT);
    }
    if (Ov004_IsKeyRepeated(UI_KEY_UP)) {
        Ov004_MoveKeyboardCursor(UI_MOVE_UP);
    }
    if (Ov004_IsKeyRepeated(UI_KEY_RIGHT)) {
        Ov004_MoveKeyboardCursor(UI_MOVE_RIGHT);
    }
    if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveKeyboardCursor(UI_MOVE_DOWN);
    }
    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        int key = gOv004_Keyboard->selectedKey;

        if (key < KEYBOARD_CHAR_KEYS) {
            if (!gOv004_Keyboard->canType) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                return;
            }
            gOv004_Keyboard->typed = gOv004_KeyboardCodes[gOv004_Keyboard->layout][key];
            if (gOv004_Keyboard->layout == KEYBOARD_SHIFTED) {
                Ov004_SetKeyboardLayout(KEYBOARD_PLAIN);
            }
            return;
        } else if (key - KEYBOARD_CHAR_KEYS < KEYBOARD_FUNCTION_KEYS) {
            switch (key - KEYBOARD_CHAR_KEYS) {
            case KEY_CAPS - KEYBOARD_CHAR_KEYS:
                Ov004_ToggleCaps();
                return;
            case KEY_SHIFT - KEYBOARD_CHAR_KEYS:
                Ov004_ToggleShift();
                return;
            case KEY_SPACE - KEYBOARD_CHAR_KEYS:
                if (!gOv004_Keyboard->canType) {
                    Ov004_PlaySound(UI_SOUND_REFUSED);
                    return;
                }
                break;
            case KEY_DELETE - KEYBOARD_CHAR_KEYS:
                if (!gOv004_Keyboard->canDelete) {
                    Ov004_PlaySound(UI_SOUND_REFUSED);
                    return;
                }
                break;
            }
            if (gOv004_Keyboard->layout == KEYBOARD_SHIFTED) {
                Ov004_SetKeyboardLayout(KEYBOARD_PLAIN);
            }
            gOv004_Keyboard->typed = gOv004_FunctionKeyCodes[key - KEYBOARD_CHAR_KEYS];
            return;
        } else {
            gOv004_Keyboard->typed = gOv004_KeyboardButtonCodes.values[key - KEY_BUTTONS];
        }
    }
    if (Ov004_IsKeyRepeated(UI_KEY_B)) {
        if (!gOv004_Keyboard->canDelete) {
            if (gOv004_Keyboard->refused) {
                return;
            }
            Ov004_PlaySound(UI_SOUND_REFUSED);
            gOv004_Keyboard->refused = 1;
            return;
        }
        gOv004_Keyboard->typed = TYPED_DELETE;
    } else if (Ov004_IsKeyReleased(UI_KEY_B)) {
        gOv004_Keyboard->refused = 0;
    }
    if (Ov004_IsKeyPressed(UI_KEY_X)) {
        Ov004_ToggleCaps();
    }
    if (Ov004_IsKeyPressed(UI_KEY_Y)) {
        Ov004_ToggleShift();
    }
}

void Ov004_PlaceKeyboardRow(int page, int row, int y) {
    const UiRowCounts keys = gOv004_KeyboardRowKeys.rows;
    const UiRowCounts markers = gOv004_KeyboardRowFunctionKeys.rows;
    const UiRowCounts buttons = gOv004_KeyboardRowButtons.rows;
    int index;
    int marker;
    int i;

    for (i = 0, index = row * KEYBOARD_COLUMNS; i < keys.count[row]; i++, index++) {
        UiOam_Show(gOv004_Keyboard->keys[index]);
        UiOam_SetPosition(gOv004_Keyboard->keys[index], gOv004_KeyCorners[index].x, y);
    }

    if (row < KEYBOARD_ROWS) {
        Ov004_ArrangeCanvasSprite(gOv004_Keyboard->canvases[page][row],
                                  gOv004_KeyCorners[row * KEYBOARD_COLUMNS].x, y,
                                  gOv004_Keyboard->rows[row], 2);
    }

    marker = FX_ModS32(row + 3, 4);
    for (i = 0; i < markers.count[row]; i++) {
        UiOam_Show(gOv004_Keyboard->functionKeys[marker]);
        UiOam_SetPosition(gOv004_Keyboard->functionKeys[marker],
                          gOv004_FunctionKeyCorners[marker].x, y);
    }

    for (i = 0; i < buttons.count[row]; i++) {
        Ov004_SetSpriteEffect(gOv004_Keyboard->buttons[i], UI_WHOLE_SPRITE, 0, 0);
        Ov004_SetSpritePosition(gOv004_Keyboard->buttons[i], UI_WHOLE_SPRITE,
                                gOv004_KeyboardButtonCorners[i].x, y);
    }
}

void Ov004_SetKeyboardLayout(int mode) {
    int i;
    int first;
    int second;

    first = 0;
    second = 0;

    gOv004_Keyboard->layout = mode;
    for (i = 0; i < KEYBOARD_ROWS; i++) {
        Ov004_PlaceKeyboardRow(mode, i, gOv004_KeyCorners[i * KEYBOARD_COLUMNS].y);
    }
    if (mode == KEYBOARD_CAPS) {
        first = 1;
    } else if (mode == KEYBOARD_SHIFTED) {
        second = 1;
    }
    Ov004_SetKeyLit(KEY_CAPS, first);
    Ov004_SetKeyLit(KEY_SHIFT, second);
}

static inline void setPalette(UiOam *sprite, int palette) {
    sprite->attr01 &= ~0xc00;
    sprite->attr2 = (sprite->attr2 & ~0xf000) | (palette << 12);
}

void Ov004_SetKeyLit(int index, int state) {
    if (index < 0) {
        return;
    }
    if (index < KEYBOARD_CHAR_KEYS) {
        setPalette(gOv004_Keyboard->keys[index], gOv004_KeyPalettes.values[state]);
    } else if (index - KEY_CAPS < KEYBOARD_FUNCTION_KEYS) {
        setPalette(gOv004_Keyboard->functionKeys[index - KEY_CAPS],
                   gOv004_KeyPalettes.values[state]);
    } else {
        Ov004_SetSpritePalette(gOv004_Keyboard->buttons[index - KEY_BUTTONS], UI_WHOLE_SPRITE, 0,
                               gOv004_KeyboardButtonPalettes.values[state]);
    }
}

void Ov004_ShowKeyboardCursor(void) {
    int tile;

    switch (gOv004_Keyboard->selectedKey) {
    case KEY_CAPS:
        tile = 0x42;
        break;
    case KEY_SHIFT:
        tile = 0x41;
        break;
    case KEY_SPACE:
        tile = 0x43;
        break;
    case KEY_DELETE:
        tile = 0x41;
        break;
    case KEY_BUTTONS:
    case KEY_BUTTONS + 1:
        tile = 0x45;
        break;
    default:
        tile = 0x40;
        break;
    }

    Ov004_CopyCell(UI_BOTTOM, tile, Ov004_GetSpriteEntry(gOv004_Keyboard->cursor, 0));
    Ov004_SetSpritePriority(gOv004_Keyboard->cursor, UI_WHOLE_SPRITE, 2);
    Ov004_SetSpritePosition(gOv004_Keyboard->cursor, UI_WHOLE_SPRITE,
                            gOv004_KeyboardCursorPositions[gOv004_Keyboard->selectedKey].x,
                            gOv004_KeyboardCursorPositions[gOv004_Keyboard->selectedKey].y);
}
