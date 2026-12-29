#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_resolve_moves.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern int Card_HasSameName(int first, int second);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);

int Ov002_ResolveBurstStreamOfDestruction(Ov002Effect *effect, Ov002Effect *previous) {
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        for (i = 0; i <= 4; i++) {
            if (Card_HasSameName(Ov002_GetSlotCardId(effect->player, i),
                    BLUE_EYES_WHITE_DRAGON_0FA7) != 0
                && Ov002_IsSlotUnaffectedByEffect(effect, effect->player, i) != 0) {
                Ov002_QueueAddSlotEffect(effect->player, i, effect->id, 1, 0);
            }
        }
        Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    }
    return Ov002_ResolveDestroyFittingSlots(effect, previous);
}
