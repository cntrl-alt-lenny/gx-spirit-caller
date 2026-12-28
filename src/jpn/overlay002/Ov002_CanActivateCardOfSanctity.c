#include "../game/ov002_effect_steps.h"

extern int Ov002_CanRemoveSlotFromPlay(int player, int slot, int unused2);
extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);

/* Needs two cards in the Deck. With the Spell/Trap table event nothing else is checked. Otherwise
 * the first other card on the field must be removable from play. With no other card there, another
 * card in hand is enough. */
int Ov002_CanActivateCardOfSanctity(Ov002Effect *effect) {
    int i;
    u32 base;
    Ov002Slot *slot;
    int offset;
    int player = effect->player;
    if (DUEL.players[player & 1].deckCount < 2) return 0;
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        slot = DUEL.players[player & 1].slots;
        for (i = 0, offset = 0, base = (u32)slot; i <= FIELD_SLOT;
                i++, slot++, offset += sizeof(Ov002Slot)) {
            if (slot->card.id != 0 &&
                    effect->copy != COPY(((Ov002Slot *)(base + offset))->card)) {
                return Ov002_CanRemoveSlotFromPlay(player, i, 0) != 0;
            }
        }
        return Ov002_CountHandExceptSource(effect, player) != 0;
    }
    return 1;
}
