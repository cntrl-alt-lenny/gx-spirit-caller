#include "../game/scene2d.h"
#include "../game/ov002_markers.h"
#include "../game/ov002_turn.h"

/* The local player's half of the field in pixels, without the shift for the layout. The other half
 * is the same, turned around. */
enum {
    FIELD_WIDTH = 280, FIELD_HEIGHT = 208, HALF_TOP = 104, FIRST_ROW_Y = 105,
    SLOTS_X = 70, SLOT_WIDTH = 28, SLOT_HEIGHT = 29, SIDE_WIDTH = 24,
    SLOTS_WIDTH = MONSTER_SLOTS * SLOT_WIDTH, REMOVED_RIGHT = 187
};

extern int Ov002_HitTestHand(Ov002HandView *hand, int x, int y);
extern int Ov002_ScrollHandToCard(Ov002HandView *hand, int index);
extern void Ov002_RefreshSelectableCards(Ov002BoardMarkers *board, int reset);

/* Moves the cursor to the touched card or zone. Returns 0 when the point is beside all of them. */
int Ov002_SelectBoardByTouch(Ov002BoardMarkers *self, int x, int y) {
    int i, handIndex;
    Ov002HandView *hand;
    unsigned int layout;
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
    side = DUEL_INFO.localPlayer;
    layout = gSave.duelLayout;
    if (layout & 1) {
        x += 24;
    }
    if (layout & 2) {
        y += 16;
    }
    if (y < HALF_TOP) {
        x = FIELD_WIDTH - x;
        side ^= 1;
        y = FIELD_HEIGHT - y;
    }
    dx = x - SLOTS_X;
    if (dx >= -SIDE_WIDTH) {
        if (dx < 0) {
            Ov002Cursor cursor;

            dy = y - FIRST_ROW_Y;
            if (dy >= 0 && dy < 2 * SLOT_HEIGHT) {
                cursor.player = side;
                cursor.area = dy < SLOT_HEIGHT ? FIELD_SLOT : EXTRA_DECK;
                cursor.index = 0;
                cursor.visible = 1;
                cursor.unk15 = 0;
                self->cursor.raw = cursor.raw;
                return 1;
            }
        } else if (dx < SLOTS_WIDTH) {
            int column = dx / SLOT_WIDTH;
            Ov002Cursor cursor;

            dy = y - FIRST_ROW_Y;
            if (dx % SLOT_WIDTH == 0 || dy % SLOT_HEIGHT == 0) {
                return 0;
            }
            if (dy >= 0 && dy < 2 * SLOT_HEIGHT) {
                cursor.player = side;
                cursor.area = column + (dy < SLOT_HEIGHT ? 0 : FIRST_BACK_ROW);
                cursor.index = 0;
                cursor.visible = 1;
                cursor.unk15 = 0;
                self->cursor.raw = cursor.raw;
                return 1;
            }
        } else if (dx < SLOTS_WIDTH + SIDE_WIDTH) {
            Ov002Cursor cursor;

            dy = y - FIRST_ROW_Y;
            if (dx % SLOT_WIDTH == 0 || dy % SLOT_HEIGHT == 0) {
                return 0;
            }
            if (dy >= 0 && dy < 2 * SLOT_HEIGHT) {
                cursor.player = side;
                cursor.area = dy < SLOT_HEIGHT ? GRAVE : DECK;
                cursor.index = 0;
                cursor.visible = 1;
                cursor.unk15 = 0;
                self->cursor.raw = cursor.raw;
                return 1;
            }
        } else if (dx < REMOVED_RIGHT) {
            Ov002Cursor cursor;

            dy = y - FIRST_ROW_Y;
            if (dx == SLOTS_WIDTH + SIDE_WIDTH || dy % SLOT_HEIGHT == 0) {
                return 0;
            }
            if (dy >= 0 && dy < SLOT_HEIGHT) {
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
