#include "../game/ov006_core.h"

extern const char gOv006_FormatTwoTexts[];      /* "%s %s" */

/* In the list of all cards: the pack that the chosen one is from. */
int Ov006_DrawCardPack(ListPage *page) {
    CardStore *store = &gOv006_CardStore;
    char *tiles = (char *)G2S_GetBG3CharPtr() + TEXT_TILES(0, 0);
    ListView *view = &page->views[page->list];
    char *label;
    char *name;
    u32 pack;
    int index;
    int card;
    int x;
    int width;
    char text[64];

    if (page->mode != PAGE_CARD_LIST) {
        return 1;
    }
    MIi_CpuClearFast(0, tiles + MAP_AT(0, 21) * TILE_SIZE, MAP_AT(0, 4) * TILE_SIZE);
    if (store->shownNumber != 0) {
        return 1;
    }
    index = Ov006_GetSelectedIndex(page, page->list);
    if (index < 0) {
        return 1;
    }
    card = Ov006_GetShownCard(store, page->list, index, view->pictures);
    if (card == 0) {
        return 1;
    }
    pack = Card_GetPack(card);
    Text_SetLanguage(gSave.language);
    Text_SetSpaceWidth(&page->text, 5);
    if (pack != 0 && (Save_TestPackFlag(pack - 1) != 0 || Card_HasPackMark(card) != 0)) {
        label = GameText_Get(TEXT_FOUND_IN);
        name = PackText_GetName(pack);
    } else {
        label = 0;
        name = 0;
    }
    if (gSave.language == LANGUAGE_JAPANESE && label != 0 && name != 0) {
        OS_SPrintf(text, gOv006_FormatTwoTexts, label, name);
        Text_Draw(&page->text, text, tiles, 6, 177, 12);
    }
    if (gSave.language != LANGUAGE_JAPANESE && label != 0 && name != 0) {
        width = Text_GetWidthWithSpaces(label, 12, 5);
        x = 6;
        if (x + width > 174) {
            x = 174 - width;
            if (x < 1) {
                x = 1;
                Text_SetSpaceWidth(&page->text, 4);
            }
        }
        Text_Draw(&page->text, label, tiles, x, 170, 12);
        Text_SetSpaceWidth(&page->text, 5);
        x = 170 - Text_GetWidthWithSpaces(name, 12, 5);
        if (x < 1) {
            x = 1;
        }
        Text_Draw(&page->text, name, tiles, x, 182, 12);
    }
    Text_SetSpaceWidth(&page->text, -1);
    return 1;
}
