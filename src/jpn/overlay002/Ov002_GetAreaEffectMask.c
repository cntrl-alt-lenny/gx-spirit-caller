#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_stats.h"

int Ov002_GetAreaEffectMask(int player, int area) {
    return Ov002_ListCards(player, 0xfffe, area) != 0 ? 1 << ACTION_ACTIVATE : 0;
}
