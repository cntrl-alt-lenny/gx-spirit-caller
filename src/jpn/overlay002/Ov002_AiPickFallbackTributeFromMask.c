#include "../game/ov002_ai.h"

extern int func_ov002_0228ccb0(int player, u32 mask, int excludeConditional);
extern int func_ov002_0228cf9c(int player, u32 mask, int limitTo1400);

/* Try the opponent first. A successful result packs the slot above the player byte. */
int Ov002_AiPickFallbackTributeFromMask(int player, int forSummon, u32 mask) {
    int opponent = 1 - player;
    int slot = func_ov002_0228ccb0(opponent, mask, 0);

    if (slot >= 0) {
        return (unsigned short)((opponent & 0xff) | ((unsigned char)slot << 8));
    }
    slot = func_ov002_0228cf9c(player, mask, 0);
    if (slot < 0) {
        return -1;
    }
    return (unsigned short)((player & 0xff) | ((unsigned char)slot << 8));
}
