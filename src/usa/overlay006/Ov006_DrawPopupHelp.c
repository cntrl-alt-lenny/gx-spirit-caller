#include "../game/ov006_core.h"

extern const char gOv006_FormatText[];          /* %s */
extern const char gOv006_NewLineText[];         /* a new line */

#define TEXT_MENU_FIRST 0x3ea                   /* "Detail", and more for the menus about a card */
enum {
    TEXT_TO_CARD = TEXT_MENU_FIRST + 6,         /* "To %s": the first card of a section */
    TEXT_RELATED_CARDS, TEXT_MARK_ON, TEXT_MARK_OFF
};
/* TEXT_MARK_OFF or TEXT_MARK_ON; the first text has to be added at the end to match. */
#define MARK_TEXT(mark) \
    (((mark) ? TEXT_MARK_OFF - TEXT_MENU_FIRST : TEXT_MARK_ON - TEXT_MENU_FIRST) + TEXT_MENU_FIRST)

/* The frame of the text is made of nine tiles. The last column and the last row cover a part of
 * those before them when the size is not a number of whole tiles. */
#define FRAME_PART(row) \
    (j == 0 ? (row) * 3 : j == columns - 1 ? (row) * 3 + 2 : (row) * 3 + 1)
#define LAST_COLUMN_X (j == columns - 1 ? (restX > 0 ? restX - 8 : 0) : 0)
#define LAST_ROW_Y (i == rows - 1 ? (restY > 0 ? restY - 8 : 0) : 0)

/* The text with a shadow. */
#define DRAW_TEXT(x, y) \
    Text_SetOwnColours(&popup->text, 1, 1); \
    Text_DrawOwn(&popup->text, text, tiles, (x) + 6, (y) + 5, 12); \
    Text_SetOwnColours(&popup->text, 15, 1); \
    Text_DrawOwn(&popup->text, text, tiles, (x) + 5, (y) + 4, 12)

