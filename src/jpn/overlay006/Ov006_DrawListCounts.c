#include "../game/ov006_tables.h"

/* CardStore.amounts[list]; as a member the sum of the address has another order. */
#define AMOUNT(list) \
    (*(u16 *)((u32)&gOv006_CardStore + (u32)(list) * 2 + (u32)((CardStore *)0)->amounts))

/* How many copies are in each list, in large digits. When filters hide some of them, the number on
 * the page and a slash come before the number of all, and that has small digits from 100 on. */
int Ov006_DrawListCounts(ListPage *page) {
    Glyphs *glyphs = &gOv006_Glyphs;
    char *tiles = (char *)G2S_GetBG3CharPtr() + TEXT_TILES(0, 0);
    int x;
    int last;
    int i;
    ScreenPoint *place;
    int divisor;
    int y;
    int n;
    int value;
    int isFiltered;
    int smallX;
    int largeX;
    int all;

    if (page->mode == PAGE_CARD_LIST) {
        return 1;
    }
    MIi_CpuClearFast(0, tiles + MAP_AT(0, 23) * TILE_SIZE, MAP_AT(0, 2) * TILE_SIZE);
    Ov006_SetGlyphTarget(glyphs, &page->text, tiles);
    switch (page->mode) {
    case PAGE_DECK_EDIT:
    case PAGE_DECK_TUNE:
    case PAGE_LIMIT_LIST:
        i = 0;
        last = 3;
        break;
    case PAGE_SIDE_EXCHANGE:
        i = 1;
        last = 2;
        break;
    case PAGE_TRADE_LIST:
        i = 0;
        last = 1;
        break;
    case PAGE_CARD_LIST:
        i = 0;
        last = 0;
        break;
    default:
        i = 1;
        last = 3;
        break;
    }
    for (; i <= last; i++) {
        switch (page->mode) {
        case PAGE_DECK_EDIT:
        case PAGE_DECK_TUNE:
        case PAGE_LIMIT_LIST:
            place = &gOv006_ListCountsDeckEdit[i];
            break;
        case PAGE_SIDE_EXCHANGE:
            place = &gOv006_ListCountsSideExchange[i];
            break;
        case PAGE_TRADE_LIST:
            place = &gOv006_ListCountsTradeList[i];
            break;
        case PAGE_CARD_LIST:
        default:
            place = &gOv006_ListCountsRecipe[i];
            break;
        }
        x = place->x;
        y = place->y + 3;
        all = AMOUNT(i);
        isFiltered = Ov006_GetShownCount(&gOv006_CardStore, i, 1) < all;
        value = AMOUNT(i);
        smallX = x + 15;
        largeX = x;
        for (divisor = 10000, n = 0; n < 5; divisor /= 10, smallX += 4, largeX += 7, n++) {
            if (value >= divisor || (value == 0 && divisor == 1)) {
                if (isFiltered && value >= 100) {
                    Ov006_DrawGlyph(glyphs, GLYPHS_SMALL, value % (divisor * 10) / divisor, smallX,
                        y + 1);
                } else {
                    Ov006_DrawGlyph(glyphs, GLYPHS_LARGE, value % (divisor * 10) / divisor, largeX,
                        y);
                }
            }
        }
        if (isFiltered) {
            int start;
            int shown;

            if (i == 0) {
                if (value >= 10000) {
                    start = -11;
                } else if (value >= 1000) {
                    start = -8;
                } else {
                    start = -6;
                }
            } else {
                start = -6;
            }
            shown = Ov006_GetShownCount(&gOv006_CardStore, i, 1);
            for (divisor = 10000, n = 0; n < 5; divisor /= 10, n++) {
                if (shown >= divisor || (shown == 0 && divisor == 1)) {
                    Ov006_DrawGlyph(glyphs, GLYPHS_SMALL, shown % (divisor * 10) / divisor,
                        x + start + n * 4, y);
                }
            }
            Ov006_DrawGlyph(glyphs, GLYPHS_SMALL, GLYPH_SLASH, x + start + 21, y);
        }
    }
    return 1;
}
