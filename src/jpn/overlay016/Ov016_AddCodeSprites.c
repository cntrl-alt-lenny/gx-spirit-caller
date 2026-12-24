#include "../game/ov016_core.h"

/* Frames of animation 0: of fc_ue, upper screen ... */
enum { FRAME_L = 23, FRAME_L_PRESSED, FRAME_R, FRAME_R_PRESSED };
/* ... and of fc_sita, lower screen. Every one is followed by the same button when it is touched;
 * the digits are the first ones. "OK" and "erase all" depend on the language. */
enum {
    FRAME_LEFT = 20,
    FRAME_RIGHT = 22,
    FRAME_OK_JAPANESE = 24,
    FRAME_ERASE_ALL_JAPANESE = 26,
    FRAME_OK = 28,
    FRAME_ERASE_ALL = 28,           /* + 2 for each language */
    FRAME_BACK = 40
};

/* The cursor: tiles of cursor_sita, in palette 4. */
#define CURSOR_SMALL (ATTR2_PALETTE(4) | 0x2a8)
#define CURSOR_BIG (ATTR2_PALETTE(4) | 0x2b8)

#define ADD_SPRITE(engine) \
    MIi_CpuCopy16(&sprite, func_02005d90((engine), 0), SPRITE_SIZE)

/* Adds the sprites of both screens: the two codes with a cursor, and the keys. */
int Ov016_AddCodeSprites(CodeInput *input) {
    int i, blocked, frame, n;
    Button *button;
    Sprite sprite;
    CursorColours cursor;

    if (input->state != INPUT_RUN) {
        return 0;
    }
    blocked = gOv016_Dialog.visible;
    Ov016_AddCodeSpriteAt(input, 2, -1, 13, 45, 0, 0);
    Ov016_AddCodeSpriteAt(input, 1, -1, 13, 116, 0, 0);
    frame = FRAME_L;
    if ((data_02104acc.held & KEY_L) && blocked == 0) {
        frame = FRAME_L_PRESSED;
    }
    Ov016_AddCodeSpriteAt(input, 0, frame, 6, 144, 0, 0);
    frame = FRAME_R;
    if ((data_02104acc.held & KEY_R) && blocked == 0) {
        frame = FRAME_R_PRESSED;
    }
    Ov016_AddCodeSpriteAt(input, 0, frame, 236, 144, 0, 0);
    Ov016_AddCodeDigits(input, 0, ((u64)input->ownHigh << 32) | (u64)input->ownLow);
    Ov016_AddCodeDigits(input, 1, ((u64)input->high << 32) | (u64)input->low);
    n = CODE_DIGITS - 1 - input->position;
    sprite.attr01 = ATTR01_32X32 | ATTR01_Y(131) | ATTR01_X((u32)CODE_DIGIT_X(n, n / 4) - 2);
    sprite.attr2 = 128;
    ADD_SPRITE(ENGINE_MAIN);

    cursor = gOv016_CursorColours;
    button = gOv016_CodeButtons;
    frame = FRAME_BACK;
    if (Ov016_IsTouchInRect(button) && blocked == 0) {
        frame++;
    }
    Ov016_AddSprite(&gOv016_Menu, 0, frame, button);
    button = &gOv016_LeftButton;
    frame = FRAME_LEFT;
    if (Ov016_IsTouchInRect(button) && blocked == 0) {
        frame++;
    }
    Ov016_AddSprite(&gOv016_Menu, 0, frame, button);
    button = &gOv016_RightButton;
    frame = FRAME_RIGHT;
    if (Ov016_IsTouchInRect(button) && blocked == 0) {
        frame++;
    }
    Ov016_AddSprite(&gOv016_Menu, 0, frame, button);
    button = &gOv016_OkButton;
    frame = data_02104e6c.language == LANGUAGE_JAPANESE ? FRAME_OK_JAPANESE : FRAME_OK;
    if (Ov016_IsTouchInRect(button) && blocked == 0) {
        frame++;
    }
    Ov016_AddSprite(&gOv016_Menu, 0, frame, button);
    button = &gOv016_EraseAllButton;
    n = data_02104e6c.language;
    frame = n == LANGUAGE_JAPANESE ? FRAME_ERASE_ALL_JAPANESE : FRAME_ERASE_ALL + n * 2;
    if (Ov016_IsTouchInRect(button) && blocked == 0) {
        frame++;
    }
    Ov016_AddSprite(&gOv016_Menu, 0, frame, button);
    for (i = 0; i < 10; i++) {
        button = gOv016_CodeButtons + (i + BUTTON_DIGITS);
        frame = i * 2;
        if (Ov016_IsTouchInRect(button) && blocked == 0) {
            frame++;
        }
        Ov016_AddSprite(&gOv016_Menu, 0, frame, button);
    }

    /* The cursor around the chosen key. That of the OK button is the tall one, made longer. */
    if (func_02006190() == 0 && blocked == 0) {
        n = Ov016_GetKeyButton(input, Ov016_GetChosenKey(input));
        button = gOv016_CodeButtons + n;
        if (n == BUTTON_OK) {
            sprite.attr01 = ATTR01_X(button->x - 5) | (ATTR01_Y(button->y - 5) | ATTR01_64X32);
            sprite.attr2 = CURSOR_BIG;
            ADD_SPRITE(ENGINE_SUB);
            sprite.attr01 = ATTR01_X(button->x - 5) | ATTR01_Y(button->y + 25);
            sprite.attr2 = CURSOR_BIG + 2;
            ADD_SPRITE(ENGINE_SUB);
            sprite.attr01 = ATTR01_X(button->x + 27) | (ATTR01_Y(button->y + 25) | ATTR01_32X8);
            sprite.attr2 = CURSOR_BIG + 3;
            ADD_SPRITE(ENGINE_SUB);
            sprite.attr01 = ATTR01_X(button->x - 5) | (ATTR01_Y(button->y + 33) | ATTR01_64X32);
            sprite.attr01 |= ATTR01_FLIP_Y;
            sprite.attr2 = CURSOR_BIG;
            ADD_SPRITE(ENGINE_SUB);
        } else if (n == BUTTON_ERASE_ALL) {
            sprite.attr01 = ATTR01_X(button->x - 5) | (ATTR01_Y(button->y - 5) | ATTR01_64X64);
            sprite.attr2 = CURSOR_BIG;
            ADD_SPRITE(ENGINE_SUB);
        } else {
            sprite.attr01 = ATTR01_X(button->x - 5) | (ATTR01_Y(button->y - 5) | ATTR01_64X64);
            sprite.attr2 = CURSOR_SMALL;
            ADD_SPRITE(ENGINE_SUB);
        }
        Ov016_PulseColours((int)input, DB_OBJ_PALETTE(4) + 11, cursor.colours, CURSOR_COLOURS,
            0x00600100);
    }
    return 1;
}
