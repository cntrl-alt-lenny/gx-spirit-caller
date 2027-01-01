#include "game/ov005_local.h"

/* The cells of /Name/bottan; the ones with two pictures have the pressed or chosen one behind. */
enum {
    CELL_KEY_TOUCHED,
    CELL_BUTTON_TOUCHED,            /* one for each of BUTTON_LEFT and so on */
    CELL_TAB_LATIN = 5,             /* "A" */
    CELL_TAB_KANA = 7,
    CELL_TAB_SYMBOLS = 9,           /* "@" */
    CELL_TAB_LETTERS = 11,          /* "A" */
    CELL_TAB_ACCENTS = 13,
    CELL_ARROWS = 15,               /* up and down */
    CELL_THUMB = 19,
    CELL_RETURN = 21,
    CELL_KANJI_BACK = 23
};
#define PICTURES 0xee80             /* of the cells, in the memory of the sprites */
#define ADD_CELL(number, order, priority) \
    SpriteList_AddCell(ENGINE_SUB, keyboard->sprite->cell + (number) * CELL_SIZE, position, 0, 0, 0, \
        order, priority, PICTURES, 0, 0, 0)

/* Single sprites: /Name/cursor_01 to 03, the cursor in the text, and texts of two words. */
#define TILE_CURSOR_KEY 2
#define TILE_CURSOR_BUTTON 6
#define TILE_CURSOR_WIDE 14
#define TILE_CURSOR_TEXT 30
#define TILE_TEXT_OK 0x37
#define TILE_TEXT_DELETE 0x39
#define TILE_TEXT_BACK 0x3b
#define TILE_KEYS 61
#define ATTR01_256_COLOURS 0x2000
#define ATTR01_8X8 0
#define ATTR01_16X8 0x4000
#define ADD_SPRITE() MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE)
#define ATTR01(x, y, flags) (ATTR01_X(x) | (ATTR01_Y(y) | (flags)))

/* Palettes 1 and 2 are for keys, 3 for a button, 4 for the touched one and 5 for the cursors. */
#define PALETTE_KANA 1              /* keys that open a page of kanji */
#define PALETTE_KEYS 2
#define PALETTE_BUTTON 3
#define PALETTE_CURSOR 5

/* Only the first 8 bytes of the 20-byte KeyboardKeyStyle are copied here.
 * Using .cursor on the full object changes the load and store order. */
extern const KeyboardColours gOv005_KeyboardColours;

