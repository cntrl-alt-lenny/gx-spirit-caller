#include "../game/ov002_ai.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_AiRepliesToOpposingCard(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiRepliesWithImperialOrder(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (Card_GetType(previous->id) != 22) {
        return 0;
    }
    return Ov002_AiRepliesToOpposingCard(effect, previous);
}
