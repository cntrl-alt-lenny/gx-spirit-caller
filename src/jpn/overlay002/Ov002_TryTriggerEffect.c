#include "../game/ov002_chain.h"

extern int Ov002_FindCopyByCardId(int player, u32 cardId);
/* A u16 copy parameter adds a narrowing instruction here. */
extern int Ov002_CheckPackedEffectActivation(u32 packed, int copy, int value);
extern void Ov002_QueuePackedEffect(int mode, u32 packed, int copy, u32 value);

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
    Ov002_QueuePackedEffect(QUEUE_PENDING, trigger, copy, value);
    return 1;
}
