#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"

extern unsigned int Card_GetType(int id);

int Ov002_AiRepliesWithRoyalDecree(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (Card_GetType(previous->id) != 23) {
        return 0;
    }
    return Ov002_AiRepliesToOpposingCard(effect, previous);
}
