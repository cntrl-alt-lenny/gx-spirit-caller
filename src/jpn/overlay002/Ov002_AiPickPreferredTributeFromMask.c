#include "../game/ov002_ai.h"

extern int Ov002_AiPickPriorityOrStrongSlot(int player, u32 mask, int excludeConditional);
extern int Ov002_AiPickExpendableSlot(int player, u32 mask, int limitTo1400);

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
