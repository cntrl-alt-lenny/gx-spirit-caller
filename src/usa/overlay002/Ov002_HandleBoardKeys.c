struct Ov002ButtonPanel;
#include "../game/scene2d.h"
#include "../game/ov002_markers.h"
#include "../game/ov002_view.h"
#include "../game/ov002_card_info.h"
#include "../game/ov002_dialog.h"
#include "../game/ov002_turn.h"

typedef struct { int x, y; } Point;

#define ARROW_KEYS (KEY_RIGHT | KEY_LEFT | KEY_UP | KEY_DOWN)

extern struct { char pad[0xec]; u16 relations[2][11]; } data_ov002_022d1830;
extern Ov002CardInfo gOv002_CardInfo;
/* The area next to each one, for the local player's half. gOv002_AreaInFront goes upwards. */
extern const signed char gOv002_AreaInFront[], gOv002_CursorDownAreas[],
        gOv002_BoardCursorMovesRight[], gOv002_CursorLeftAreas[];
extern Ov002Dialog gOv002_Dialog;
extern struct { u32 language : 3, duelLayout : 2, : 27; } gSave_OptionBits;    /* of gSave */
extern void Ov002_GetBoardPosition(Point *out, Ov002BoardEntries *board, int player, int area, int index);
extern int Ov002_GetBackRowSlotAtX(int unused, int player, int x);
extern int Ov002_GetHandIndexAtX(Ov002HandView *hand, int x);
extern int Ov002_ScrollHandToCard(Ov002HandView *hand, int index);
extern void Ov002_RefreshSelectableCards(Ov002BoardMarkers *board, int reset);
extern int Ov002_CanPickCursorCard(Ov002BoardMarkers *self);
extern int Ov002_OpenActionMenu(Ov002ActionMenu *self, int selectFirst);
extern void Ov002_ConfirmFieldSelection(Ov002ActionMenu *menu);
extern void Ov002_ToggleCardText(Ov002ActionMenu *menu);
extern void Ov002_CancelFieldSelection(Ov002ActionMenu *obj);
extern int Ov002_IsKind1SelectionActive(unsigned short *active);
extern int Ov002_IsDialogBlocking(Ov002Dialog *dialog);
extern void Ov002_LoadDuelField(void *board);

static inline void CopyBits(Ov002Cursor *dst, const Ov002Cursor *src) {
    dst->raw = src->raw;
}

static inline int GetArea(const Ov002Cursor *cursor) {
    return cursor->area;
}

static inline _Bool IsBusy(void) {
    return gOv002_DuelScene.inputDelay > 0;
}

static inline u16 Released(void) {
    return ~gKeys.held & (gKeys.held ^ gKeys.previous);
}

/* The other player's half is upside down, so it takes the opposite table. A negative table entry
 * crosses to the other player and encodes -1 - area. */
static inline void Move(Ov002Cursor *cursor, const signed char *theirs, const signed char *ours) {
    int next = cursor->player == (DUEL_INFO.localPlayer ^ 1) ? theirs[cursor->area]
                                                             : ours[cursor->area];

    _Bool crosses = next < 0;
    cursor->player ^= crosses;
    cursor->area = next < 0 ? -1 - next : next;
    cursor->index = 0;
}

static inline Point CursorPos(Ov002BoardMarkers *board) {
    Point point;

    Ov002_GetBoardPosition(&point, &board->entries, board->cursor.player, board->cursor.area,
            board->cursor.index);
    return point;
}

static inline void Notify(void) {
    gOv002_CardInfo.dirty = 1;
    data_ov002_022d1830.relations[0][0] = 0xffff;
}

/* The arrow keys move the cursor and skip an empty hand. The buttons pick the card or open its menu,
 * show its text, or cancel. SELECT with the arrow keys changes the layout of the field. */