/* What the item at the cursor does, in a frame at the place that the menu says. */
int Ov006_DrawPopupHelp(Popup *popup) {
    char buffer[64];
    int tileX;
    int tileY;
    char *tiles;
    int width;
    int rows;
    int left;
    int rightY;
    int leftY;
    int right;
    int height;
    int columns;
    int restX;
    int restY;
    char *text;
    CardStore *store = &gOv006_CardStore;
    Glyphs *glyphs = &gOv006_Glyphs;
    PopupMenu *menu;
    int index;
    int i;
    int j;

    tiles = (char *)G2S_GetBG2CharPtr() + popup->textTile * TILE_SIZE;
    if (gSave.language == LANGUAGE_JAPANESE) {
        menu = &gOv006_PopupsJapanese[popup->menu];
    } else {
        menu = &gOv006_Popups[popup->menu];
    }
    if (menu->helpPlace == HELP_LEFT) {
        tileX = 0;
    } else {
        tileX = (popup->columns * ITEM_SIZE - popup->textX + 7) / 8;
    }
    if (menu->helpPlace == HELP_ABOVE) {
        tileY = 0;
    } else {
        tileY = (popup->rows * ITEM_SIZE - popup->textY + 7) / 8;
    }
    index = popup->column + popup->columns * popup->row;
    text = 0;
    if (menu->texts) {
        int number;

        if (index >= menu->columns * menu->rows) {
            if (popup->hasRelated) {
                if (index == menu->columns * menu->rows) {
                    number = TEXT_RELATED_CARDS;
                } else {
                    number = MARK_TEXT(popup->mark);
                }
            } else {
                number = MARK_TEXT(popup->mark);
            }
        } else {
            number = menu->texts[index];
        }
        if (number >= 0) {
            sprintf(buffer, gOv006_FormatText, GameText_Get(number));
            text = buffer;
        }
    } else {
        if (IS_JUMP_MENU(popup->menu) && popup->starts[index] >= 0) {
            char *format = GameText_Get(TEXT_TO_CARD);

            sprintf(buffer, format, Card_GetName(Ov006_GetShownCard(store, popup->list,
                popup->starts[index], popup->copies)));
            text = buffer;
        }
    }
    if (popup->disabled[index / 32] & (1 << (index % 32))) {
        text = 0;
    }
    if (text) {
        int lines = 1;

        text[40] = 0;
        if (String_Find(text, gOv006_NewLineText) >= 0) {
            char *next = text;
            int length = 0;
            int longest = 0;

            for (;;) {
                int letter = *next;

                if (!letter) {
                    break;
                }
                if (letter == '\n') {
                    length = 0;
                    lines++;
                } else {
                    length++;
                    if (length > longest) {
                        longest = length;
                    }
                }
                next++;
            }
            width = longest * 6 + 11;
        } else {
            width = Runtime_GetStringLength(text) * 6 + 11;
        }
        height = (lines - 1) * 12 + 20;
        columns = (width + 7) / 8;
        restX = width % 8;
        rows = (height + 7) / 8;
        restY = height % 8;
    }
    switch (menu->helpPlace) {
    case HELP_ABOVE:
    case HELP_BELOW:
        MIi_CpuClearFast(0, tiles + MAP_AT(0, tileY) * TILE_SIZE, MAP_AT(0, 3) * TILE_SIZE);
        break;
    case HELP_LEFT:
    case HELP_RIGHT:
        for (i = 0; i < tileY + 1; i++) {
            MIi_CpuClearFast(0, tiles + MAP_AT(0, i) * TILE_SIZE, MAP_COLUMNS * TILE_SIZE);
        }
        break;
    }
    if (text) {
        Ov006_SetGlyphTarget(glyphs, &popup->text, tiles);
        switch (menu->helpPlace) {
        case HELP_ABOVE:
        case HELP_BELOW:
            left = popup->columns * ITEM_SIZE / 2 - (popup->textX + popup->shiftX + width / 2);
            if (left < 3) {
                left = 3;
            } else if (left + width > 253) {
                left = 253 - width;
            }
            for (i = 0; i < rows; i++) {
                for (j = 0; j < columns; j++) {
                    int part;

                    if (i == 0) {
                        part = FRAME_PART(0);
                    } else if (i == rows - 1) {
                        part = FRAME_PART(2);
                    } else {
                        part = FRAME_PART(1);
                    }
                    Ov006_DrawGlyph(glyphs, GLYPHS_POPUP, part, left + j * 8 + LAST_COLUMN_X,
                        (tileY + i) * 8 + LAST_ROW_Y);
                }
            }
            DRAW_TEXT(left, tileY * 8);
            break;
        /* As `for` loops the next two keep their numbers in other places of the stack. */
        case HELP_LEFT:
            i = 0;
            if (rows > 0) {
                right = 256 - (width + 1);
                leftY = 0;
                do {
                    for (j = 0; j < columns; j++) {
                        int part;

                        if (i == 0) {
                            part = FRAME_PART(0);
                        } else if (i == rows - 1) {
                            part = FRAME_PART(2);
                        } else {
                            part = FRAME_PART(1);
                        }
                        Ov006_DrawGlyph(glyphs, GLYPHS_POPUP, part,
                            right + j * 8 + LAST_COLUMN_X,
                            popup->row * ITEM_SIZE + leftY + LAST_ROW_Y);
                    }
                    i++;
                    leftY += 8;
                } while (i < rows);
            }
            DRAW_TEXT(256 - (width + 1), popup->row * ITEM_SIZE);
            break;
        case HELP_RIGHT:
            i = 0;
            if (rows > 0) {
                rightY = 0;
                do {
                    for (j = 0; j < columns; j++) {
                        int part;

                        if (i == 0) {
                            part = FRAME_PART(0);
                        } else if (i == rows - 1) {
                            part = FRAME_PART(2);
                        } else {
                            part = FRAME_PART(1);
                        }
                        Ov006_DrawGlyph(glyphs, GLYPHS_POPUP, part,
                            (tileX + j) * 8 + LAST_COLUMN_X,
                            popup->row * ITEM_SIZE + rightY + LAST_ROW_Y);
                    }
                    i++;
                    rightY += 8;
                } while (i < rows);
            }
            DRAW_TEXT(tileX * 8, popup->row * ITEM_SIZE);
            break;
        }
    }
    return 1;
}
