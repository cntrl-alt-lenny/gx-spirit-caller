#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"

int Ov002_AiRepliesToOpposingCard(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    return previous->player != effect->player;
}
