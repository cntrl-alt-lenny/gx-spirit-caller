#include "../game/ov002_effect_steps.h"

extern char data_ov002_022d0d8c[];
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int);
extern void func_ov002_0226af64(int player);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);
extern void Ov002_QueueDeckShuffle(int player);

int Ov002_ResolveSendDeckChoiceToGrave(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_RequestCardListChoice(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        if (*(u16 *)(data_ov002_022d0d8c + 0xb0) == 0) {
            return 0x7e;
        }
        Ov002_QueueRemoveFromPlayOrSendToGrave(1 - effect->player, *(u16 *)(data_ov002_022d0d8c +
                0xb2), 1);
        return 0x7d;
    case 0x7e:
        func_ov002_0226af64(effect->player);
        return 0x7d;
    case 0x7d:
        Ov002_QueueDeckShuffle(1 - effect->player);
        return 0;
    }
    return 0;
}
