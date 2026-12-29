#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateWithListableOtherHandCard(Ov002Effect *effect, Ov002Effect *unusedContext) {
    u32 i;

    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        i = 0;
        if (i < DUEL.players[effect->player & 1U].handCount) {
            do {
                Ov002CardWord *entry = &DUEL.players[effect->player & 1].hand[i];
                u32 value = COPY_AT(entry);
                if (value != effect->copy) {
                    if (Ov002_CountListableCards(effect->player, effect->id, i) != 0) {
                        return 1;
                    }
                }
            } while (++i < DUEL.players[effect->player & 1].handCount);
        }
        return 0;
    }
    return 1;
}