/* Adds all sprites for one frame. The places of the cursor follow the pen. */
int Ov005_AddKeyboardSprites(Keyboard *keyboard) {
    ScrollBar *bar = &gOv005_ScrollBar;
    Sprite sprite;
    int position[2];
    KeyboardColours colours;
    Button key;
    Button *button;
    int cell, isDeleteTouched, isOkTouched;
    int i, j, tile, x, y, keyY, palette, width, count;
    int tab;

    colours = gOv005_KeyboardColours;
    isOkTouched = 0;
    isDeleteTouched = 0;
    key.x = 0;
    key.y = 0;
    key.width = 17;
    key.height = 15;
    key.priority = 2;
    key.order = 2;
    if (Link_GetKind()) {
        int strength = Link_GetSignalStrength();

        sprite.attr01 = ATTR01(240, 0, ATTR01_16X16 | ATTR01_256_COLOURS);
        sprite.attr2 = (strength << 1) | ATTR2_PRIORITY(2);
        MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_MAIN, 0), SPRITE_SIZE);
    }
    Ov005_PulseColours(keyboard, DB_OBJ_PALETTE(PALETTE_CURSOR) + 12, colours.colours, 4, 0x600100);

    /* The cursor, or the picture of a touched button. */
    if (keyboard->input == INPUT_KEYS && Touch_IsHeldRaw() == 0) {
        if (keyboard->isOnButtons == 0) {
            sprite.attr01 = ATTR01(keyboard->column * KEY_WIDTH + KEYS_X - 5,
                keyboard->row * KEY_HEIGHT + KEYS_Y - 5, ATTR01_32X32);
            sprite.attr2 = TILE_CURSOR_KEY | ATTR2_PRIORITY(1) | ATTR2_PALETTE(PALETTE_CURSOR);
            ADD_SPRITE();
        } else {
            button = &gOv005_KeyboardButtons[keyboard->button + BUTTON_ACTIONS];
            if (keyboard->button < BUTTON_OK) {
                x = button->x - 5;
                y = button->y - 5;
                sprite.attr01 = ATTR01(x, y, ATTR01_64X32);
                sprite.attr2 = TILE_CURSOR_BUTTON | ATTR2_PRIORITY(1) |
                               ATTR2_PALETTE(PALETTE_CURSOR);
                ADD_SPRITE();
            } else {
                for (i = 0; i < 2; i++) {
                    x = button->x - 5 + i * 64;
                    sprite.attr01 = ATTR01(x, button->y - 5, ATTR01_64X32);
                    sprite.attr2 = (TILE_CURSOR_WIDE + i * 8)
                        | (ATTR2_PRIORITY(1) | ATTR2_PALETTE(PALETTE_CURSOR));
                    ADD_SPRITE();
                }
            }
            ADD_SPRITE();           /* the last one once more */
        }
    } else {
        int touched;

        for (touched = 0; touched < BUTTONS; touched++) {
            Button *button = &gOv005_KeyboardButtons[touched + BUTTON_ACTIONS];

            if (keyboard->input == INPUT_KEYS && Ov005_IsTouchInRect(keyboard, button)) {
                if (touched == BUTTON_DELETE) {
                    isDeleteTouched = 1;
                } else if (touched == BUTTON_OK) {
                    isOkTouched = 1;
                }
                keyboard->button = touched;
                cell = touched + CELL_BUTTON_TOUCHED;
                if (touched == BUTTON_RIGHT) {
                    position[0] = FX(button->x - 2);
                } else {
                    position[0] = FX(button->x);
                }
                position[1] = FX(button->y);
                ADD_CELL(cell, button->order, button->priority);
                break;
            }
        }
    }

    /* The words on the buttons. */
    sprite.attr01 = ATTR01(103, 143, ATTR01_32X16);
    sprite.attr2 = (TILE_TEXT_DELETE | ATTR2_PRIORITY(1))
        | ATTR2_PALETTE(isDeleteTouched + PALETTE_BUTTON);
    ADD_SPRITE();
    sprite.attr01 = ATTR01(166, 143, ATTR01_32X16);
    sprite.attr2 = (TILE_TEXT_OK | ATTR2_PRIORITY(1))
        | ATTR2_PALETTE(isOkTouched + PALETTE_BUTTON);
    ADD_SPRITE();

    /* The keys. */
    for (y = KEYS_Y, keyY = KEYS_Y, i = 0; i < KEY_ROWS; i++, y += KEY_HEIGHT, keyY += KEY_HEIGHT) {
        palette = PALETTE_KEYS;
        if (gSave.language == LANGUAGE_JAPANESE && keyboard->page == PAGE_KANA
            && keyboard->scroll + i < KANA_KEYS / KEY_COLUMNS) {
            palette = PALETTE_KANA;
        }
        for (j = 0; j < KEY_COLUMNS; j++) {
            key.x = KEYS_X + j * KEY_WIDTH;
            key.y = y;
            if (keyboard->input == INPUT_KEYS && Ov005_IsTouchInRect(keyboard, &key)) {
                keyboard->column = j;
                keyboard->row = i;
                cell = CELL_KEY_TOUCHED;
                position[0] = FX(key.x);
                position[1] = FX(key.y);
                ADD_CELL(cell, key.order, key.order);
            }
            tile = (keyboard->scroll + i) * KEY_COLUMNS + j + TILE_KEYS;
            sprite.attr01 = ATTR01(KEYS_X + 1 + j * KEY_WIDTH, keyY, ATTR01_16X16);
            sprite.attr2 = (tile | ATTR2_PRIORITY(2)) | ATTR2_PALETTE(palette);
            ADD_SPRITE();
        }
    }

    /* The tabs: the one of this page is higher and in front. */
    tab = 0;
    if (gSave.language == LANGUAGE_JAPANESE) {
        for (; tab < PAGES; tab++) {
            Button *button = &gOv005_KeyboardButtons[tab];
            int tabX = button->x - 1;
            int tabY = button->y - 1;
            int order = button->order;

            switch (tab) {
            case PAGE_KANA:
                cell = CELL_TAB_KANA;
                if (keyboard->page == tab || keyboard->page == PAGE_KANJI) {
                    cell++;
                    tabX--;
                    tabY -= 2;
                    order--;
                }
                break;
            case PAGE_LATIN:
                cell = CELL_TAB_LATIN;
                if (keyboard->page == tab) {
                    cell++;
                    tabY -= 2;
                    order--;
                }
                break;
            case PAGE_SYMBOLS:
                cell = CELL_TAB_SYMBOLS;
                if (keyboard->page == tab) {
                    cell++;
                    tabX++;
                    tabY -= 2;
                    order--;
                }
                break;
            }
            position[0] = FX(tabX);
            position[1] = FX(tabY);
            ADD_CELL(cell, order, button->priority);
        }
        if (keyboard->page == PAGE_KANJI) {
            int isTouched = 0;

            button = &gOv005_KanjiPageBack;
            cell = CELL_KANJI_BACK;
            if (keyboard->input == INPUT_KEYS && Ov005_IsTouchInRect(keyboard, button)) {
                cell++;
                isTouched = 1;
            }
            position[0] = FX(button->x);
            position[1] = FX(button->y);
            ADD_CELL(cell, button->order, button->priority);
            sprite.attr01 = ATTR01(223, 143, ATTR01_32X16);
            sprite.attr2 = (TILE_TEXT_BACK | ATTR2_PRIORITY(1))
                | ATTR2_PALETTE(isTouched + PALETTE_BUTTON);
            ADD_SPRITE();
        }
    } else {
        for (; tab < PAGES; tab++) {
            Button *button = &gOv005_KeyboardButtons[tab];
            int tabX = button->x - 1;
            int tabY = button->y - 1;
            int order = button->order;

            switch (tab) {
            case PAGE_LETTERS:
                cell = CELL_TAB_LETTERS;
                if (keyboard->page == tab) {
                    cell++;
                    tabX--;
                    tabY -= 2;
                    order--;
                }
                break;
            case PAGE_ACCENTS:
                cell = CELL_TAB_ACCENTS;
                if (keyboard->page == tab) {
                    cell++;
                    tabY -= 2;
                    order--;
                }
                break;
            case PAGE_SYMBOLS:
                cell = CELL_TAB_SYMBOLS;
                if (keyboard->page == tab) {
                    cell++;
                    tabX++;
                    tabY -= 2;
                    order--;
                }
                break;
            }
            position[0] = FX(tabX);
            position[1] = FX(tabY);
            ADD_CELL(cell, order, button->priority);
        }
    }

    /* The cursor in the text blinks. The text is in the middle of the screen. */
    if (keyboard->input == INPUT_KEYS && ((gSharedState.frame >> 2) & 1)) {
        int isName = IS_NAME(keyboard->kind);

        width = isName ? 10 * LETTER_WIDTH : 12 * LETTER_WIDTH;
        if (gSave.language == LANGUAGE_JAPANESE) {
            count = (keyboard->cursor >= MAX_LETTERS(keyboard)) ? MAX_LETTERS(keyboard) - 1
                                                                : keyboard->cursor;
            sprite.attr01 = ATTR01(count * LETTER_WIDTH + (256 - width) / 2 - 1, 8, ATTR01_16X8);
            sprite.attr2 = TILE_CURSOR_TEXT | ATTR2_PRIORITY(2) | ATTR2_PALETTE(PALETTE_CURSOR);
            ADD_SPRITE();
        } else {
            count = (keyboard->cursor >= MAX_LETTERS(keyboard) * 2) ? MAX_LETTERS(keyboard) * 2 - 1
                                                                    : keyboard->cursor;
            x = Ov005_GetWidthBefore(keyboard, count);
            sprite.attr01 = ATTR01(x + (256 - width) / 2, 8, ATTR01_8X8);
            sprite.attr2 = TILE_CURSOR_TEXT | ATTR2_PRIORITY(2) | ATTR2_PALETTE(PALETTE_CURSOR);
            ADD_SPRITE();
        }
    }

    /* The scroll bar. */
    {
        int arrow, firstCell;

        for (arrow = 0, firstCell = CELL_ARROWS; arrow < 2; arrow++, firstCell += 2) {
            Button *button = &gOv005_KeyboardButtons[arrow + BUTTON_SCROLL];
            int cell = firstCell;

            if (keyboard->rows > KEY_ROWS) {
                switch (arrow) {
                case 0:
                    if (bar->action == SCROLL_BACK_ONE) {
                        cell++;
                    }
                    break;
                case 1:
                    if (bar->action == SCROLL_ON_ONE) {
                        cell++;
                    }
                    break;
                }
            }
            position[0] = FX(button->x);
            position[1] = FX(button->y);
            ADD_CELL(cell, button->order, button->priority);
        }
    }
    if (keyboard->rows > KEY_ROWS) {
        int cell = CELL_THUMB;

        position[0] = FX(226);
        position[1] = FX(keyboard->thumbY);
        if (bar->action == SCROLL_THUMB) {
            cell++;
        }
        ADD_CELL(cell, 1, 2);
    }
    if ((int)keyboard->kind < KEYBOARD_FIRST_NAME) {        /* (int) to match */
        button = gOv005_KeyboardCommandButtons;
        cell = CELL_RETURN;
        if (keyboard->input == INPUT_KEYS && Ov005_IsTouchInRect(keyboard, button)) {
            cell++;
        }
        position[0] = FX(button->x);
        position[1] = FX(button->y);
        ADD_CELL(cell, button->order, button->priority);
    }
    return 1;
}
