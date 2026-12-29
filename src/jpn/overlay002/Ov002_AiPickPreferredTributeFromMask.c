#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

/* Try the opponent first. A successful result packs the slot above the player byte. */
int Ov002_AiPickPreferredTributeFromMask(int player, int forSummon, u32 mask) {
    int slot;
    int opponent = 1 - player;

    slot = Ov002_AiPickPriorityOrStrongSlot(opponent, mask, 0);
    if (slot >= 0) {
        return (u16)((u8)opponent | ((u8)slot << 8));
    }
    slot = Ov002_AiPickExpendableSlot(player, mask, 1);
    if (slot < 0) {
        return -1;
    }
    return (u16)((u8)player | ((u8)slot << 8));
}
