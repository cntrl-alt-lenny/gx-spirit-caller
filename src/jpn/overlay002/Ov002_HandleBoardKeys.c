#include "../game/ov002_markers.h"
#include "../game/ov002_view.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { int x,y; } Point;
typedef struct { char pad[0x50]; u16 previous, held, pressed, repeat; } Pad;
typedef struct { int f0; int player; } Duel;
typedef struct { int f0; char pad[0x1c]; int flag; } Cursor;
typedef struct { char pad[0xec]; u16 value; } Info;
extern Info data_ov002_022d1830;
extern Cursor data_ov002_022d1968;
extern Pad gKeys;
extern Duel data_ov002_022cd65c;
extern const signed char data_ov002_022ca390[], data_ov002_022ca3a0[], data_ov002_022ca380[],
        data_ov002_022ca370[];
extern int data_ov002_022d10dc[];
typedef struct { u32 pad:3; u32 page:2; u32 rest:27; } Page;
extern Page data_02104e70;
extern void Ov002_GetBoardPosition(Point *out, char *board, int player, int area, int index);
extern int Ov002_GetBackRowSlotAtX(int, int player, int);
extern int Ov002_GetHandIndexAtX(Ov002HandView *hand, int);
extern int Ov002_ScrollHandToCard(void *hand, int index);
extern void Ov002_RefreshSelectableCards(char *board, int reset);
extern int Ov002_CanPickCursorCard(char *self);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Ov002_OpenActionMenu(void *self, int selectFirst);
extern void Ov002_ConfirmFieldSelection(Ov002ActionMenu *self);
extern void Ov002_ToggleCardText(void *menu);
extern void Ov002_CancelFieldSelection(Ov002ActionMenu *obj);
extern int func_ov002_022ae5dc(unsigned short *active);
extern int Ov002_IsDialogBlocking(int *dialog);
extern void Ov002_LoadDuelField(void *self);

static inline void CopyBits(Ov002Cursor *dst, const Ov002Cursor *src) {
    dst->raw = src->raw;
}

static inline int GetKind(const Ov002Cursor *cursor) {
    return cursor->area;
}

static inline _Bool IsBusy(void) {
    return data_ov002_022d0e4c.inputDelay > 0;
}

static inline u16 Released(void) {
    return ~gKeys.held & (gKeys.held ^ gKeys.previous);
}

/* A negative table entry crosses to the other player and encodes -1 - area. */

static inline void Move(Ov002Cursor *p, const signed char *theirs, const signed char *ours) {
    int n = p->player == (data_ov002_022cd65c.player ^ 1) ? theirs[p->area] : ours[p->area];

    _Bool flip = n < 0;
    p->player ^= flip;
    p->area = n < 0 ? -1 - n : n;
    p->index = 0;
}

static inline Point CursorPos(Ov002BoardMarkers *board) {
    Point p;

    Ov002_GetBoardPosition(&p, (char *)board, board->cursor.player, board->cursor.area,
            board->cursor.index);
    return p;
}

static inline void Notify(void) {
    data_ov002_022d1968.flag = 1;
    data_ov002_022d1830.value = 0xffff;
}

