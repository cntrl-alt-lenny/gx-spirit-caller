#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);

int Ov002_ResolveReturnOpponentGraveCopyToDeck(Ov002Effect *effect) {
    DestructionEvent *details = (DestructionEvent *)&effect->value;

    if (effect->event == EVENT_DESTROYED) {
        if (Ov002_FindInGrave(1 - effect->player, details->copy) >= 0) {
            Ov002_QueueMoveCopyGraveToDeck(1 - effect->player, details->copy, 1);
        }
    }
    return 0;
}
