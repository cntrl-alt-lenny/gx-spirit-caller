#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_CanSpecialSummon(int);
extern int Ov002_FindCard(int copy);
extern int func_ov002_021c3528(int, int, int);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveSummonRemovedTarget(Ov002Effect *effect) {
    u32 result;
    int high;
    u16 index;
    int player;
    int area;

    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (effect->unk7 == 1) {
        result = Ov002_FindCard(Ov002_GetTargetCopy(effect, 0));
        player = (u8)result;
        high = (u16)(result >> 16);
        index = high;
        area = (u8)((u16)result >> 8);
        if (area == REMOVED) {
            if (func_ov002_021c3528(effect->player, player, index) != 0) {
                func_ov002_0227acc8(effect->player, &DUEL.players[player & 1].removed[(u16)high], 1,
                        0);
            }
        }
    }
    return 0;
}
