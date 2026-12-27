#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

extern int Ov002_ListCards(int player, int card, int filter);

int Ov002_GetAreaEffectMask(int player, int area) {
    return Ov002_ListCards(player, 0xfffe, area) != 0 ? 1 << ACTION_ACTIVATE : 0;
}
