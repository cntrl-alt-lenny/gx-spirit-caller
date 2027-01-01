#include "game/ov006_core.h"

#define MAX_COPIES 3                            /* a card with this limit has no sign */
#define RELATED_TO_ICONS RELATED_ROWS           /* the card above: behind those of the rows */
#define NAME_SIZE 12
#define NAME_SPACE 5                            /* the width of a space in a name */

/* An entry of the map; the rows of the list are four rows of the map apart. TILE_IN_ROW has another
 * column added, as an index of its own: the original adds in that order. */
#define TILE(row, place, tile) \
    (((u16 *)((char *)G2S_GetBG3ScrPtr() + ((row) << 8)))[place] = (tile))
#define TILE_IN_ROW(row, column, place, tile) \
    ((((u16 (*)[4 * MAP_COLUMNS])G2S_GetBG3ScrPtr())[row] + (column))[place] = (tile))
#define ICON_TILE(tile) ((tile) | MAP_PALETTE(PALETTE_ICONS))
#define DIGIT_TILE(n) (((n) + TILE_DIGITS) | MAP_PALETTE(PALETTE_DIGITS))
#define ATTRIBUTE_TILE(row, n) \
    ((TILE_ATTRIBUTES + (row) * 4 + (n)) | MAP_PALETTE(PALETTE_ATTRIBUTES + (row)))
#define TYPE_TILE(row, n) ((TILE_TYPES + (row) * 4 + (n)) | MAP_PALETTE(PALETTE_TYPES + (row)))
#define AMOUNT(list) Ov006_GetCardAmount(store, (list), card)
#define SIGN(glyph, x, y) Ov006_DrawGlyph(&gOv006_Glyphs, GLYPHS_LIMIT, (glyph), (x), (y))
#define TEXT(string, x, y) \
    Text_DrawWithOutline(&page->text, (string), tiles + TEXT_TILES(0, 0), (x), (y), NAME_SIZE)

/* The texts of the rows: below the pictures only signs and numbers, or next to one picture the name
 * of the card, where the copies are, and its values. LIST_RELATED has the card they belong to above
 * its rows; that is only drawn when it is new. */
