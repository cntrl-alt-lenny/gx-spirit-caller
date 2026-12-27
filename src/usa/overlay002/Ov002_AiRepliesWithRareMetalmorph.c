#include "../game/ov002_ai.h"

extern int Card_GetType(int id);
extern int Ov002_GetTargetSlot(void *, int);
extern int Ov002_EffectFitsSlot(void *effect, int player, int slot);

int Ov002_AiRepliesWithRareMetalmorph(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
        return 0;
    }
    if (previous->targetCount == 1) {
        if ((unsigned char)((unsigned short)Ov002_GetTargetSlot(previous, 0) >> 8) <= 10) {
            int target = Ov002_GetTargetSlot(previous, 0);
            unsigned char slot = (unsigned short)target >> 8;
            unsigned char player = target;
            if (player == effect->player) {
                if (Ov002_EffectFitsSlot(effect, player, slot) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
