#include "../game/ov002_view.h"
#include "../game/ov002_field.h"
#include "../game/ov002_turn.h"

static inline u16 PackLocation(u16 player, u16 area, u16 index, int faceUp) {
    Ov002BoardLocation location;

    location.player = player;
    location.area = area;
    location.index = index;
    location.faceUp = faceUp;
    location.battlePosition = 0;
    return *(u16 *)&location;
}

/* An unspecified area starts in the middle of the local player's visible hand. */
void Ov002_SetBoardCursor(struct Ov002BoardMarkers *board, int player, int area, int index) {
    if ((unsigned)area >= 16) {
        int count;

        player = DUEL_INFO.localPlayer;
        count = board->entries.hands[player].count;
        if (count >= HAND_WINDOW) {
            count = HAND_WINDOW;
        }
        index = board->entries.hands[player].first + count / 2;
        board->cursor.raw = PackLocation(player, HAND, index, 0);
    } else if (area <= LAST_MONSTER_SLOT && (unsigned)index >= 16) {
        board->cursor.raw = PackLocation(player, area, 0, 0);
    } else {
        board->cursor.raw = PackLocation(player, area, index, 1);
    }
    board->requested.raw = PackLocation(player, area, index, 0);
    board->previous.raw = board->cursor.raw;
}
