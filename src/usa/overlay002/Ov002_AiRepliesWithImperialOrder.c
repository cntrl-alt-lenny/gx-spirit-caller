#include "../game/ov002_ai.h"

extern int Card_GetType(unsigned short id);
extern int func_ov002_0228a864(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiRepliesWithImperialOrder(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (Card_GetType(previous->id) != 22) {
        return 0;
    }
    return func_ov002_0228a864(effect, previous);
}
