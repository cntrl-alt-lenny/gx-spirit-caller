#include "../game/ov006_core.h"

extern char gOv006_PathPopupColours[];          /* /trunk/popup */

enum { COLOUR_OUTLINE = 1, COLOUR_UNABLE = 3, COLOUR_TEXT = 15 };
#define TEXT_ROWS 25
#define TEXT(x, y) Text_DrawOwn(&popup->text, letter, tiles, (x), (y), 12)
#define START_OF(section) \
    Ov006_GetSectionStart(&gOv006_CardStore, popup->list, (section), popup->copies)

/* Starts the layer for the texts of a menu. In the menus to jump it also finds out where each
 * section begins, and draws letters and numbers on the items; those without a card are darker. */
int Ov006_DrawPopupSections(Popup *popup) {
    Glyphs *glyphs;
    char *tiles;
    PopupMenu *menu;
    int row;
    int index;
    int column;
    int section;
    int y;
    int x;
    int isFound;
    int start;
    int above;
    int below;
    int bottom;
    int left;
    int right;
    char letter[4];
    GraphicsLoadRequest load;
    void *file;

    REG_DB_BG2CNT = REG_DB_BG2CNT & ~BGCNT_PRIORITY;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | (BG_TILES(4) | BG_MAP(4));
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), MAP_AT(0, TEXT_ROWS) * sizeof(u16));
    Text_InitArea(&popup->text, MAP_COLUMNS, TEXT_ROWS);
    Text_WriteMap(&popup->text, G2S_GetBG2ScrPtr(), popup->textTile, popup->textPalette);
    glyphs = &gOv006_Glyphs;
    tiles = (char *)G2S_GetBG2CharPtr() + popup->textTile * TILE_SIZE;
    MIi_CpuClearFast(0, tiles, MAP_AT(0, TEXT_ROWS) * TILE_SIZE);
    if (gSave.language == LANGUAGE_JAPANESE) {
        menu = &gOv006_PopupsJapanese[popup->menu];
    } else {
        menu = &gOv006_Popups[popup->menu];
    }
    switch (popup->menu) {
    case MENU_JUMP_LETTER:
        for (row = 0; row < popup->rows; row++) {
            for (column = 0; column < popup->columns; column++) {
                index = popup->columns * row + column;
                if (gSave.language == LANGUAGE_JAPANESE) {
                    /* As [index][0] and [index][1] these take other registers. */
                    letter[2] = 0;
                    letter[0] = ((char *)&gOv006_LetterJumpKana.letters)[index * 2];
                    letter[1] = ((char *)&gOv006_LetterJumpKana.letters)[index * 2 + 1];
                    section = Ov006_GetLetterSection(&gOv006_CardStore,
                        (u16)((u8)letter[1] | ((u8)letter[0] << 8)));
                    x = 3 - (popup->textX + popup->shiftX);
                    y = 4 - (popup->textY + popup->shiftY);
                } else {
                    letter[1] = 0;
                    letter[0] = gOv006_LetterJumpAscii[index];
                    section = Ov006_GetLetterSection(&gOv006_CardStore, letter[0]);
                    x = 6 - (popup->textX + popup->shiftX);
                    y = 4 - (popup->textY + popup->shiftY);
                }
                start = -1;
                isFound = 0;
                if (section >= 0) {
                    start = START_OF(section);
                    isFound = start >= 0;
                }
                popup->starts[index] = start;
                Text_SetOwnColours(&popup->text, COLOUR_OUTLINE, 1);
                bottom = y + row * ITEM_SIZE;
                above = bottom - 1;
                right = x + column * ITEM_SIZE;
                left = right - 1;
                TEXT(left, above);
                TEXT(right, above);
                TEXT(right + 1, above);
                TEXT(left, bottom);
                TEXT(right + 1, bottom);
                below = bottom + 1;
                TEXT(left, below);
                TEXT(right, below);
                TEXT(right + 1, below);
                Text_SetOwnColours(&popup->text, isFound ? COLOUR_TEXT : COLOUR_UNABLE, 1);
                TEXT(right, bottom);
            }
        }
        Text_SetOwnColours(&popup->text, COLOUR_TEXT, 1);
        break;
    case MENU_JUMP_POINTS:
        Ov006_SetGlyphTarget(glyphs, &popup->text, tiles);
        for (row = 0; row < popup->rows; row++) {
            for (column = 0; column < popup->columns; column++) {
                int points;
                int divisor;
                int digit;
                int digitX;
                int digitY;

                index = popup->columns * row + column;
                section = gOv006_PointsJumpSections[index];
                x = 1 - (popup->textX + popup->shiftX);
                y = 6 - (popup->textY + popup->shiftY);
                start = -1;
                isFound = 0;
                if (section >= 0) {
                    start = START_OF(section);
                    isFound = start >= 0;
                }
                popup->starts[index] = start;
                if (section >= 0) {
                    Ov006_SetGlyphColour(glyphs, isFound ? COLOUR_TEXT : COLOUR_UNABLE);
                    points = gOv006_PointsJumpNumbers[index];
                    if (points < 0) {
                        Ov006_DrawGlyph(glyphs, GLYPHS_SMALL, GLYPH_QUESTION_MARK,
                            x + column * ITEM_SIZE + 12, y + row * ITEM_SIZE);
                    } else {
                        digitX = x + column * ITEM_SIZE;
                        digitY = y + row * ITEM_SIZE;
                        divisor = 1000;
                        for (digit = 0; digit < 4; digit++) {
                            if (points >= divisor || (points == 0 && divisor == 1)) {
                                Ov006_DrawGlyph(glyphs, GLYPHS_SMALL,
                                    points % (divisor * 10) / divisor, digitX, digitY);
                            }
                            divisor /= 10;
                            digitX += 4;
                        }
                    }
                }
            }
        }
        Ov006_SetGlyphColour(glyphs, COLOUR_TEXT);
        break;
    case MENU_JUMP_LEVEL:
        Ov006_SetGlyphTarget(glyphs, &popup->text, tiles);
        for (row = 0; row < popup->rows; row++) {
            for (column = 0; column < popup->columns; column++) {
                index = popup->columns * row + column;
                section = gOv006_LevelJumpSections[index];
                x = 10 - (popup->textX + popup->shiftX);
                y = 9 - (popup->textY + popup->shiftY);
                start = -1;
                isFound = 0;
                if (section >= 0) {
                    start = START_OF(section);
                    isFound = start >= 0;
                }
                popup->starts[index] = start;
                Ov006_SetGlyphColour(glyphs, isFound ? COLOUR_TEXT : COLOUR_UNABLE);
                Ov006_DrawGlyph(glyphs, GLYPHS_LARGE, section, x + column * ITEM_SIZE,
                    y + row * ITEM_SIZE);
            }
        }
        Ov006_SetGlyphColour(glyphs, COLOUR_TEXT);
        break;
    case MENU_JUMP_FRAME:
    case MENU_JUMP_ATTRIBUTE:
    case MENU_JUMP_TYPE:
    case MENU_JUMP_ICON:
    case MENU_JUMP_LIMIT:
    case MENU_JUMP_NEW:
        for (row = 0; row < popup->rows; row++) {
            for (column = 0; column < popup->columns; column++) {
                index = popup->columns * row + column;
                switch (popup->menu) {
                case MENU_JUMP_FRAME:
                    section = Ov006_GetValueOfIcon(popup, ICONS_FRAME, menu->items[index]);
                    break;
                case MENU_JUMP_ATTRIBUTE:
                    section = Ov006_GetValueOfIcon(popup, ICONS_ATTRIBUTE, menu->items[index]);
                    break;
                case MENU_JUMP_TYPE:
                    section = Ov006_GetValueOfIcon(popup, ICONS_TYPE, menu->items[index]);
                    break;
                case MENU_JUMP_ICON:
                    section = Ov006_GetValueOfIcon(popup, ICONS_ICON, menu->items[index]);
                    break;
                case MENU_JUMP_LIMIT:
                    section = Ov006_GetValueOfIcon(popup, ICONS_LIMIT, menu->items[index]);
                    break;
                case MENU_JUMP_NEW:
                    section = gOv006_NewJumpSections[index];
                    break;
                }
                start = -1;
                if (section >= 0) {
                    start = START_OF(section);
                }
                popup->starts[index] = start;
            }
        }
        break;
    }
    file = File_Load(gOv006_PathPopupColours, 4, 0);
    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = LAYER_DB_BG2;
    load.map = -1;                  /* only the colours */
    load.tileOffset = -1;
    load.paletteOffset = popup->textPalette * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
    return 1;
}
