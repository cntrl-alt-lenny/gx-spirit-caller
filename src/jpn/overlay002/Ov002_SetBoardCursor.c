#include "../game/ov002_view.h"
#include "../game/ov002_field.h"

extern struct { int unk0; int player; } data_ov002_022cd65c;

static inline u16 pack(u16 player, u16 area, u16 index, int flag) {
    Ov002BoardLocation location;

    location.player = player;
    location.area = area;
    location.index = index;
    location.faceUp = flag;
    location.battlePosition = 0;
    return *(u16 *)&location;
}

/* An unspecified area starts in the middle of the visible hand. */
void Ov002_SetBoardCursor(Ov002BoardView *board, int player, int area, int index) {
    if ((unsigned)area >= 16) {
        int count;

        player = data_ov002_022cd65c.player;
        count = board->entries.hands[player].count;
        if (count >= HAND_WINDOW) {
            count = HAND_WINDOW;
        }
        index = board->entries.hands[player].first + count / 2;
        board->cursor.raw = pack(player, HAND, index, 0);
    } else if (area <= LAST_MONSTER_SLOT && (unsigned)index >= 16) {
        board->cursor.raw = pack(player, area, 0, 0);
    } else {
        board->cursor.raw = pack(player, area, index, 1);
    }
    board->requested.raw = pack(player, area, index, 0);
    board->previous.raw = board->cursor.raw;
}
