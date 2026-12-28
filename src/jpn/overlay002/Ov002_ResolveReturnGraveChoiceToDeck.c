#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);

int Ov002_ResolveReturnGraveChoiceToDeck(Ov002Effect *effect) {
    int copy;

    if (effect->choiceCount == 1) {
        copy = Ov002_GetTargetCopy(effect, 0);
        if (Ov002_FindInGrave(effect->player, copy) >= 0) {
            switch (effect->id) {
            case RECYCLE:
                Ov002_QueueMoveCopyGraveToDeck(effect->player, copy, 0);
                break;
            default:
                Ov002_QueueMoveCopyGraveToDeck(effect->player, copy, 1);
            }
        }
    }
    return 0;
}
