#include "game/ov006_core.h"

#define HURRY_SECONDS 20                    /* from then on the clock makes a sound */

/* One frame of the page: runs the request of the last frame, or gives the pen and the keys to the
 * menu, to the dialog, to the card on the pen, or to the page itself. Returns 1 at its end. */
int Ov006_UpdateListInput(ListPage *page) {
    int keys = gKeys.pressed;
    int repeat = gKeys.repeated;
    int repeatedFast = gKeys.repeatedFast;
    int newRows = 0;
    int newCounts = 0;
    int newCard = 0;
    ScrollBar *scrollBar = &gOv005_ScrollBar;
    CardStore *cards = &gOv006_CardStore;
    Popup *popup = &gOv006_Popup;
    Dialog *dialog = &gOv006_Dialog;
    Drag *drag = &gOv006_Drag;
    int secondsLeft, choice, answer, selectedIndex, marked, row;
    int low;
    int high;
    int i;
    int menu, sectionStart, dialogNumber, dropButton;
    int card;
    int dropX;
    int dropY;
    int x;
    int y;
    ListView *view;
    int rows;
    ListView *current;
    int valid;
    Touched dropped;
    Touched touched;
    ListView old;
    ButtonPlace *place;

    page->button = NO_BUTTON;
    if (page->mode == PAGE_SIDE_EXCHANGE && page->timed) {
        secondsLeft = Ov006_GetSecondsLeft(page);
        if (secondsLeft >= 0 && secondsLeft <= HURRY_SECONDS && secondsLeft != page->secondsLeft) {
            PLAY_SOUND(SOUND_TIME_HURRY);
        }
        page->secondsLeft = secondsLeft;
    }
    if (page->request.kind) {
        if (Ov006_RunListRequest(page)) {
            Ov006_UpdateListView(page);
            Ov006_SetUpListScrollBar(page);
            newRows = 1;
            newCounts = 1;
        }
    } else if (IsPopupOpen(popup)) {
        if (Ov006_UpdatePopup(popup)) {
            view = &page->views[page->list];
            choice = popup->choice;
            menu = popup->menu;
            if (choice >= 0) {
                switch (menu) {
                case MENU_MOVE:
                case MENU_TRUNK_CARD:
                case MENU_TRUNK_FUSION_CARD:
                case MENU_MISSING_CARD:
                case MENU_DECK_CARD:
                case MENU_SIDE_CARD:
                case MENU_FUSION_CARD:
                case MENU_RELATED_CARD:
                case MENU_RELATED_FUSION_CARD:
                case MENU_EXCHANGE_DECK_CARD:
                case MENU_EXCHANGE_SIDE_CARD:
                case MENU_TRUNK_TRADE_CARD:
                case MENU_TRADE_CARD:
                    switch (choice) {
                    case ITEM_TO_TRUNK:
                        i = LIST_TRUNK;
                        goto moveCard;
                    case ITEM_TO_DECK:
                    case ITEM_TO_TRADE:
                        i = LIST_DECK;
                        goto moveCard;
                    case ITEM_TO_SIDE:
                        i = LIST_SIDE;
                        goto moveCard;
                    case ITEM_TO_FUSION:
                        i = LIST_FUSION;
                    moveCard:
                        page->request.kind = LIST_REQUEST_MOVE;
                        page->request.a = i;
                        page->request.b = page->list;
                        if (page->list == LIST_RELATED) {
                            page->request.b = popup->from;
                        }
                        break;
                    case ITEM_RELATED:
                        card = Ov006_GetSelectedIndex(page, page->list);
                        card = Ov006_GetShownCard(cards, page->list, card, view->pictures);
                        page->request.kind = LIST_REQUEST_RELATED;
                        page->request.a = card;
                        break;
                    case ITEM_MARK_OFF:
                    case ITEM_MARK_ON:
                        card = Ov006_GetSelectedIndex(page, page->list);
                        card = Ov006_GetShownCard(cards, page->list, card, view->pictures);
                        page->request.kind = LIST_REQUEST_MARK;
                        page->request.a = card;
                        break;
                    }
                    break;
                case MENU_SORT:
                    i = Ov006_GetValueOfIcon(popup, ICONS_SORT, choice);
                    if (i != Ov006_GetSortOrder(cards, page->list)) {
                        page->request.kind = LIST_REQUEST_SORT;
                        page->request.a = i;
                    }
                    break;
                case MENU_MARK:
                    i = Ov006_GetValueOfIcon(popup, ICONS_MARK, choice);
                    if (i != Ov006_GetFilter(cards, page->list, FILTER_MARK)) {
                        page->request.kind = LIST_REQUEST_FILTER;
                        page->request.a = FILTER_MARK;
                        page->request.b = i;
                    }
                    break;
                case MENU_FRAME:
                    i = Ov006_GetValueOfIcon(popup, ICONS_FRAME, choice);
                    if (i != Ov006_GetFilter(cards, page->list, FILTER_FRAME)) {
                        page->request.kind = LIST_REQUEST_FILTER;
                        page->request.a = FILTER_FRAME;
                        page->request.b = i;
                    }
                    break;
                case MENU_LEVEL:
                    i = Ov006_GetValueOfIcon(popup, ICONS_LEVEL, choice);
                    if (i != Ov006_GetFilter(cards, page->list, FILTER_LEVEL)) {
                        page->request.kind = LIST_REQUEST_FILTER;
                        page->request.a = FILTER_LEVEL;
                        page->request.b = i;
                    }
                    break;
                case MENU_ATTRIBUTE:
                    i = Ov006_GetValueOfIcon(popup, ICONS_ATTRIBUTE, choice);
                    if (i != Ov006_GetFilter(cards, page->list, FILTER_ATTRIBUTE)) {
                        page->request.kind = LIST_REQUEST_FILTER;
                        page->request.a = FILTER_ATTRIBUTE;
                        page->request.b = i;
                    }
                    break;
                case MENU_TYPE:
                    i = Ov006_GetValueOfIcon(popup, ICONS_TYPE, choice);
                    if (i != Ov006_GetFilter(cards, page->list, FILTER_TYPE)) {
                        page->request.kind = LIST_REQUEST_FILTER;
                        page->request.a = FILTER_TYPE;
                        page->request.b = i;
                    }
                    break;
                case MENU_ICON:
                    i = Ov006_GetValueOfIcon(popup, ICONS_ICON, choice);
                    if (i != Ov006_GetFilter(cards, page->list, FILTER_ICON)) {
                        page->request.kind = LIST_REQUEST_FILTER;
                        page->request.a = FILTER_ICON;
                        page->request.b = i;
                    }
                    break;
                case MENU_GENRE:
                    i = Ov006_GetValueOfIcon(popup, ICONS_GENRE, choice);
                    if (i != Ov006_GetFilter(cards, page->list, FILTER_GENRE)) {
                        page->request.kind = LIST_REQUEST_FILTER;
                        page->request.a = FILTER_GENRE;
                        page->request.b = i;
                    }
                    break;
                case MENU_JUMP_LETTER:
                case MENU_JUMP_FRAME:
                case MENU_JUMP_POINTS:
                case MENU_JUMP_LEVEL:
                case MENU_JUMP_ATTRIBUTE:
                case MENU_JUMP_TYPE:
                case MENU_JUMP_ICON:
                case MENU_JUMP_LIMIT:
                case MENU_JUMP_NEW:
                    sectionStart = Ov006_GetSectionStart(cards, page->list, choice, view->pictures);
                    if (Ov006_SelectIndex(page, page->list, sectionStart)) {
                        newRows = 1;
                    }
                    break;
                }
            }
            if (newRows) {
                Ov006_UpdateListView(page);
                Ov006_SetUpListScrollBar(page);
                newCounts = 1;
            }
            Ov006_ClosePopup(popup);
        }
    } else if (IsDialogOpen(dialog)) {
        if (Ov006_UpdateDialog(dialog)) {
            answer = dialog->answer;
            dialogNumber = dialog->number;
            switch (dialogNumber) {
            case DIALOG_FINISH_SIDE:
            case DIALOG_FINISH_TRADE:
            case DIALOG_FINISH_DECK:
                if (answer == 0) {
                    Ov006_CloseDialog(dialog);
                    page->result = LIST_RESULT_BACK;
                    return 1;
                }
                break;
            case DIALOG_TIME_UP:
                Ov006_CloseDialog(dialog);
                page->result = LIST_RESULT_TIME_UP;
                return 1;
            }
            Ov006_CloseDialog(dialog);
        }
    } else if (drag->active) {
        if (Ov006_UpdateDrag(drag)) {
            Touch_GetPoint(&dropX, &dropY);
            Ov006_FindTouchedInList(page, dropX, dropY, 0, page->list != LIST_RELATED, &dropped);
            if (dropped.kind == TOUCH_BUTTON && (dropButton = dropped.a) >= BUTTON_FIRST_LIST &&
                    dropButton <= BUTTON_LAST_LIST) {
                page->request.kind = LIST_REQUEST_MOVE;
                page->request.a = dropButton - BUTTON_FIRST_LIST;
                page->request.b = page->dragFrom;
            } else if (dropped.kind == TOUCH_LIST) {
                page->request.kind = LIST_REQUEST_MOVE;
                page->request.a = page->list;
                page->request.b = page->dragFrom;
            }
            Ov006_StopDrag(drag);
        }
    } else if (page->ready) {
        /* The pen: the scroll bar, a button or a card, and a card that is picked up. */
        if (Touch_IsHeld() || Touch_IsReleased()) {
            Touch_GetPoint(&x, &y);
            view = &page->views[page->list];
            if (view->scrolls) {
                i = view->first;
                Ov005_UpdateScrollBar(scrollBar);
                view->first = scrollBar->value;
                view->row = scrollBar->offset;
                if (view->first != i) {
                    newRows = 1;
                }
                if (scrollBar->action) {
                    goto checkTime;
                }
            }
            {
                if (Ov006_FindTouchedInList(page, x, y, 1, 0, &touched)) {
                    switch (touched.kind) {
                    case TOUCH_BUTTON:
                        i = touched.a;
                        page->button = i;
                        if (i >= BUTTON_BACK && i <= BUTTON_FILTER_MARK &&
                                i != BUTTON_BACK && i != BUTTON_MORE_TEXT) {
                            int buttonIndex;
                            int buttonCount;
                            ButtonPlace *place;

                            switch (page->mode) {
                            case PAGE_DECK_EDIT:
                            case PAGE_DECK_TUNE:
                                place = gOv006_MenuItemsDeckEdit;
                                buttonCount = DECK_EDIT_PLACES;
                                break;
                            case PAGE_TRADE_LIST:
                                place = gOv006_MenuItemsTradeList;
                                buttonCount = TRADE_LIST_PLACES;
                                break;
                            default:
                                place = gOv006_MenuItemsOther;
                                buttonCount = OTHER_PLACES;
                                break;
                            }
                            for (buttonIndex = 0; buttonIndex < buttonCount; place++, buttonIndex++) {
                                if (place->button == i) {
                                    page->buttonPlace = buttonIndex;
                                    break;
                                }
                            }
                            page->cursorOnList = 0;
                        }
                        if (!view->pictures && touched.a >= BUTTON_FIRST_RELATED
                                && touched.a <= BUTTON_LAST_MARK) {
                            if (touched.a >= BUTTON_FIRST_RELATED
                                    && touched.a <= BUTTON_LAST_RELATED) {
                                row = touched.a - BUTTON_FIRST_RELATED;
                            } else {
                                row = touched.a - BUTTON_FIRST_MARK;
                            }
                            if (row != view->row) {
                                newCard = 1;
                            }
                            view->row = row;
                            page->cursorOnList = 1;
                        }
                        break;
                    case TOUCH_CARD:
                        if (touched.a != view->column || touched.b != view->row) {
                            newCard = 1;
                        }
                        view->column = touched.a;
                        view->row = touched.b;
                        page->cursorOnList = 1;
                        break;
                    }
                }
                if (Touch_IsPressed()) {
                    page->touched.kind = touched.kind;
                    {
                        unsigned long long both;

                        both = touched.both;
                        page->touched.a = (int)both;
                        page->touched.b = (int)(both >> 32);
                    }
                } else if (Touch_IsReleased()) {
                    if (IsSameTouch(&touched, &page->touched)) {
                        if (Ov006_PressListButton(page)) {
                            return 1;
                        }
                    }
                }
                if (Touch_IsPressed() && (u32)page->mode <= PAGE_DECK_TUNE) {
                    if (touched.kind == TOUCH_CARD && page->list != LIST_RELATED) {
                        selectedIndex = Ov006_GetSelectedIndex(page, page->list);
                        if (selectedIndex >= 0) {
                            u16 draggedCard = Ov006_GetShownCard(cards, page->list,
                                    selectedIndex, view->pictures);

                            if (Ov006_GetCardAmount(cards, page->list, draggedCard) > 0) {
                                Sound_FadeOut(SOUND_CURSOR, 0);
                                PLAY_SOUND(SOUND_CARD_CATCH);
                                Ov006_SetDragSource(drag, page->list, view->pictures);
                                Ov006_StartDrag(drag, x - 16, y - 16, view->column,
                                        view->row, draggedCard);
                                page->dragFrom = page->list;
                            }
                        }
                    } else if (touched.kind == TOUCH_COPY) {
                        Sound_FadeOut(SOUND_CURSOR, 0);
                        PLAY_SOUND(SOUND_CARD_CATCH);
                        Ov006_SetDragSource(drag, page->list, 1);
                        Ov006_StartDrag(drag, x - 16, y - 16, view->column, view->row, touched.b);
                        page->dragFrom = touched.a;
                    }
                }
            }
        } else if ((keys & KEY_A) && page->cursorOnList == 0) {
            /* A on a button, and below on a card; B goes back, SELECT changes the view, X goes from
             * the buttons to the list and back. */
            switch (page->mode) {
            case PAGE_DECK_EDIT:
            case PAGE_DECK_TUNE:
                place = &gOv006_MenuItemsDeckEdit[page->buttonPlace];
                break;
            case PAGE_TRADE_LIST:
                place = &gOv006_MenuItemsTradeList[page->buttonPlace];
                break;
            default:
                place = &gOv006_MenuItemsOther[page->buttonPlace];
                break;
            }
            page->button = place->button;
            if (Ov006_PressListButton(page)) {
                return 1;
            }
            page->button = NO_BUTTON;
        } else if ((keys & KEY_A) && page->cursorOnList == 1) {
            switch (page->mode) {
            case PAGE_DECK_EDIT:
            case PAGE_SIDE_EXCHANGE:
            case PAGE_TRADE_LIST:
            case PAGE_DECK_TUNE:
                newRows = Ov006_BringRowIntoView(page, page->list);
                if (Ov006_OpenListMenu(page)) {
                    PLAY_SOUND(SOUND_DECIDE2);
                }
                break;
            }
        } else if ((keys & KEY_B) && page->list == LIST_RELATED) {
            PLAY_SOUND(SOUND_CANCEL);
            page->list = page->listBefore;
            Ov006_UpdateListBackground(page);
            Ov006_UpdateListView(page);
            Ov006_SetUpListScrollBar(page);
            newRows = 1;
            Ov006_DrawKindCounts(page);
            Ov006_UpdateListButtons(page, 0, 1, 0, 0);
        } else if (keys & KEY_B) {
            switch (page->mode) {
            case PAGE_DECK_EDIT:
            case PAGE_DECK_TUNE:
                if (Ov006_AskToFinishDeck(page)) {
                    PLAY_SOUND(SOUND_DECIDE2);
                } else {
                    PLAY_SOUND(SOUND_UNABLE);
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
                return 1;
            }
        } else if (keys & KEY_SELECT) {
            PLAY_SOUND(SOUND_DECIDE2);
            Ov006_ToggleListView(page);
            Ov006_UpdateListView(page);
            Ov006_SetUpListScrollBar(page);
            newRows = 1;
        } else if (keys & KEY_X) {
            PLAY_SOUND(SOUND_DECIDE2);
            page->cursorOnList = page->cursorOnList == 0 ? 1 : 0;
        } else if ((keys & (KEY_L | KEY_R)) && page->mode != PAGE_CARD_LIST
                && page->list != LIST_RELATED) {
            /* L and R: the list before or after this one. */
            PLAY_SOUND(SOUND_TAB);
            switch (page->mode) {
            case PAGE_DECK_EDIT:
            case PAGE_DECK_TUNE:
            case PAGE_LIMIT_LIST:
                low = LIST_TRUNK;
                high = LIST_FUSION;
                break;
            case PAGE_SIDE_EXCHANGE:
                low = LIST_DECK;
                high = LIST_SIDE;
                break;
            case PAGE_TRADE_LIST:
                low = LIST_TRUNK;
                high = LIST_DECK;
                break;
            case PAGE_CARD_LIST:            /* never here, see the condition above */
                low = LIST_TRUNK;
                high = low;
                break;
            default:
                low = LIST_DECK;
                high = LIST_FUSION;
                break;
            }
            if (keys & KEY_L) {
                page->list--;
                if (page->list < low) {
                    page->list = high;
                }
            } else if (keys & KEY_R) {
                page->list++;
                if (page->list > high) {
                    page->list = low;
                }
            }
            Ov006_UpdateListBackground(page);
            Ov006_UpdateListView(page);
            Ov006_SetUpListScrollBar(page);
            newRows = 1;
            Ov006_DrawKindCounts(page);
            if (page->mode == PAGE_LIMIT_LIST) {
                Ov006_DrawLimitName(page);
            }
            Ov006_UpdateListButtons(page, 0, 1, 0, 0);
        } else if ((keys & (KEY_L | KEY_R)) && page->mode == PAGE_CARD_LIST) {
            PLAY_SOUND(SOUND_DECIDE2);
            if (keys & KEY_L) {
                Ov006_SetInfoSecondView(&gOv006_CardInfo,
                    Ov006_IsInfoSecondView(&gOv006_CardInfo) == 0);
            } else if (keys & KEY_R) {
                Ov006_SetModelSecondView(&gOv006_ModelView,
                    Ov006_IsModelSecondView(&gOv006_ModelView) == 0);
            }
        } else if ((repeat & (KEY_LEFT | KEY_RIGHT)) && page->cursorOnList == 0) {
            int low;
            int high;

            /* The pad on the buttons. */
            PLAY_SOUND(SOUND_CURSOR);
            if (page->list == LIST_RELATED) {
                /* Only the places of "view", "sort" and "jump". */
                if (page->mode == PAGE_DECK_EDIT || page->mode == PAGE_DECK_TUNE) {
                    low = 1;
                    high = 3;
                } else {
                    low = 0;
                    high = 2;
                }
            } else {
                switch (page->mode) {
                case PAGE_DECK_EDIT:
                    low = 0;
                    high = DECK_EDIT_PLACES - 1;
                    break;
                case PAGE_TRADE_LIST:
                    low = 0;
                    high = TRADE_LIST_PLACES - 1;
                    break;
                case PAGE_DECK_TUNE:
                    low = 1;
                    high = DECK_EDIT_PLACES - 1;
                    break;
                default:
                    low = 0;
                    high = OTHER_PLACES - 1;
                    break;
                }
            }
            if (repeat & KEY_LEFT) {
                page->buttonPlace--;
                if (page->buttonPlace < low) {
                    page->buttonPlace = high;
                }
            } else if (repeat & KEY_RIGHT) {
                page->buttonPlace++;
                if (page->buttonPlace > high) {
                    page->buttonPlace = low;
                }
            }
        } else if ((keys & KEY_DOWN) && page->cursorOnList == 0) {
            PLAY_SOUND(SOUND_DECIDE2);
            page->cursorOnList = 1;
        } else if ((repeatedFast & KEY_CROSS) && page->cursorOnList == 1) {
            ListView *view = &page->views[page->list];
            int rows;

            /* The pad in the list. */
            old = *view;
            rows = page->list == LIST_RELATED ? RELATED_ROWS : LIST_ROWS;
            newRows = Ov006_BringRowIntoView(page, page->list);
            if (repeatedFast & KEY_UP) {
                if (view->scrolls) {
                    if (view->first != 0 || view->row != 0 || (keys & KEY_UP)) {
                        if (--view->row < 0) {
                            if (view->first == 0) {
                                view->first = view->rows - rows;
                                view->row = rows - 1;
                            } else {
                                view->first--;
                                view->row++;
                                if (!newRows) {
                                    page->rowsToLoad |= 1;
                                }
                            }
                            newRows = 1;
                        }
                    }
                } else if (--view->row < 0) {
                    view->row = view->rows == 0 ? 0 : view->rows - 1;
                }
            } else if (repeatedFast & KEY_DOWN) {
                if (view->scrolls) {
                    if (view->first < view->rows - rows || view->row != rows - 1
                            || (keys & KEY_DOWN)) {
                        if (++view->row >= rows) {
                            if (view->first >= view->rows - rows) {
                                view->first = 0;
                                view->row = 0;
                            } else {
                                view->first++;
                                view->row--;
                                if (!newRows) {
                                    page->rowsToLoad |= 1 << (rows - 1);
                                }
                            }
                            newRows = 1;
                        }
                    }
                } else {
                    view->row++;
                    if (view->row >= view->rows) {
                        view->row = 0;
                    }
                }
            } else if (view->pictures) {
                if (repeatedFast & KEY_LEFT) {
                    if (--view->column < 0) {
                        view->column = LIST_COLUMNS - 1;
                    }
                } else if (repeatedFast & KEY_RIGHT) {
                    view->column++;
                    if (view->column >= LIST_COLUMNS) {
                        view->column = 0;
                    }
                }
            } else if (repeatedFast & KEY_LEFT) {
                if (!view->scrolls) {
                    view->row = 0;
                } else if (view->first == 0) {
                    view->row = 0;
                } else {
                    view->first -= rows;
                    if (view->first < 0) {
                        view->first = 0;
                    }
                    newRows = 1;
                }
            } else if (repeatedFast & KEY_RIGHT) {
                if (!view->scrolls) {
                    view->row = view->count == 0 ? 0 : view->rows - 1;
                } else if (view->first >= view->rows - rows) {
                    view->row = rows - 1;
                } else {
                    view->first += rows;
                    newRows = 1;
                    if (view->first >= view->rows - rows) {
                        view->first = view->rows - rows;
                    }
                }
            }
            if (view->column != old.column || view->row != old.row || view->first != old.first) {
                PLAY_SOUND(SOUND_CURSOR);
                newCard = 1;
            }
        }
    }
checkTime:
    if (page->mode == PAGE_SIDE_EXCHANGE && page->timed && Ov006_GetSecondsLeft(page) == 0) {
        if (!IsDialogOpen(dialog) || dialog->number != DIALOG_TIME_UP) {
            if (IsPopupOpen(popup)) {
                Ov006_ClosePopup(popup);
            }
            if (IsDialogOpen(dialog)) {
                Ov006_CloseDialog(dialog);
            }
            if (drag->active) {
                Ov006_StopDrag(drag);
            }
            Sound_FadeOut(SOUND_TIME_HURRY, 0);
            PLAY_SOUND(SOUND_UNABLE);
            page->request.kind = LIST_REQUEST_DIALOG;
            page->request.a = DIALOG_TIME_UP;
            page->request.b = 0;
        }
    }
    /* The two pages that need the other player. */
    if ((u32)(page->mode - PAGE_SIDE_EXCHANGE) <= PAGE_TRADE_LIST - PAGE_SIDE_EXCHANGE &&
            Link_GetKind() && !Link_IsConnected()) {
        page->result = LIST_RESULT_LINK_LOST;
        return 1;
    }

    /* Shows the chosen card, and draws again what has changed. */
    current = &page->views[page->list];
    rows = page->list == LIST_RELATED ? RELATED_ROWS : LIST_ROWS;
    if (current->scrolls) {
        while (current->rows - current->first < rows) {
            current->first--;
        }
    }
    selectedIndex = Ov006_GetSelectedIndex(page, page->list);
    if (selectedIndex < 0) {
        card = 0;
    } else {
        card = Ov006_GetShownCard(cards, page->list, selectedIndex, current->pictures);
    }
    valid = Card_WasObtained(card);
    marked = Card_HasDuelUseMark(card);
    Ov006_SetModelCard(&gOv006_ModelView, valid && marked ? card : 0);
    if (!Ov006_IsCardInfoShown(&gOv006_CardInfo)) {
        Ov006_ShowCardInfo(&gOv006_CardInfo, 1);
        if (page->mode == PAGE_CARD_LIST) {
            Ov006_SetInfoUnknown(&gOv006_CardInfo, valid == 0);
        }
    }
    if (page->mode == PAGE_CARD_LIST && (newRows || newCard)) {
        Ov006_SetInfoUnknown(&gOv006_CardInfo, valid == 0);
    }
    Ov006_SetInfoCard(&gOv006_CardInfo, card, 0);
    if (current->scrolls) {
        scrollBar->value = current->first;
        scrollBar->max = current->rows - rows;
        scrollBar->offset = current->row;
    }
    Ov006_UpdateHasFilter(page);
    Ov006_UpdateListCursors(page);
    Ov006_UpdateListButtons(page, 1, 0, 1, 1);
    if (page->mode == PAGE_SIDE_EXCHANGE) {
        Ov006_UpdateTimeAndDifference(page, 1, 0);
    }
    Ov006_UpdateListIcons(page, 1, 1);
    if (newRows) {
        Ov006_UpdateListCards(page);
        Ov006_DrawListRows(page);
        gSharedState.finishLoads = 1;
    }
    if (newCounts) {
        Ov006_DrawKindCounts(page);
        Ov006_DrawListCounts(page);
    }
    if ((newRows || newCard) && page->mode == PAGE_CARD_LIST) {
        Ov006_DrawCardPack(page);
    }
    return 0;
}
