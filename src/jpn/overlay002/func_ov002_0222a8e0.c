#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveGrantSelfExtraAttack(Ov002Effect *effect) {
    int player = effect->player;
    int slot = effect->slot;
    int copy = effect->copy;
    Ov002CardWord *card = &SLOT(player, slot).card;

    if (copy != COPY_AT(card)) {
        return 0;
    }
    if (SLOT(player, slot).faceUp != 0) {
        Ov002_QueueAddSlotEffect(player, slot, EFFECT_KEY_EXTRA_ATTACK, 4, 0);
    }
    return 0;
}