int Ov006_DrawListRows(ListPage *page) {
    CardStore *store;
    Glyphs *glyphs;
    char buffer[36];
    char relatedBuffer[36];
    char *tiles;
    ListView *view;
    int columns;
    int rows;
    int i;
    int j;
    int k;
    int card;

    tiles = G2S_GetBG3CharPtr();
    view = &page->views[page->list];
    if (page->list == LIST_RELATED && page->drawRelatedTo == 0) {
        MIi_CpuClearFast(0, tiles + TEXT_TILES(0, 9), MAP_AT(0, 12) * TILE_SIZE);
    } else {
        for (i = 0; i < MAP_COLUMNS; i++) {
            Fill32(0, tiles + TEXT_TILES(0, 5) + 4 + i * TILE_SIZE, TILE_SIZE - 4);
        }
        MIi_CpuClearFast(0, tiles + TEXT_TILES(0, 6), MAP_AT(0, 15) * TILE_SIZE);
    }
    {
        int band;

        for (band = 0; band < LIST_ROWS; band++) {
            if (view->pictures && !(page->list == LIST_RELATED && band == 0)) {
                int first = FIRST_TEXT_TILE + MAP_AT(0, band * 4 + 5);
                int second = FIRST_TEXT_TILE + MAP_AT(0, band * 4 + 6);
                int third = FIRST_TEXT_TILE + MAP_AT(0, band * 4 + 7);
                int fourth = FIRST_TEXT_TILE + MAP_AT(0, band * 4 + 8);
                int cell;

                for (cell = 0; cell <= 28; cell++) {
                    TILE_IN_ROW(band, cell, MAP_AT(0, 5), first | MAP_PALETTE(PALETTE_LIMITS));
                    TILE_IN_ROW(band, cell, MAP_AT(0, 6), second | MAP_PALETTE(PALETTE_LIMITS));
                    TILE_IN_ROW(band, cell, MAP_AT(0, 7), third | MAP_PALETTE(1));
                    TILE_IN_ROW(band, cell, MAP_AT(0, 8), fourth | MAP_PALETTE(1));
                    first++;
                    second++;
                    third++;
                    fourth++;
                }
            } else if (!(page->list == LIST_RELATED && band == 0 && page->drawRelatedTo == 0)) {
                int first = FIRST_TEXT_TILE + MAP_AT(0, band * 4 + 5);
                int second = FIRST_TEXT_TILE + MAP_AT(0, band * 4 + 6);
                int cell;

                for (cell = 0; cell <= 28; cell++) {
                    int palette;

                    palette = cell < 3 ? PALETTE_LIMITS : 1;
                    TILE_IN_ROW(band, cell, MAP_AT(0, 5), first | MAP_PALETTE(palette));
                    palette = cell < 3 ? PALETTE_LIMITS : 1;
                    TILE_IN_ROW(band, cell, MAP_AT(0, 6), second | MAP_PALETTE(palette));
                    TILE_IN_ROW(band, cell, MAP_AT(0, 7), 0);
                    TILE_IN_ROW(band, cell, MAP_AT(0, 8), 0);
                    first++;
                    second++;
                }
            }
        }
    }
    Ov006_SetGlyphTarget(&gOv006_Glyphs, &page->text, tiles + TEXT_TILES(0, 0));
    columns = view->pictures ? LIST_COLUMNS : 1;
    rows = page->list == LIST_RELATED ? RELATED_ROWS : LIST_ROWS;
    store = &gOv006_CardStore;
    glyphs = &gOv006_Glyphs;
    if (view->pictures) {
        int y;
        int limit;
        int isNew;
        int x;
        int amount;

        for (i = 0; i < rows; i++) {
            int xpos;
            int column = 0;

            if (column < columns) {
                xpos = 14;
                do {
                    k = (view->first + i) * columns + column;
                    if (k >= view->count) {
                        break;
                    }
                    card = Ov006_GetShownCard(store, page->list, k, view->pictures);
                    limit = Card_GetDeckLimit(card);
                    isNew = Card_IsNew(card);
                    amount = AMOUNT(page->list);
                    if (page->list == LIST_RELATED) {
                        y = 89 + i * LIST_ROW_STEP;
                        x = xpos;
                    } else {
                        y = 57 + i * LIST_ROW_STEP;
                        x = xpos;
                    }
                    if (limit < MAX_COPIES && page->mode != PAGE_CARD_LIST) {
                        SIGN(limit, x - 10, y - 13);
                    }
                    if (isNew && page->mode != PAGE_LIMIT_LIST) {
                        SIGN(GLYPH_NEW, x + 2, y - 13);
                    }
                    if (page->list == LIST_TRUNK && page->mode != PAGE_LIMIT_LIST
                            && page->mode != PAGE_CARD_LIST) {
                        Ov006_DrawGlyph(glyphs, GLYPHS_SMALL, amount, x + 5, y + 6);
                    }
                    xpos += LIST_CARD_STEP;
                    column++;
                } while (column < columns);
            }
        }
    } else {
        Text_SetWidthModeForLanguage(gSave.language);
        for (i = 0; i < rows; i++) {
            int maxWidth;
            int maxChars;
            int x;
            int y;
            int nameX;
            int nameY;
            int row;
            int limit;
            int isNew;
            int level;
            int attack;
            int defence;
            int signedAttack;
            int signedDefence;
            int attribute;
            int type;
            int icon;
            char *name;

            k = view->first + i;
            if (k >= view->count) {
                break;
            }
            card = Ov006_GetShownCard(&gOv006_CardStore, page->list, k, view->pictures);
            limit = Card_GetDeckLimit(card);
            isNew = Card_IsNew(card);
            level = Card_GetLevel(card);
            attack = Card_GetAttack(card);
            defence = Card_GetDefence(card);
            signedAttack = (short)Card_GetAttackOrUnknown(card);
            signedDefence = (short)Card_GetDefenceOrUnknown(card);
            attribute = Card_GetAttribute(card);
            type = Card_GetType(card);
            icon = Card_GetIcon(card);
            if (page->list == LIST_RELATED) {
                x = 14;
                y = 89 + i * LIST_ROW_STEP;
                nameX = 28;
                nameY = 76 + i * LIST_ROW_STEP;
                row = i + 1;
            } else {
                x = 14;
                y = 57 + i * LIST_ROW_STEP;
                nameX = 28;
                nameY = 44 + i * LIST_ROW_STEP;
                row = i;
            }
            /* The room for the name, in bytes for Japanese and in pixels for the others: less where
             * there is a button for related cards. */
            if (page->mode == PAGE_DECK_EDIT && page->list != LIST_RELATED) {
                if (view->hasRelated[i] > 0) {
                    maxChars = 26;
                    maxWidth = 156;
                } else {
                    maxChars = 30;
                    maxWidth = 180;
                }
            } else {
                maxChars = 32;
                maxWidth = 192;
            }
            name = Card_GetName(card);
            if (gSave.language == LANGUAGE_JAPANESE) {
                if (Runtime_GetStringLength(name) > maxChars) {
                    int length = maxChars - 2;

                    MI_CpuCopyBytes(name, buffer, length);
                    name = buffer;
                    name[length] = '.';
                    name[length + 1] = '.';
                    name[length + 2] = 0;
                }
                TEXT(name, nameX, nameY);
            } else {
                int len;
                int width;

                len = Runtime_GetStringLength(name);
                width = Text_GetWidthWithSpaces(name, NAME_SIZE, NAME_SPACE);
                if (width > maxWidth || (len > 0 && width <= 0)) {
                    char *end;

                    if (len >= 34) {
                        len = 34;
                    }
                    end = buffer + len;
                    /* Without the cast to int the loop has other registers. */
                    do {
                        len--;
                        MI_CpuCopyBytes(name, buffer, len);
                        *--end = 0;
                    } while (Text_GetWidthWithSpaces((char *)(int)buffer, NAME_SIZE, NAME_SPACE)
                             > maxWidth - 12);
                    name = buffer;
                    name[len] = '.';
                    name[len + 1] = '.';
                    name[len + 2] = 0;
                }
                Text_SetSpaceWidth(&page->text, NAME_SPACE);
                TEXT(name, nameX, nameY);
                Text_SetSpaceWidth(&page->text, -1);
            }
            if (limit < MAX_COPIES && page->mode != PAGE_CARD_LIST) {
                SIGN(limit, x - 10, y - 13);
            }
            if (isNew && page->mode != PAGE_LIMIT_LIST) {
                SIGN(GLYPH_NEW, x + 2, y - 13);
            }
            if (Card_WasObtained(card) != 0 || page->mode != PAGE_CARD_LIST) {
                switch (page->mode) {
                case PAGE_TRADE_LIST:
                    TILE(row, MAP_AT(5, 8), ICON_TILE(TILE_TRUNK));
                    TILE(row, MAP_AT(7, 8), ICON_TILE(TILE_TRADE));
                    break;
                case PAGE_SIDE_EXCHANGE:
                case PAGE_RECIPE:
                    TILE(row, MAP_AT(5, 8), ICON_TILE(TILE_DECK));
                    TILE(row, MAP_AT(7, 8), ICON_TILE(TILE_SIDE));
                    break;
                case PAGE_LIMIT_LIST:
                case PAGE_CARD_LIST:
                    break;
                case PAGE_DECK_EDIT:
                case PAGE_DECK_TUNE:
                default:
                    TILE(row, MAP_AT(3, 8), ICON_TILE(TILE_TRUNK));
                    TILE(row, MAP_AT(5, 8), ICON_TILE(TILE_DECK));
                    TILE(row, MAP_AT(7, 8), ICON_TILE(TILE_SIDE));
                    break;
                }
                if (Card_IsMonster(card)) {
                    TILE(row, MAP_AT(15, 8), ICON_TILE(TILE_LEVEL));
                    TILE(row, MAP_AT(18, 8), ICON_TILE(TILE_ATTACK));
                    TILE(row, MAP_AT(24, 8), ICON_TILE(TILE_DEFENCE));
                }
                switch (page->mode) {
                case PAGE_TRADE_LIST:
                    k = AMOUNT(LIST_TRUNK);
                    TILE(row, MAP_AT(6, 8), DIGIT_TILE(k));
                    k = AMOUNT(LIST_DECK);
                    TILE(row, MAP_AT(8, 8), DIGIT_TILE(k));
                    break;
                case PAGE_SIDE_EXCHANGE:
                case PAGE_RECIPE:
                    k = AMOUNT(LIST_DECK);
                    k += AMOUNT(LIST_FUSION);
                    TILE(row, MAP_AT(6, 8), DIGIT_TILE(k));
                    k = AMOUNT(LIST_SIDE);
                    TILE(row, MAP_AT(8, 8), DIGIT_TILE(k));
                    break;
                case PAGE_LIMIT_LIST:
                case PAGE_CARD_LIST:
                    break;
                case PAGE_DECK_EDIT:
                case PAGE_DECK_TUNE:
                default:
                    k = AMOUNT(LIST_TRUNK);
                    TILE(row, MAP_AT(4, 8), DIGIT_TILE(k));
                    k = AMOUNT(LIST_DECK);
                    k += AMOUNT(LIST_FUSION);
                    TILE(row, MAP_AT(6, 8), DIGIT_TILE(k));
                    k = AMOUNT(LIST_SIDE);
                    TILE(row, MAP_AT(8, 8), DIGIT_TILE(k));
                    break;
                }
                if (Card_IsMonster(card)) {
                    TILE(row, MAP_AT(16, 8), DIGIT_TILE(level));
                    if (signedAttack < 0) {
                        TILE(row, MAP_AT(22, 8), DIGIT_TILE(GLYPH_QUESTION_MARK));
                    } else {
                        /* Four digits, without zeros in front; the same below and for the card
                         * above the rows. */
                        int j;
                        int divisor = 1000;
                        int digit;

                        for (j = 0; j < 4; j++) {
                            if (attack >= divisor || (attack == 0 && divisor == 1)) {
                                digit = attack % (divisor * 10) / divisor + TILE_DIGITS;
                            } else {
                                digit = 0;
                            }
                            TILE_IN_ROW(row, j, MAP_AT(19, 8), digit | MAP_PALETTE(PALETTE_DIGITS));
                            divisor /= 10;
                        }
                    }
                    if (signedDefence < 0) {
                        TILE(row, MAP_AT(28, 8), DIGIT_TILE(GLYPH_QUESTION_MARK));
                    } else {
                        int j;
                        int divisor = 1000;
                        int digit;

                        for (j = 0; j < 4; j++) {
                            if (defence >= divisor || (defence == 0 && divisor == 1)) {
                                digit = defence % (divisor * 10) / divisor + TILE_DIGITS;
                            } else {
                                digit = 0;
                            }
                            TILE_IN_ROW(row, j, MAP_AT(25, 8), digit | MAP_PALETTE(PALETTE_DIGITS));
                            divisor /= 10;
                        }
                    }
                }
                Ov006_LoadAttributeIcon(page, attribute, i);
                k = TILE_ATTRIBUTES + i * 4;
                TILE(row, MAP_AT(10, 7), k | MAP_PALETTE(i + PALETTE_ATTRIBUTES));
                TILE(row, MAP_AT(11, 7), (k + 1) | MAP_PALETTE(i + PALETTE_ATTRIBUTES));
                TILE(row, MAP_AT(10, 8), (k + 2) | MAP_PALETTE(i + PALETTE_ATTRIBUTES));
                TILE(row, MAP_AT(11, 8), (k + 3) | MAP_PALETTE(i + PALETTE_ATTRIBUTES));
                if (Card_IsMonster(card)) {
                    Ov006_LoadTypeIcon(page, type, i);
                } else {
                    Ov006_LoadSpellTrapIcon(page, icon, i);
                }
                k = TILE_TYPES + i * 4;
                TILE(row, MAP_AT(12, 7), k | MAP_PALETTE(i + PALETTE_TYPES));
                TILE(row, MAP_AT(13, 7), (k + 1) | MAP_PALETTE(i + PALETTE_TYPES));
                TILE(row, MAP_AT(12, 8), (k + 2) | MAP_PALETTE(i + PALETTE_TYPES));
                TILE(row, MAP_AT(13, 8), (k + 3) | MAP_PALETTE(i + PALETTE_TYPES));
            }
        }
    }
    if (page->list == LIST_RELATED && page->drawRelatedTo != 0) {
        char *name;
        int limit;
        int isNew;
        int level;
        int attack;
        int defence;
        int signedAttack;
        int signedDefence;
        int attribute;
        int type;
        int icon;
        int x = 14;
        int y = 57;
        Glyphs *glyphs = &gOv006_Glyphs;

        Text_SetWidthModeForLanguage(gSave.language);
        card = page->relatedTo;
        limit = Card_GetDeckLimit(card);
        isNew = Card_IsNew(card);
        level = Card_GetLevel(card);
        attack = Card_GetAttack(card);
        defence = Card_GetDefence(card);
        signedAttack = (short)Card_GetAttackOrUnknown(card);
        signedDefence = (short)Card_GetDefenceOrUnknown(card);
        attribute = Card_GetAttribute(card);
        type = Card_GetType(card);
        icon = Card_GetIcon(card);
        name = Card_GetName(card);
        if (gSave.language == LANGUAGE_JAPANESE) {
            if (Runtime_GetStringLength(name) > 32) {
                MI_CpuCopyBytes(name, relatedBuffer, 30);
                relatedBuffer[30] = '.';
                relatedBuffer[31] = '.';
                relatedBuffer[32] = 0;
                name = relatedBuffer;
            }
            TEXT(name, 28, 44);
        } else {
            int len;
            int width;

            len = Runtime_GetStringLength(name);
            width = Text_GetWidthWithSpaces(name, NAME_SIZE, NAME_SPACE);
            if (width > 192 || (len > 0 && width <= 0)) {
                len = len >= 34 ? 34 : len;
                do {
                    len--;
                    MI_CpuCopyBytes(name, relatedBuffer, len);
                    relatedBuffer[len] = 0;
                } while (Text_GetWidthWithSpaces(relatedBuffer, NAME_SIZE, NAME_SPACE) > 180);
                relatedBuffer[len] = '.';
                (relatedBuffer + 1)[len] = '.';
                (relatedBuffer + 2)[len] = 0;
                name = relatedBuffer;
            }
            Text_SetSpaceWidth(&page->text, NAME_SPACE);
            TEXT(name, 28, 44);
            Text_SetSpaceWidth(&page->text, -1);
        }
        if (limit < MAX_COPIES) {
            Ov006_DrawGlyph(glyphs, GLYPHS_LIMIT, limit, x - 10, y - 13);
        }
        if (isNew) {
            Ov006_DrawGlyph(glyphs, GLYPHS_LIMIT, GLYPH_NEW, x + 2, y - 13);
        }
        TILE(0, MAP_AT(3, 8), ICON_TILE(TILE_TRUNK));
        TILE(0, MAP_AT(5, 8), ICON_TILE(TILE_DECK));
        TILE(0, MAP_AT(7, 8), ICON_TILE(TILE_SIDE));
        if (Card_IsMonster(card)) {
            TILE(0, MAP_AT(15, 8), ICON_TILE(TILE_LEVEL));
            TILE(0, MAP_AT(18, 8), ICON_TILE(TILE_ATTACK));
            TILE(0, MAP_AT(24, 8), ICON_TILE(TILE_DEFENCE));
        }
        k = AMOUNT(LIST_TRUNK);
        TILE(0, MAP_AT(4, 8), DIGIT_TILE(k));
        k = AMOUNT(LIST_DECK);
        k += AMOUNT(LIST_FUSION);
        TILE(0, MAP_AT(6, 8), DIGIT_TILE(k));
        k = AMOUNT(LIST_SIDE);
        TILE(0, MAP_AT(8, 8), DIGIT_TILE(k));
        if (Card_IsMonster(card)) {
            TILE(0, MAP_AT(16, 8), DIGIT_TILE(level));
            if (signedAttack < 0) {
                TILE(0, MAP_AT(22, 8), DIGIT_TILE(GLYPH_QUESTION_MARK));
            } else {
                int divisor = 1000;
                int j;
                int digit;

                for (j = 0; j < 4; j++) {
                    if (attack >= divisor || (attack == 0 && divisor == 1)) {
                        digit = attack % (divisor * 10) / divisor + TILE_DIGITS;
                    } else {
                        digit = 0;
                    }
                    TILE_IN_ROW(0, j, MAP_AT(19, 8), digit | MAP_PALETTE(PALETTE_DIGITS));
                    divisor /= 10;
                }
            }
            if (signedDefence < 0) {
                TILE(0, MAP_AT(28, 8), DIGIT_TILE(GLYPH_QUESTION_MARK));
            } else {
                int j;
                int divisor = 1000;
                int digit;

                for (j = 0; j < 4; j++) {
                    if (defence >= divisor || (defence == 0 && divisor == 1)) {
                        digit = defence % (divisor * 10) / divisor + TILE_DIGITS;
                    } else {
                        digit = 0;
                    }
                    TILE_IN_ROW(0, j, MAP_AT(25, 8), digit | MAP_PALETTE(PALETTE_DIGITS));
                    divisor /= 10;
                }
            }
        }
        Ov006_LoadAttributeIcon(page, attribute, RELATED_TO_ICONS);
        TILE(0, MAP_AT(10, 7), ATTRIBUTE_TILE(RELATED_TO_ICONS, 0));
        TILE(0, MAP_AT(11, 7), ATTRIBUTE_TILE(RELATED_TO_ICONS, 1));
        TILE(0, MAP_AT(10, 8), ATTRIBUTE_TILE(RELATED_TO_ICONS, 2));
        TILE(0, MAP_AT(11, 8), ATTRIBUTE_TILE(RELATED_TO_ICONS, 3));
        if (Card_IsMonster(card)) {
            Ov006_LoadTypeIcon(page, type, RELATED_TO_ICONS);
        } else {
            Ov006_LoadSpellTrapIcon(page, icon, RELATED_TO_ICONS);
        }
        TILE(0, MAP_AT(12, 7), TYPE_TILE(RELATED_TO_ICONS, 0));
        TILE(0, MAP_AT(13, 7), TYPE_TILE(RELATED_TO_ICONS, 1));
        TILE(0, MAP_AT(12, 8), TYPE_TILE(RELATED_TO_ICONS, 2));
        TILE(0, MAP_AT(13, 8), TYPE_TILE(RELATED_TO_ICONS, 3));
        page->drawRelatedTo = 0;
    }
    return 1;
}
