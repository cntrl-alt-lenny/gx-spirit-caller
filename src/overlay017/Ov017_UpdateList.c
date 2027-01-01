#include "game/ov017_core.h"

/* Draws an entry into the tiles of a slot: entry n into slot (n + 1) % DRAWN_ROWS, so entry top - 1
 * into that of top or top + DRAWN_ROWS. */
static inline void DrawEntry(ChoiceList *list, char *buffer, char *level, int slot, int entry) {
    int index = entry % list->count;
    int row = slot % DRAWN_ROWS;

    if (list->kind != CHOOSE_SPIRIT) {
        Ov017_DrawSpriteText((u16)(row * CHOICE_TILES + CHOICES_TILE), buffer,
            Ov017_GetChoiceName(list, index), NAME_SIZE, TEXT_CENTRE);
    } else {
        Ov017_DrawSpriteText((u16)(row * CHOICE_TILES + CHOICES_TILE), buffer,
            Ov017_GetChoiceName(list, index), SPIRIT_NAME_SIZE, TEXT_LEFT);
        OS_SPrintf(level, GameText_Get(TEXT_LEVEL),
            gSave.spiritStates[list->choices[index] - 1].level + 1);
        Ov017_DrawSpriteText((u16)(row * LEVEL_TILES + LEVELS_TILE), buffer, level, LEVEL_SIZE,
            TEXT_LEFT);
    }
}
#define SLIDE_FRAMES 10

/* Runs a list, once a frame; returns 1 when it is finished. While it comes and goes, the texts of
 * the upper screen slide out or in, and the player moves aside or back. */
