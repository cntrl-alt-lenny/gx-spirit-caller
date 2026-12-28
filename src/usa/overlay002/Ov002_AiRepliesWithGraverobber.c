#include "../game/ov002_ai.h"

extern unsigned short Ov002_GetTargetSlot(Ov002Effect *effect, int index);
extern int Ov002_GetTargetCopy(Ov002Effect *effect, int index);
extern unsigned int Card_GetType(int id);

int Ov002_AiRepliesWithGraverobber(Ov002Effect *effect, Ov002Effect *previous) {
    int i;

    if (!previous) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    for (i = 0; i < previous->targetCount; i++) {
        int target = Ov002_GetTargetSlot(previous, i);
        u16 packed = target;
        int area = (packed >> 8) & 0xff;
        if ((target & 0xff) != effect->player && area == GRAVE) {
            int copy = Ov002_GetTargetCopy(previous, i);
            if (Card_GetType(DUEL.records[copy].id) == CARD_TYPE_SPELL) {
                AI_STATE.choice = copy;
                return 1;
            }
        }
    }
    return 0;
}
