#include "game/ov016_core.h"

/* Functions, not macros: the compiler orders the code differently otherwise. */
static inline int getPlanes(void) {
    return (REG_DISPCNT & PLANES_MASK) >> 8;
}

static inline void setPlanes(int planes) {
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes);
}

static inline int getSubPlanes(void) {
    return (REG_DB_DISPCNT & PLANES_MASK) >> 8;
}

static inline void setSubPlanes(int planes) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes);
}

static inline void drawFriend(Roster *roster, Friend *friends, int index, int row) {
    Friend *friend = &friends[index % roster->count];
    int slot = row % DRAWN_ROWS;

    Ov016_DrawRosterRow(roster, friend, slot, gOv016_TextBuffer, gOv016_NameBuffer);
}

/* Runs the roster; returns 1 when it is gone.
 *
 * After a move the rows that came nearer are drawn, one row before they are needed: there are tiles
 * for DRAWN_ROWS rows. The key right does it wrongly, see there. The keys up and down only scroll
 * when the cursor is at the edge. */
int Ov016_UpdateRoster(Roster *roster) {
    int done = 0;
    Friend *friends = gOv016_Friends;
    ScrollBar *scrollBar = &gOv005_ScrollBar;
    int i, n, m;

    Ov016_UpdateFriendInfo(&gOv016_FriendInfo);
    switch (roster->state) {
    case ROSTER_COMING:
        if (roster->timer == 0) {
            Ov016_LoadRosterGraphics(roster);
            setSubPlanes(getSubPlanes() | PLANE_BG2 | PLANE_OBJ);
        }
        roster->timer++;
        REG_BG1OFS = SCROLL_X((roster->timer - SLIDE_FRAMES) << 4);
        REG_BG2OFS = SCROLL_X((roster->timer - SLIDE_FRAMES) << 4);
        if (roster->timer >= SLIDE_FRAMES) {
            roster->state = ROSTER_RUN;
            roster->timer = 0;
        }
        break;
    case ROSTER_RUN:
        setPlanes(getPlanes() | PLANE_BG1 | PLANE_BG2);
        if (data_02104bac.held) {
            /* L or R hides the texts in front of the friend. */
            if (data_02104bac.held & (KEY_L | KEY_R)) {
                setPlanes(getPlanes() & ~(PLANE_BG1 | PLANE_BG2));
            }
            if (data_02104bac.pressed & KEY_X) {
                Ov016_DoRosterAction(roster, ROSTER_ASK_ERASE);
            } else if (data_02104bac.pressed & KEY_B) {
                Ov016_DoRosterAction(roster, ROSTER_BACK);
            } else if (data_02104bac.repeated & KEY_UP) {
                if (roster->cursor > 0) {
                    roster->cursor--;
                    roster->unk24 = roster->cursor;
                    Ov016_DoRosterAction(roster, ROSTER_SHOW_FRIEND);
                    PLAY_SOUND(SOUND_CURSOR);
                } else if (roster->top > 0) {
                    roster->top--;
                    n = roster->top;
                    if (n - 1 >= 0) {
                        drawFriend(roster, friends, n - 1, n + 7);
                    }
                    Ov016_SetScrollBar(roster);
                    Ov016_DoRosterAction(roster, ROSTER_SHOW_FRIEND);
                    PLAY_SOUND(SOUND_CURSOR);
                }
            } else if (data_02104bac.repeated & KEY_DOWN) {
                if (roster->cursor < SHOWN_ROWS(roster) - 1) {
                    roster->cursor++;
                    roster->unk24 = roster->cursor;
                    Ov016_DoRosterAction(roster, ROSTER_SHOW_FRIEND);
                    PLAY_SOUND(SOUND_CURSOR);
                } else if (roster->top + ROWS < roster->count) {
                    roster->top++;
                    n = roster->top + ROWS;
                    drawFriend(roster, friends, n, n);
                    Ov016_SetScrollBar(roster);
                    Ov016_DoRosterAction(roster, ROSTER_SHOW_FRIEND);
                    PLAY_SOUND(SOUND_CURSOR);
                }
            } else if (data_02104bac.repeated & KEY_RIGHT) {
                if (roster->top + ROWS < roster->count) {
                    roster->top += ROWS;
                    if (roster->top + ROWS >= roster->count) {
                        roster->top = roster->count - ROWS;
                    }
                    /* A bug of the original: friend n - 1 goes into the tiles of friend n + 1, so
                     * rows 2 to 6 now show the names of other friends, two places off. Overlay 19
                     * draws n + 1 at n + 1. */
                    for (i = 0; i < ROWS; i++) {
                        n = roster->top + i;
                        drawFriend(roster, friends, n - 1, n + 1);
                    }
                    Ov016_SetScrollBar(roster);
                    Ov016_DoRosterAction(roster, ROSTER_SHOW_FRIEND);
                    PLAY_SOUND(SOUND_CURSOR);
                }
            } else if (data_02104bac.repeated & KEY_LEFT) {
                if (roster->top > 0) {
                    int i;

                    roster->top -= ROWS;
                    if (roster->top < 0) {
                        roster->top = 0;
                    }
                    for (i = 0; i < ROWS; i++) {
                        n = roster->top;
                        if (n - 1 + i >= 0) {
                            drawFriend(roster, friends, n - 1 + i, n + i + 7);
                        }
                    }
                    Ov016_SetScrollBar(roster);
                    Ov016_DoRosterAction(roster, ROSTER_SHOW_FRIEND);
                    PLAY_SOUND(SOUND_CURSOR);
                }
            }
        } else {
            int touched;

            if (roster->count > ROWS) {
                Ov005_UpdateScrollBar(scrollBar);
                roster->top = scrollBar->value;
                switch (scrollBar->action) {
                case SCROLL_NONE:
                    if (roster->scrolling) {
                        roster->scrolling = SCROLL_NONE;
                        if (roster->shown != roster->top + roster->cursor) {
                            PLAY_SOUND(SOUND_CURSOR);
                            Ov016_DoRosterAction(roster, ROSTER_SHOW_FRIEND);
                        }
                        return 0;
                    }
                    roster->shown = roster->top + roster->cursor;
                    break;
                case SCROLL_BACK_ONE:
                    m = roster->top;
                    if (m - 1 >= 0) {
                        drawFriend(roster, friends, m - 1, m + 7);
                    }
                    roster->scrolling = SCROLL_BACK_ONE;
                    return 0;
                case SCROLL_ON_ONE:
                    m = roster->top + ROWS;
                    drawFriend(roster, friends, m, m);
                    roster->scrolling = SCROLL_ON_ONE;
                    return 0;
                case SCROLL_BACK_PAGE:
                    for (i = 0; i < ROWS; i++) {
                        m = roster->top;
                        if (m - 1 + i >= 0) {
                            drawFriend(roster, friends, m - 1 + i, m + i + 7);
                        }
                    }
                    roster->scrolling = SCROLL_BACK_PAGE;
                    return 0;
                case SCROLL_ON_PAGE:
                    for (i = 0; i < ROWS; i++) {
                        m = roster->top + i + 1;
                        drawFriend(roster, friends, m, m);
                    }
                    roster->scrolling = SCROLL_ON_PAGE;
                    return 0;
                case SCROLL_THUMB:
                    for (i = 0; i < DRAWN_ROWS; i++) {
                        m = roster->top;
                        if (m - 1 + i >= 0) {
                            drawFriend(roster, friends, m - 1 + i, m + i + 7);
                        }
                    }
                    roster->scrolling = SCROLL_THUMB;
                    return 0;
                }
            }
            touched = Ov016_GetTouchedRow(roster);
            if (touched >= 0 && touched != roster->cursor) {
                roster->cursor = touched;
                PLAY_SOUND(SOUND_CURSOR);
                Ov016_DoRosterAction(roster, ROSTER_SHOW_FRIEND);
            }
            if (Ov016_IsReleaseInRect(&gOv016_RosterBackButton)) {
                return Ov016_DoRosterAction(roster, ROSTER_BACK);
            }
            if (Ov016_IsReleaseInRect(gOv016_RosterButtons)) {
                return Ov016_DoRosterAction(roster, ROSTER_ASK_ERASE);
            }
        }
        break;
    case ROSTER_GOING:
        if (roster->timer == 0) {
            BackgroundLoad load;

            /* The map of the empty lower screen again, in place of the rows. */
            MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), MAP_SIZE);
            func_0201d47c(&load);
            load.file = func_02006c0c(gOv016_PathRosterSitaBg, 4, 0);
            load.layer = LAYER_DB_BG3;
            load.keepTiles = 1;
            load.useExtendedPalette = 1;
            load.tileOffset = 0x40;
            load.paletteOffset = 0;
            load.extendedSlot = 7;
            func_0201e5b8(&load);
            Task_Invoke(load.file);
        }
        roster->timer++;
        REG_BG1OFS = SCROLL_X(-roster->timer << 4);
        REG_BG2OFS = SCROLL_X(-roster->timer << 4);
        if (roster->timer >= SLIDE_FRAMES) {
            done = 1;
        }
        break;
    }
    return done;
}
