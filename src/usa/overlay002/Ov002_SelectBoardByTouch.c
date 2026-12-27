#include "../game/ov002_markers.h"

typedef unsigned short u16;

typedef struct { int f0; unsigned int f4; } Data;
extern Data gSave;
extern Data data_ov002_022cd65c;
extern int Ov002_HitTestHand(void *hand, int x, int y);
extern int Ov002_ScrollHandToCard(void *hand, int index);
extern void Ov002_RefreshSelectableCards(Ov002BoardMarkers *board, int reset);

int Ov002_SelectBoardByTouch(Ov002BoardMarkers *self, int x, int y) {
    int i, handIndex;
    Ov002HandView *hand;
    unsigned int flags;
    int side, dx, dy;

    for (i = 0, hand = self->entries.hands; i < 2; i++, hand++) {
        handIndex = Ov002_HitTestHand(hand, x, y);
        if (handIndex >= 0) {
            Ov002Cursor cursor;
            if (Ov002_ScrollHandToCard(&self->entries.hands[i], handIndex)) {
                Ov002_RefreshSelectableCards(self, 0);
            }
            cursor.player = i;
            cursor.area = HAND;
            cursor.index = handIndex;
            cursor.visible = 1;
            cursor.unk15 = 0;
            self->cursor.raw = cursor.raw;
            return 1;
        }
    }
    side = data_ov002_022cd65c.f4;
    flags = (gSave.f4 << 27) >> 30;
    if (flags & 1) {
        x += 24;
    }
    if (flags & 2) {
        y += 16;
    }
    if (y < 104) {
        x = 280 - x;
        side ^= 1;
        y = 208 - y;
    }
    dx = x - 70;
    if (dx >= - 24) {
        if (dx < 0) {
            Ov002Cursor cursor;
            dy = y - 105;
            if (dy >= 0 && dy < 58) {
                cursor.player = side;
                cursor.area = dy < 29 ? FIELD_SLOT : EXTRA_DECK;
                cursor.index = 0;
                cursor.visible = 1;
                cursor.unk15 = 0;
                self->cursor.raw = cursor.raw;
                return 1;
            }
        } else if (dx < 140) {
            int col = dx / 28;
            Ov002Cursor cursor;
            dy = y - 105;
            if (dx % 28 == 0 || dy % 29 == 0) {
                return 0;
            }
            if (dy >= 0 && dy < 58) {
                cursor.player = side;
                cursor.area = col + (dy < 29 ? 0 : FIRST_BACK_ROW);
                cursor.index = 0;
                cursor.visible = 1;
                cursor.unk15 = 0;
                self->cursor.raw = cursor.raw;
                return 1;
            }
        } else if (dx < 164) {
            Ov002Cursor cursor;
            dy = y - 105;
            if (dx % 28 == 0 || dy % 29 == 0) {
                return 0;
            }
            if (dy >= 0 && dy < 58) {
                cursor.player = side;
                cursor.area = dy < 29 ? GRAVE : DECK;
                cursor.index = 0;
                cursor.visible = 1;
                cursor.unk15 = 0;
                self->cursor.raw = cursor.raw;
                return 1;
            }
        } else if (dx < 187) {
            Ov002Cursor cursor;
            dy = y - 105;
            if (dx == 164 || dy % 29 == 0) {
                return 0;
            }
            if (dy >= 0 && dy < 29) {
                cursor.player = side;
                cursor.area = REMOVED;
                cursor.index = 0;
                cursor.visible = 1;
                cursor.unk15 = 0;
                self->cursor.raw = cursor.raw;
                return 1;
            }
        }
    }
    return 0;
}
