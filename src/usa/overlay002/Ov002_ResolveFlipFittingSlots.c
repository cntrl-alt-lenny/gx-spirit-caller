#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_FlipCardByEffect(const Ov002Effect *effect, int player, int slot, int checkFlip);

int Ov002_ResolveFlipFittingSlots(Ov002Effect *effect) {
    int i;
    int player;
    int slot;

    for (i = 0; i < 2; i++) {
        player = TURN.turnPlayer ^ i;
        for (slot = 0; slot <= 10; slot++) {
            if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
                Ov002_FlipCardByEffect(effect, player, slot, 1);
            }
        }
    }
    return 0;
}
