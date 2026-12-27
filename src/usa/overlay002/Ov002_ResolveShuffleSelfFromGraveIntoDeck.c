#include "../game/ov002_effect_steps.h"

extern int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
extern void Ov002_QueueDeckShuffle(int player);

int Ov002_ResolveShuffleSelfFromGraveIntoDeck(Ov002Effect *effect) {
    if (Ov002_QueueMoveCopyGraveToDeck(effect->player, effect->copy, 1)) {
        Ov002_QueueDeckShuffle(effect->player);
    }
    return 0;
}
