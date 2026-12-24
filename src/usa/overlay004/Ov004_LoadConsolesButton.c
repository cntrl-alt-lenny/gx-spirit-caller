#include "../game/ov004_core.h"

/* The button says what it does: "Wait for opponent" or "Look for opponent". */
void Ov004_LoadConsolesButton(int isWaiting) {
    Ov004_LoadConsolesText(0, GameText_Get(isWaiting + TEXT_LIST), 128);
}
