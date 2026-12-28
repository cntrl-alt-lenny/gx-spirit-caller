#include "../game/ov006_core.h"

/* Does what page->button stands for. Returns 1 when the page ends with that. */
int Ov006_PressListButton(ListPage *page) {
    CardStore *store = &gOv006_CardStore;
    ListView *view = &page->views[page->list];
    int newRows = 0;
    int done = 0;

    switch (page->button) {
    case BUTTON_BACK:
        switch (page->mode) {
        case PAGE_DECK_EDIT:
        case PAGE_DECK_TUNE:
            if (page->list == LIST_RELATED) {
                PLAY_SOUND(SOUND_CANCEL);
                page->list = page->listBefore;
                newRows = 1;
                Ov006_UpdateListBackground(page);
                Ov006_DrawKindCounts(page);
                Ov006_UpdateListButtons(page, 0, 1, 0, 0);
            } else {
                if (Ov006_AskToFinishDeck(page)) {
                    PLAY_SOUND(SOUND_DECIDE2);
                } else {
                    PLAY_SOUND(SOUND_UNABLE);
                }
            }
            break;
        case PAGE_SIDE_EXCHANGE:
            if (Ov006_AskToFinishSideExchange(page)) {
                PLAY_SOUND(SOUND_DECIDE2);
            } else {
                PLAY_SOUND(SOUND_UNABLE);
            }
            break;
        case PAGE_TRADE_LIST:
            Ov006_AskToFinishTradeList(page);
            PLAY_SOUND(SOUND_DECIDE2);
            break;
        default:
            PLAY_SOUND(SOUND_RETURN);
            page->result = LIST_RESULT_BACK;
            done = 1;
            break;
        }
        break;
    case BUTTON_RECIPES:
        PLAY_SOUND(SOUND_DECIDE);
        done = 1;
        page->result = LIST_RESULT_RECIPES;
        break;
    case BUTTON_VIEW:
        PLAY_SOUND(SOUND_DECIDE2);
        Ov006_ToggleListView(page);
        newRows = 1;
        break;
    case BUTTON_MORE_TEXT:
        PLAY_SOUND(SOUND_CARD_OPEN);
        Ov006_TurnCardTextPage(&gOv006_CardInfo);
        break;
    case BUTTON_TURN_INFO:
        PLAY_SOUND(SOUND_DECIDE2);
        Ov006_SetInfoSecondView(&gOv006_CardInfo, !Ov006_IsInfoSecondView(&gOv006_CardInfo));
        break;
    case BUTTON_TURN_MODEL:
        PLAY_SOUND(SOUND_DECIDE2);
        Ov006_SetModelSecondView(&gOv006_ModelView, !Ov006_IsModelSecondView(&gOv006_ModelView));
        break;
    default:
        if (page->button == BUTTON_SORT || page->button == BUTTON_JUMP
                || (page->button >= BUTTON_FILTER_FRAME && page->button <= BUTTON_FILTER_MARK)) {
            if (Ov006_OpenListMenu(page)) {
                PLAY_SOUND(SOUND_DECIDE2);
            }
        } else if (page->button == BUTTON_CLEAR_FILTERS) {
            if (page->hasFilter) {
                PLAY_SOUND(SOUND_DECIDE);
                page->request.kind = LIST_REQUEST_FILTER;
                page->request.a = NO_FILTER;
                page->request.b = NO_FILTER;
            } else {
                PLAY_SOUND(SOUND_UNABLE);
            }
        } else if (page->button >= BUTTON_FIRST_RELATED && page->button <= BUTTON_LAST_RELATED) {
            int card;

            PLAY_SOUND(SOUND_DECIDE2);
            card = Ov006_GetShownCard(store, page->list,
                view->first + (page->button - BUTTON_FIRST_RELATED), view->pictures);
            page->request.kind = LIST_REQUEST_RELATED;
            page->request.a = card;
        } else if (page->button >= BUTTON_FIRST_MARK && page->button <= BUTTON_LAST_MARK) {
            int card;

            PLAY_SOUND(SOUND_DECIDE2);
            card = Ov006_GetShownCard(store, page->list,
                view->first + (page->button - BUTTON_FIRST_MARK), view->pictures);
            page->request.kind = LIST_REQUEST_MARK;
            page->request.a = card;
        } else if (page->button >= BUTTON_FIRST_LIST && page->button <= BUTTON_LAST_LIST) {
            int old = page->list;

            page->list = page->button - BUTTON_FIRST_LIST;
            if (page->list != old) {
                PLAY_SOUND(SOUND_TAB);
                newRows = 1;
                Ov006_UpdateListBackground(page);
                Ov006_DrawKindCounts(page);
                if (page->mode == PAGE_LIMIT_LIST) {
                    Ov006_DrawLimitName(page);
                }
                Ov006_UpdateListButtons(page, 0, 1, 0, 0);
            }
        }
        break;
    }
    if (newRows) {
        Ov006_UpdateListView(page);
        Ov006_SetUpListScrollBar(page);
        Ov006_UpdateListCards(page);
        Ov006_DrawListRows(page);
        gSharedState.finishLoads = 1;
    }
    return done;
}