int Ov017_UpdateList(ChoiceList *list) {
    char buffer[NAME_SIZE];
    char level[32];
    ScrollBar *scrollBar = &gOv005_ScrollBar;
    int top, i, row;

    switch (list->state) {
    case LIST_COMING:
        switch (list->kind) {
        case CHOOSE_CLOTHES:
        case CHOOSE_DISK:
            list->timer++;
            gOv017_Player.targetX = 128;
            REG_BG1OFS = SCROLL_X(-list->timer * 16);
            REG_BG2OFS = SCROLL_X(-list->timer * 16);
            if (list->timer >= SLIDE_FRAMES) {
                list->state = LIST_RUN;
                list->timer = 0;
            }
            break;
        case CHOOSE_SPIRIT:
            list->timer++;
            gOv017_Player.targetX = -128;
            gOv017_Player.spiritTargetX = 128;
            REG_BG1OFS = SCROLL_X(-list->timer * 16);
            REG_BG2OFS = SCROLL_X(-list->timer * 16);
            if (list->timer >= SLIDE_FRAMES) {
                list->state = LIST_RUN;
                list->timer = 0;
                Ov017_ShowEffectWindow(list);
            }
            break;
        case CHOOSE_TITLE:
            list->state = LIST_RUN;
            break;
        }
        break;
    case LIST_RUN:
        if (gKeys.held) {
            if (list->onButtons) {
                if (gKeys.pressed & KEY_A) {
                    Ov017_PressListButton(list);
                } else if (gKeys.pressed & KEY_B) {
                    list->onButtons = 0;
                    PLAY_SOUND(SOUND_RETURN);
                } else if (gKeys.pressed & (KEY_LEFT | KEY_RIGHT)) {
                    list->button = 1 - list->button;
                    PLAY_SOUND(SOUND_CURSOR);
                }
            } else if (gKeys.repeated & KEY_DOWN) {
                if (list->cursor < SHOWN_ROWS(list) - 1) {
                    list->cursor++;
                    Ov017_TryChoice(list);
                } else if (list->top + ROWS < list->count) {
                    top = ++list->top;
                    DrawEntry(list, buffer, level, top + (ROWS + 1), top + ROWS);
                    Ov017_SetScrollBar(list);
                    Ov017_TryChoice(list);
                }
            } else if (gKeys.repeated & KEY_UP) {
                if (list->cursor > 0) {
                    list->cursor--;
                    Ov017_TryChoice(list);
                } else if (list->top > 0) {
                    top = --list->top;
                    if (top - 1 >= 0) {
                        DrawEntry(list, buffer, level, top + DRAWN_ROWS, top - 1);
                    }
                    Ov017_SetScrollBar(list);
                    Ov017_TryChoice(list);
                }
            } else if (gKeys.pressed & KEY_B) {
                list->button = LIST_BACK;
                Ov017_PressListButton(list);
            } else if (gKeys.pressed & KEY_A) {
                list->onButtons = 1;
                list->button = LIST_OK;
                PLAY_SOUND(SOUND_DECIDE);
            }
        } else {
            if (list->count > ROWS) {
                Ov005_UpdateScrollBar(scrollBar);
                list->top = scrollBar->value;
                if (scrollBar->action == SCROLL_NONE) {
                    if (list->scrolling) {
                        list->scrolling = SCROLL_NONE;
                        Ov017_TryChoice(list);
                        return 0;
                    }
                } else {
                    /* Draws the entries that came nearer. */
                    list->scrolling = scrollBar->action;
                    switch (scrollBar->action) {
                    case SCROLL_NONE:
                        break;
                    case SCROLL_BACK_ONE:
                        top = list->top;
                        if (top - 1 >= 0) {
                            DrawEntry(list, buffer, level, top + DRAWN_ROWS, top - 1);
                        }
                        break;
                    case SCROLL_BACK_PAGE:
                        for (i = 0; i < ROWS; i++) {
                            top = list->top;
                            if (top - 1 + i >= 0) {
                                DrawEntry(list, buffer, level, top + i + DRAWN_ROWS, top - 1 + i);
                            }
                        }
                        break;
                    case SCROLL_ON_ONE:
                        top = list->top;
                        DrawEntry(list, buffer, level, top + (ROWS + 1), top + ROWS);
                        break;
                    case SCROLL_ON_PAGE: {
                        int i;

                        for (i = 0; i < ROWS; i++) {
                            int top = list->top;

                            DrawEntry(list, buffer, level, top + i + 2, top + 1 + i);
                        }
                        break;
                    }
                    case SCROLL_THUMB: {
                        int i;

                        for (i = 0; i < DRAWN_ROWS; i++) {
                            int top = list->top;

                            if (top - 1 + i >= 0) {
                                DrawEntry(list, buffer, level, top + i + DRAWN_ROWS, top - 1 + i);
                            }
                        }
                        break;
                    }
                    }
                }
            }
            row = Ov017_GetTouchedRow(list);
            if (row >= 0 && row != list->cursor) {
                list->cursor = row;
                Ov017_TryChoice(list);
                return 0;
            }
            if (Ov017_IsReleaseInRect(&gOv017_ListOkButton)) {
                Ov017_PressListButton(list);
            } else if (Ov017_IsReleaseInRect(&gOv017_ListBackButton)) {
                Ov017_PressListButton(list);
            }
        }
        break;
    case LIST_GOING:
        switch (list->kind) {
        case CHOOSE_CLOTHES:
        case CHOOSE_DISK:
            list->timer++;
            gOv017_Player.targetX = PLAYER_X;
            REG_BG1OFS = SCROLL_X((list->timer - SLIDE_FRAMES) * 16);
            REG_BG2OFS = SCROLL_X((list->timer - SLIDE_FRAMES) * 16);
            if (list->timer >= SLIDE_FRAMES) {
                list->timer = 0;
                return 1;
            }
            break;
        case CHOOSE_SPIRIT:
            if (list->timer == 0) {
                Ov017_HideEffectWindow(list);
            }
            list->timer++;
            gOv017_Player.targetX = PLAYER_X;
            gOv017_Player.spiritTargetX = SPIRIT_X;
            REG_BG1OFS = SCROLL_X((list->timer - SLIDE_FRAMES) * 16);
            REG_BG2OFS = SCROLL_X((list->timer - SLIDE_FRAMES) * 16);
            if (list->timer >= SLIDE_FRAMES) {
                list->timer = 0;
                return 1;
            }
            break;
        case CHOOSE_TITLE:
            list->state = LIST_RUN;
            return 1;
        }
        break;
    }
    return 0;
}
