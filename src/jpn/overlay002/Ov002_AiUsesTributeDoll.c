#include "../game/ov002_ai.h"

extern s32 Ov002_AiFindFallbackTribute(int player, s32 forSummon);
extern s32 Ov002_GetSlotAttack(s32 player, s32 slot);

s32 Ov002_AiUsesTributeDoll(Ov002Effect *effect) {
    s32 tribute = Ov002_AiFindFallbackTribute(effect->player, 0);
    if (tribute == -1) {
        return 0;
    }
    return Ov002_GetSlotAttack(tribute & 0xff, ((u16)tribute >> 8) & 0xff) < 2300;
}