void Ov002_HandleBoardKeys(Ov002BoardMarkers *board) {
    Ov002Cursor cursor;
    int changed = 0;

    if (IsBusy() != 0) {
        return;
    }
    CopyBits(&cursor, &board->cursor);
    if (!(gKeys.held & KEY_SELECT)) {
        for (;;) {
            if (!(gKeys.repeated & KEY_UP)) {
                break;
            }
            Move(&cursor, gOv002_CursorDownAreas, gOv002_AreaInFront);
            if (cursor.area == HAND) {
                int side = cursor.player;
                if (board->entries.hands[side].count == 0) {
                    CopyBits(&board->cursor, &cursor);
                    continue;
                }
                cursor.index = Ov002_GetHandIndexAtX(&board->entries.hands[side],
                        CursorPos(board).x);
            } else if (GetArea(&board->cursor) == HAND) {
                cursor.area = Ov002_GetBackRowSlotAtX((int)board, cursor.player,
                        CursorPos(board).x);
            }
            break;
        }
        for (;;) {
            if (!(gKeys.repeated & KEY_DOWN)) {
                break;
            }
            Move(&cursor, gOv002_AreaInFront, gOv002_CursorDownAreas);
            if (cursor.area == HAND) {
                int side = cursor.player;
                if (board->entries.hands[side].count == 0) {
                    CopyBits(&board->cursor, &cursor);
                    continue;
                }
                cursor.index = Ov002_GetHandIndexAtX(&board->entries.hands[side],
                        CursorPos(board).x);
            } else if (GetArea(&board->cursor) == HAND) {
                cursor.area = Ov002_GetBackRowSlotAtX((int)board, cursor.player,
                        CursorPos(board).x);
            }
            break;
        }
        if (cursor.area == HAND) {
            int index;
            int side = cursor.player;
            int count = board->entries.hands[side].count;
            if (count != 0) {
                index = cursor.index;
                if (gKeys.repeated & KEY_LEFT) {
                    if (side == (DUEL_INFO.localPlayer ^ 1)) {
                        index++;
                    } else {
                        index--;
                    }
                }
                if (gKeys.repeated & KEY_RIGHT) {
                    if (side == (DUEL_INFO.localPlayer ^ 1)) {
                        index--;
                    } else {
                        index++;
                    }
                }
                if (index < 0) {
                    index = count - 1;
                }
                if (index >= count) {
                    index = 0;
                }
                if (Ov002_ScrollHandToCard(&board->entries.hands[side], index)) {
                    Ov002_RefreshSelectableCards(board, 0);
                }
                cursor.index = index;
                cursor.visible = 1;
            } else {
                cursor.index = 0;
                cursor.visible = 0;
            }
        } else {
            if (gKeys.repeated & KEY_LEFT) {
                Move(&cursor, gOv002_BoardCursorMovesRight, gOv002_CursorLeftAreas);
            }
            if (gKeys.repeated & KEY_RIGHT) {
                Move(&cursor, gOv002_CursorLeftAreas, gOv002_BoardCursorMovesRight);
            }
            cursor.visible = 1;
        }
        if (cursor.player != board->cursor.player || cursor.area != board->cursor.area ||
                cursor.index != board->cursor.index) {
            Notify();
            Sound_PlayEffect(SOUND_CURSOR, -1, 0, 3);
            changed = 1;
        }
    }
    if (cursor.area == HAND && board->entries.hands[cursor.player].count == 0) {
        cursor.area = FIRST_BACK_ROW + 2;       /* the middle of the row */
        cursor.index = 0;
    }
    board->cursor.raw = board->previous.raw = cursor.raw;
    if (changed) {
        return;
    }
    if (gOv002_ActionMenu.active == 0) {
        return;
    }
    if (Released() & KEY_A) {
        if (Ov002_CanPickCursorCard(board)) {
            Ov002_ConfirmFieldSelection(&gOv002_ActionMenu);
        } else {
            Ov002_OpenActionMenu(&gOv002_ActionMenu, 1);
        }
    } else if (gKeys.pressed & KEY_X) {
        Ov002_ToggleCardText(&gOv002_ActionMenu);
    } else if (gKeys.pressed & KEY_B) {
        if (gOv002_DuelScene.cardText) {
            Ov002_ToggleCardText(&gOv002_ActionMenu);
        } else {
            Ov002_CancelFieldSelection(&gOv002_ActionMenu);
        }
    } else if (gKeys.pressed & (KEY_L | KEY_R)) {
        /* Selection kind 1 is the draw of the Draw Phase. */
        if (Ov002_IsKind1SelectionActive(&gOv002_ActionMenu.active)) {
            cursor.player = DUEL_INFO.localPlayer;
            cursor.area = DECK;
            cursor.index = 0;
            board->cursor.raw = board->previous.raw = cursor.raw;
            Notify();
            Ov002_ConfirmFieldSelection(&gOv002_ActionMenu);
        } else if (!Ov002_IsDialogBlocking(&gOv002_Dialog)) {
            Ov002_ToggleCardText(&gOv002_ActionMenu);
        }
    }
    if (!(gKeys.held & KEY_SELECT)) {
        return;
    }
    if (!(gKeys.pressed & ARROW_KEYS)) {
        return;
    }
    if (gKeys.pressed & (KEY_LEFT | KEY_RIGHT)) {
        gSave_OptionBits.duelLayout ^= 1;
    }
    if (gKeys.pressed & (KEY_UP | KEY_DOWN)) {
        gSave_OptionBits.duelLayout ^= 2;
    }
    Ov002_LoadDuelField(board);
    gOv002_CardInfo.name = 0;
}
