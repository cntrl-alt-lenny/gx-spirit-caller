#include "../game/ov006_core.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

/* How many more cards can be chosen for the trade. */
int Ov006_DrawTradeCount(ListPage *page) {
    char text[64];
    u8 number[32];
    char *tiles;
    CardStore *store = &gOv006_CardStore;
    char *string;
    int count;
    int width;

    tiles = G2S_GetBG3CharPtr();
    count = store->amounts[LIST_DECK];
    MIi_CpuClearFast(0, tiles + TEXT_TILES(0, 0), MAP_AT(0, 2) * TILE_SIZE);
    Text_SetWidthModeForLanguage(gSave.language);
    if (gSave.language == LANGUAGE_JAPANESE) {
        Text_SetSpacing(&page->text, 9, 0);
    } else {
        Text_SetSpaceWidth(&page->text, 5);
    }
    if (gSave.language != LANGUAGE_JAPANESE) {
        string = GameText_Get(TEXT_TRADE_TITLE);
    } else if (count == 0) {
        string = GameText_Get(TEXT_SELECT_FOR_TRADE);
    } else if (count < MAX_TRADE) {
        if (gSave.language == LANGUAGE_JAPANESE) {
            Ov006_PrintWideNumber(store, number, ABS(MAX_TRADE - count));
        } else {
            Ov006_PrintNumber(store, (char *)number, ABS(MAX_TRADE - count));
        }
        OS_SPrintf(text, GameText_Get(TEXT_CAN_SELECT_MORE), number);
        string = text;
    } else {
        string = GameText_Get(TEXT_CANNOT_SELECT_MORE);
    }
    if (gSave.language == LANGUAGE_JAPANESE) {
        width = Text_GetWidthWithAdvance(string, 10, 9);
    } else {
        width = Text_GetWidthWithSpaces(string, 10, 5);
    }
    Text_Draw(&page->text, string, tiles + TEXT_TILES(0, 0), 164 - width / 2, 4, 10);
    Text_SetSpacing(&page->text, 0, 0);
    Text_SetSpaceWidth(&page->text, -1);
    return 1;
}
