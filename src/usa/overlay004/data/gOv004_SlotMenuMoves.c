#include "../../game/ov004_cursor_moves.h"
#include "../ov004_wifi.h"

const UiCursorMoves gOv004_SlotMenuMoves[2][4] = {
    {{SLOT_STAY, SLOT_PREVIOUS, SLOT_STAY, SLOT_PREVIOUS}, {3, 0, 3, 0},
     {SLOT_STAY, SLOT_STAY, SLOT_STAY, SLOT_STAY}, {1, 0, 1, 0}},
    {{SLOT_STAY, SLOT_PREVIOUS, SLOT_STAY, SLOT_PREVIOUS}, {3, 0, 2, 0}, {1, 0, 3, 0}, {2, 0, 1, 0}},
};
const UiRect gOv004_SlotMenuButtons[2][4] = {
    {{8, 32, 248, 92}, {8, 100, 126, 160}, {0, 0, 0, 0}, {131, 100, 248, 160}},
    {{8, 32, 248, 92}, {8, 100, 100, 160}, {104, 100, 196, 160}, {200, 100, 248, 160}},
};
