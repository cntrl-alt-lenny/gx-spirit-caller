#include "../game/ov006_core.h"

/* Returns whether the pen moves the scroll bar. */
static inline int ScrollList(ListPlace *place, ScrollBar *scrollBar, int *newRows) {
    int first = place->first;

    Ov005_UpdateScrollBar(scrollBar);
    place->first = scrollBar->value;
    place->row = scrollBar->offset;
    if (place->first != first) {
        *newRows = 1;
    }
    return scrollBar->action;
}

/* Pen and keys, and the chosen pack on the upper screen. Returns 1 when the page ends. */
int Ov006_UpdatePackInput(PackPage *page) {
    int pressed = gKeys.pressed;
    int repeated = gKeys.repeated;
    int x;
    int y;
    int isSame;
    Touched touched;
    ScrollBar *scrollBar = &gOv005_ScrollBar;
    int newRows = 0;
    ListPlace *place;
    ListPlace old;

    page->button = NO_BUTTON;
    if (page->ready) {
        if (Touch_IsHeld() || Touch_IsReleased()) {
            Touch_GetPoint(&x, &y);
            place = &page->places[page->place];
            if (!place->scrolls || !ScrollList(place, scrollBar, &newRows)) {
                Ov006_FindTouchedInPackPage(page, x, y, &touched);
                if (Touch_IsPressed()) {
                    page->touched.kind = touched.kind;
                    {
                        unsigned long long both = touched.both;

                        page->touched.a = (int)both;
                        page->touched.b = (int)(both >> 32);
                    }
                    page->touchedRow = CHOSEN_PACK(page);
                } else if (Touch_IsReleased()) {
                    isSame = 0;
                    if (touched.kind == page->touched.kind && touched.both == page->touched.both) {
                        isSame = 1;
                    }
                    if (isSame) {
                        if (touched.kind == TOUCH_BUTTON) {
                            switch (touched.a) {
                            case PACK_BUTTON_BACK:
                                PLAY_SOUND(SOUND_RETURN);
                                page->result = PACK_RESULT_BACK;
                                return 1;
                            case PACK_BUTTON_SHOW:
                                if (CHOSEN_PACK(page) < page->rowCount) {
                                    PLAY_SOUND(SOUND_DECIDE);
                                    page->result = PACK_RESULT_SHOW;
                                    page->pack = page->rows[CHOSEN_PACK(page)].id;
                                    return 1;
                                }
                                PLAY_SOUND(SOUND_UNABLE);
                                break;
                            case PACK_BUTTON_MORE_TEXT:
                                PLAY_SOUND(SOUND_CARD_OPEN);
                                Ov006_TurnPackTextPage(&gOv006_PackInfo);
                                break;
                            }
                        } else if (touched.kind == TOUCH_ROW
                            && page->touchedRow == CHOSEN_PACK(page) && Ov006_ChoosePack(page)) {
                            return 1;
                        }
                    }
                }
                switch (touched.kind) {
                case TOUCH_BUTTON:
                    page->button = touched.a;
                    break;
                case TOUCH_ROW:
                    if (touched.a != place->row) {
                        PLAY_SOUND(SOUND_CURSOR);
                    }
                    place->row = touched.a;
                    break;
                }
            }
        } else if (pressed & KEY_B) {
            PLAY_SOUND(SOUND_RETURN);
            page->result = PACK_RESULT_BACK;
            return 1;
        } else if (pressed & (KEY_X | KEY_A)) {
            if (CHOSEN_PACK(page) < page->rowCount) {
                PLAY_SOUND(SOUND_DECIDE);
                page->result = PACK_RESULT_SHOW;
                page->pack = page->rows[CHOSEN_PACK(page)].id;
                return 1;
            }
            PLAY_SOUND(SOUND_UNABLE);
        } else if (repeated & KEY_CROSS) {
            place = &page->places[page->place];
            old = *place;
            newRows = Ov006_BringPackIntoView(page);
            if (repeated & KEY_UP) {
                if (place->scrolls) {
                    /* a held key stops at the first row */
                    if (place->first != 0 || place->row != 0 || (pressed & KEY_UP)) {
                        if (--place->row < 0) {
                            if (place->first == 0) {
                                place->first = place->count - PACK_ROWS;
                                place->row = PACK_ROWS - 1;
                            } else {
                                place->first--;
                                place->row++;
                            }
                            newRows = 1;
                        }
                    }
                } else if (--place->row < 0) {
                    place->row = place->count == 0 ? 0 : place->count - 1;
                }
            } else if (repeated & KEY_DOWN) {
                if (place->scrolls) {
                    if (place->first < place->count - PACK_ROWS || place->row != PACK_ROWS - 1
                        || (pressed & KEY_DOWN)) {
                        if (++place->row >= PACK_ROWS) {
                            if (place->first >= place->count - PACK_ROWS) {
                                place->first = 0;
                                place->row = 0;
                            } else {
                                place->first++;
                                place->row--;
                            }
                            newRows = 1;
                        }
                    }
                } else {
                    place->row++;
                    if (place->row >= place->count) {
                        place->row = 0;
                    }
                }
            } else if (repeated & KEY_LEFT) {
                if (!place->scrolls) {
                    place->row = 0;
                } else if (place->first == 0) {
                    place->row = 0;
                } else {
                    place->first -= PACK_ROWS;
                    if (place->first < 0) {
                        place->first = 0;
                    }
                    newRows = 1;
                }
            } else if (repeated & KEY_RIGHT) {
                if (!place->scrolls) {
                    place->row = place->count == 0 ? 0 : place->count - 1;
                } else if (place->first >= place->count - PACK_ROWS) {
                    place->row = PACK_ROWS - 1;
                } else {
                    place->first += PACK_ROWS;
                    newRows = 1;
                    if (place->first >= place->count - PACK_ROWS) {
                        place->first = place->count - PACK_ROWS;
                    }
                }
            }
            if (place->row != old.row || place->first != old.first) {
                PLAY_SOUND(SOUND_CURSOR);
            }
        }
    }
    {
        PackRow *row = &page->rows[CHOSEN_PACK(page)];
        ListPlace *place = &page->places[page->place];

        Ov006_SetInfoPerMille(&gOv006_PackInfo, row->perMille);
        Ov006_SetInfoOwned(&gOv006_PackInfo, row->owned);
        Ov006_SetInfoAllCards(&gOv006_PackInfo, row->id == 0);
        Ov006_SetInfoPack(&gOv006_PackInfo, row->id, 0);
        if (place->scrolls) {
            scrollBar->value = place->first;
            scrollBar->max = place->count - PACK_ROWS;
            scrollBar->offset = place->row;
        }
    }
    Ov006_UpdatePackCursor(page);
    Ov006_UpdatePackButtons(page);
    Ov006_UpdatePackPercents(page);
    if (newRows) {
        Ov006_DrawPackNames(page);
    }
    return 0;
}
