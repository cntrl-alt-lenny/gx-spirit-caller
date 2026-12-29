#include "../game/ov006_core.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

/* What is still to be done in the exchange, and the words before the clock. */
int Ov006_DrawSideDifference(ListPage *page) {
    char text[64];
    u8 number[32];
    char *tiles;
    CardStore *store = &gOv006_CardStore;
    char *string;
    int difference;
    int width;
    int x;
    int y;

    tiles = G2S_GetBG3CharPtr();
    difference = store->amounts[LIST_DECK] - store->firstAmounts[LIST_DECK];
    MIi_CpuClearFast(0, tiles + TEXT_TILES(0, 0), MAP_AT(0, 4) * TILE_SIZE);
    Text_SetWidthModeForLanguage(gSave.language);
    if (gSave.language == LANGUAGE_JAPANESE) {
        Text_SetSpacing(&page->text, 9, 0);
    } else {
        Text_SetSpaceWidth(&page->text, 5);
    }
    if (gSave.language != LANGUAGE_JAPANESE) {
        string = GameText_Get(TEXT_EXCHANGE);
    } else if (difference == 0) {
        string = GameText_Get(TEXT_CAN_EXCHANGE);
    } else if (difference < 0) {
        if (gSave.language == LANGUAGE_JAPANESE) {
            Ov006_PrintWideNumber(store, number, ABS(difference));
        } else {
            Ov006_PrintNumber(store, (char *)number, ABS(difference));
        }
        OS_SPrintf(text, GameText_Get(TEXT_MOVE_TO_DECK), number);
        string = text;
    } else {
        if (gSave.language == LANGUAGE_JAPANESE) {
            Ov006_PrintWideNumber(store, number, difference);
        } else {
            Ov006_PrintNumber(store, (char *)number, difference);
        }
        OS_SPrintf(text, GameText_Get(TEXT_MOVE_TO_SIDE), number);
        string = text;
    }
    if (gSave.language == LANGUAGE_JAPANESE) {
        width = Text_GetWidthWithAdvance(string, 10, 9);
    } else {
        width = Text_GetWidthWithSpaces(string, 10, 5);
    }
    if (page->timed) {
        x = 165 - width / 2;
        y = 7;
    } else {
        x = 165 - width / 2;
        y = 13;
    }
    Text_Draw(&page->text, string, tiles + TEXT_TILES(0, 0), x, y, 10);
    if (page->timed != 0) {
        string = GameText_Get(TEXT_TIME_REMAINING);
        if (gSave.language == LANGUAGE_JAPANESE) {
            width = Text_GetWidthWithAdvance(string, 10, 9);
        } else {
            width = Text_GetWidthWithSpaces(string, 10, 5);
        }
        x = 171 - width;
        if (gSave.language != LANGUAGE_JAPANESE) {
            x += 16;
        }
        Text_Draw(&page->text, string, tiles + TEXT_TILES(0, 0), x, 22, 10);
    }
    Text_SetSpacing(&page->text, 0, 0);
    Text_SetSpaceWidth(&page->text, -1);
    return 1;
}
