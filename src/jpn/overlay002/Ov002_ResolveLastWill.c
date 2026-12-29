#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_resolve.h"
#include "../game/ov002_resolve_summon.h"

/* Played as a card it only marks the player and shows message 0xa2. As the later off-field
 * trigger it removes the mark and Summons from the deck. */
int Ov002_ResolveLastWill(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category != OFF_FIELD_TRIGGER || effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
        Ov002_ShowPrompt(effect->player, 0xa2);
        return 0;
    }

    if (EFFECTS.resolveResult == 0x80) {
        Ov002_QueueRemoveSlotEffect(effect->player, PLAYER_EFFECTS, effect->id, 0);
    }
    return Ov002_ResolveSummonFilteredDeckChoice(effect, previous);
}
