#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov002_ResolveSummonFilteredDeckChoice(Ov002Effect *effect, Ov002Effect *unusedPrevious);

/* Played as a card it only marks the player and shows message 0xa2. As the later off-field
 * trigger it removes the mark and Summons from the deck. */
int Ov002_ResolveLastWill(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category != OFF_FIELD_TRIGGER || effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
        Ov002_ShowPrompt(effect->player, 0xa2);
        return 0;
    }

    if (EFFECTS.resolveResult == 0x80) {
        Ov002_QueueRemoveSlotEffect(effect->player, PLAYER_EFFECTS, effect->id, 0);
    }
    return Ov002_ResolveSummonFilteredDeckChoice(effect, previous);
}
