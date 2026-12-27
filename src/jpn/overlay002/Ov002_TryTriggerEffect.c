#include "../game/ov002_chain.h"

extern int Ov002_FindCopyByCardId(int player, unsigned short cardId);
extern int Ov002_CheckPackedEffectActivation(int packed, int value, int extra);
extern void func_ov002_021e2d90(int mode, int packed, int copy, int value);

/* An accepted trigger can still be discarded as a duplicate by the pending queue. */
int Ov002_TryTriggerEffect(int trigger, int copy, int value) {
    int result;

    if ((copy >> 1) == 0) {
        unsigned player;
        unsigned short cardId;
        int foundCopy;

        player = ((unsigned)trigger & 0x80000000) >> 31;
        cardId = (unsigned short)trigger;
        foundCopy = Ov002_FindCopyByCardId(player, cardId);
        copy = (unsigned short)foundCopy;
    }
    result = Ov002_CheckPackedEffectActivation(trigger, copy, value);
    if (result == 0) {
        return 0;
    }
    func_ov002_021e2d90(QUEUE_PENDING, trigger, copy, value);
    return 1;
}
