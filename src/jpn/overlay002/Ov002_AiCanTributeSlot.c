#include "../game/ov002_ai.h"
#include "../game/ov002_summon_rules.h"

int Ov002_AiCanTributeSlot(int player, int slotPlayer, int slot, int forSummon) {
    if (forSummon != 0) {
        return Ov002_CanTributeForSummon(player, slotPlayer, slot);
    }
    return Ov002_CanTribute(player, slotPlayer, slot);
}