void Ov002_HandleBoardKeys(Ov002BoardMarkers *board) {
    Ov002Cursor cursor;
    int changed = 0;

    if (IsBusy() != 0) {
        return;
    }
    CopyBits(&cursor, &board->cursor);
    if (!(gKeys.held & 4)) {
        for (;;) {
            if (!(gKeys.repeat & 0x40)) {
                break;
            }
            Move(&cursor, data_ov002_022ca3a0, data_ov002_022ca390);
            if (cursor.area == HAND) {
                int side = cursor.player;
                if (board->entries.hands[side].count == 0) {
                    CopyBits(&board->cursor, &cursor);
                    continue;
                }
                cursor.index = Ov002_GetHandIndexAtX(&board->entries.hands[side],
                        CursorPos(board).x);
            } else if (GetKind(&board->cursor) == HAND) {
                cursor.area = Ov002_GetBackRowSlotAtX((int)board, cursor.player,
                        CursorPos(board).x);
            }
            break;
        }
        for (;;) {
            if (!(gKeys.repeat & 0x80)) {
                break;
            }
            Move(&cursor, data_ov002_022ca390, data_ov002_022ca3a0);
            if (cursor.area == HAND) {
                int side = cursor.player;
                if (board->entries.hands[side].count == 0) {
                    CopyBits(&board->cursor, &cursor);
                    continue;
                }
                cursor.index = Ov002_GetHandIndexAtX(&board->entries.hands[side],
                        CursorPos(board).x);
            } else if (GetKind(&board->cursor) == HAND) {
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
                if (gKeys.repeat & 0x20) {
                    if (side == (data_ov002_022cd65c.player ^ 1)) {
                        index++;
                    } else {
                        index--;
                    }
                }
                if (gKeys.repeat & 0x10) {
                    if (side == (data_ov002_022cd65c.player ^ 1)) {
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
                    Ov002_RefreshSelectableCards((char *)board, 0);
                }
                cursor.index = index;
                cursor.visible = 1;
            } else {
                cursor.index = 0;
                cursor.visible = 0;
            }
        } else {
            if (gKeys.repeat & 0x20) {
                Move(&cursor, data_ov002_022ca380, data_ov002_022ca370);
            }
            if (gKeys.repeat & 0x10) {
                Move(&cursor, data_ov002_022ca370, data_ov002_022ca380);
            }
            cursor.visible = 1;
        }
        if (cursor.player != board->cursor.player || cursor.area != board->cursor.area ||
                cursor.index != board->cursor.index) {
            Notify();
            Sound_PlayEffect(0x38, -1, 0, 3);
            changed = 1;
        }
    }
    if (cursor.area == HAND && board->entries.hands[cursor.player].count == 0) {
        cursor.area = 7;
        cursor.index = 0;
    }
    board->cursor.raw = board->previous.raw = cursor.raw;
    if (changed) {
        return;
    }
    if (data_ov002_022d19bc.active == 0) {
        return;
    }
    if (Released() & 1) {
        if (Ov002_CanPickCursorCard((char *)board)) {
            Ov002_ConfirmFieldSelection(&data_ov002_022d19bc);
        } else {
            Ov002_OpenActionMenu(&data_ov002_022d19bc, 1);
        }
    } else if (gKeys.pressed & 0x400) {
        Ov002_ToggleCardText(&data_ov002_022d19bc);
    } else if (gKeys.pressed & 2) {
        if (data_ov002_022d0e4c.cardText) {
            Ov002_ToggleCardText(&data_ov002_022d19bc);
        } else {
            Ov002_CancelFieldSelection(&data_ov002_022d19bc);
        }
    } else if (gKeys.pressed & 0x300) {
        if (func_ov002_022ae5dc(&data_ov002_022d19bc.active)) {
            cursor.player = data_ov002_022cd65c.player;
            cursor.area = DECK;
            cursor.index = 0;
            board->cursor.raw = board->previous.raw = cursor.raw;
            Notify();
            Ov002_ConfirmFieldSelection(&data_ov002_022d19bc);
        } else if (!Ov002_IsDialogBlocking(data_ov002_022d10dc)) {
            Ov002_ToggleCardText(&data_ov002_022d19bc);
        }
    }
    if (!(gKeys.held & 4)) {
        return;
    }
    if (!(gKeys.pressed & 0xf0)) {
        return;
    }
    if (gKeys.pressed & 0x30) {
        data_02104e70.page ^= 1;
    }
    if (gKeys.pressed & 0xc0) {
        data_02104e70.page ^= 2;
    }
    Ov002_LoadDuelField(board);
    data_ov002_022d1968.f0 = 0;
}
