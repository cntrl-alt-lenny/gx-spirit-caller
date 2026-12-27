#include "../game/ov002_ai.h"

extern int Ov002_GetFittingSlotsInCurrentMode(void *effect);
extern int Ov002_AiPickPreferredTributeFromMask(int player, int forSummon, int mask);
extern int Ov002_GetSlotAttack(int, int);
extern int Ov002_CountFittingSlotsOf(void *effect, int player);

int Ov002_AiRepliesWithBurstBreath(Ov002Effect *effect) {
    int mask;
    int result;
    unsigned short tribute;

    mask = Ov002_GetFittingSlotsInCurrentMode(effect);
    result = Ov002_AiPickPreferredTributeFromMask(effect->player, 0, mask);
    if (result < 0) {
        return 0;
    }
    effect->unk7 = 1;
    tribute = (unsigned short)result;
    effect->targets[0] = Ov002_GetSlotAttack(result & 0xff, (tribute >> 8) & 0xff);
    result = Ov002_CountFittingSlotsOf(effect, 1 - effect->player);
    return result > 0 ? 1 : 0;
}
