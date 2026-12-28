#include "../game/scene2d.h"
#include "../game/ov002_markers.h"
#include "../game/ov002_turn.h"


/* The back-row slot under screen column x on the given player's side; the other side counts from
 * right to left. */
int Ov002_GetBackRowSlotAtX(int unused, int player, int x) {
    int column;
    if (gSave.duelLayout & 1) {
        x += 24;
    }
    column = (x - 70) / 28;
    if (column <= 0) {
        column = 0;
    }
    if (column > FIELD_SLOT - FIRST_BACK_ROW - 1) {
        column = FIELD_SLOT - FIRST_BACK_ROW - 1;
    }
    if (player == (DUEL_INFO.localPlayer ^ 1)) {
        return FIELD_SLOT - 1 - column;
    }
    return column + FIRST_BACK_ROW;
}
