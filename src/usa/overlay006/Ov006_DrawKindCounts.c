#include "../game/ov006_tables.h"

/* How many cards of each kind the list has. A dash stands for kinds that cannot be in it, except
 * among the limited cards. */
int Ov006_DrawKindCounts(ListPage *page) {
    Glyphs *glyphs = &gOv006_Glyphs;
    char *tiles = G2S_GetBG3CharPtr();
    int divisor;
    int y;
    int j;
    int value;
    ScreenPoint *place;
    int x;
    int i;

    MIi_CpuClearFast(0, tiles + TEXT_TILES(0, 4), MAP_COLUMNS * TILE_SIZE);
    for (x = 0; x < MAP_COLUMNS; x++) {
        Fill32(0, tiles + TEXT_TILES(0, 5) + x * TILE_SIZE, 4);
    }
    if (page->list == LIST_RELATED) {
        return 1;
    }
    Ov006_SetGlyphTarget(glyphs, &page->text, tiles + TEXT_TILES(0, 0));

    for (i = 0; i < KINDS; i++) {
        int left;

        place = &gOv006_KindCounts[i];
        left = place->x;
        y = place->y + 3;

        if (gOv006_KindCountsHidden[page->list][i] == 0 || page->mode == PAGE_LIMIT_LIST) {
            divisor = 1000;
            value = gOv006_CardStore.kindCounts[page->list][(u32)i];
            x = left + (value < 1000 ? 0 : -1);

            for (j = 0; j < 4; j++) {
                if (value >= divisor || (value == 0 && divisor == 1)) {
                    Ov006_DrawGlyph(glyphs, GLYPHS_SMALL, value % (divisor * 10) / divisor, x, y);
                    x += 4;
                }
                divisor /= 10;
            }
        } else {
            Ov006_DrawGlyph(glyphs, GLYPHS_SMALL, GLYPH_DASH, left, y);
        }
    }
    return 1;
}
