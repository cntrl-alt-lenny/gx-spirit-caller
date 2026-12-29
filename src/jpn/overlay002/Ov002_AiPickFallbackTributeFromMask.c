#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

/* Try the opponent first. A successful result packs the slot above the player byte. */
int Ov002_AiPickFallbackTributeFromMask(int player, int forSummon, u32 mask) {
    int opponent = 1 - player;
    int slot = Ov002_AiPickPriorityOrStrongSlot(opponent, mask, 0);

    if (slot >= 0) {
        return (unsigned short)((opponent & 0xff) | ((unsigned char)slot << 8));
    }
    slot = Ov002_AiPickExpendableSlot(player, mask, 0);
    if (slot < 0) {
        return -1;
    }
    return (unsigned short)((player & 0xff) | ((unsigned char)slot << 8));
}
