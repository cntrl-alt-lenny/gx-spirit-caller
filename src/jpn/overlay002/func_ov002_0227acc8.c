#include "../game/ov002_summon.h"

extern void func_ov002_0227ab74(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags) {
    func_ov002_0227ab74(player, card, faceUp, ASK_POSITION, sourceAndFlags);
}
