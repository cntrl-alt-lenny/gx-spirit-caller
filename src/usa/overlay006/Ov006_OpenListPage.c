#include "../game/ov006_core.h"

extern const u32 gListPageScript[];               /* the script of the page */

int Ov006_OpenListPage(ListPage *page) {
    int i;
    char *path;

    Script_Start(page->script = Script_Open(gListPageScript));

    page->noPath[0] = 0;
    Script_SetPath(0, page->noPath);

    path = page->cardPaths[0];
    for (i = 0; i < LIST_ROWS * LIST_COLUMNS; i++) {
        *path = 0;
        Script_SetPath(i + 1, path);
        path += sizeof(page->cardPaths[0]);
    }

    Ov006_UpdateListBackground(page);
    Ov006_UpdateListCursors(page);
    Ov006_UpdateListCards(page);
    Ov006_SetUpListScrollBar(page);
    Ov006_UpdateListButtons(page, 1, 1, 1, 1);

    if (page->mode == PAGE_SIDE_EXCHANGE) {
        Ov006_UpdateTimeAndDifference(page, 1, 1);
    }
    Ov006_UpdateListIcons(page, 1, 1);
    Ov006_InitListText(page);

    switch (page->mode) {
    case PAGE_SIDE_EXCHANGE:
        Ov006_DrawSideDifference(page);
        break;
    case PAGE_TRADE_LIST:
        Ov006_DrawTradeCount(page);
        break;
    case PAGE_LIMIT_LIST:
        Ov006_DrawLimitName(page);
        break;
    case PAGE_CARD_LIST:
        Ov006_DrawListPackName(page);
        Ov006_DrawCardPack(page);
        break;
    case PAGE_DECK_EDIT:
    case PAGE_DECK_TUNE:
    case PAGE_RECIPE:
    default:
        Ov006_DrawListDeckName(page);
        break;
    }

    Ov006_DrawListRows(page);
    Ov006_DrawKindCounts(page);
    Ov006_DrawListCounts(page);
    Ov006_ShowListText(page, 1);
    Ov006_LoadListIcons(page);

    gSharedState.finishLoads = 1;

    return 1;
}
