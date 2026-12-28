#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotAttack(int player, int slot);
extern int Card_GetAttackOrUnknown(int id);

/* An opposing monster that the virus card destroys: ATK 1500 or more for Crush Card Virus, 1500 or
 * less for Deck Devastation Virus, which takes the printed ATK of a face-down monster. */
int Ov002_IsVirusDestructionCandidate(Ov002Effect *effect, int player, int slot) {
    if (player != 1 - effect->player) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (Ov002_CanEffectDestroySlot(effect, player, slot, 0) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    switch (effect->id) {
    case CRUSH_CARD_VIRUS:
        return Ov002_GetSlotAttack(player, slot) >= 1500;
    case DECK_DEVASTATION_VIRUS:
        if (SLOT(player, slot).faceUp != 0) {
            return Ov002_GetSlotAttack(player, slot) <= 1500;
        }
        return Card_GetAttackOrUnknown(SLOT(player, slot).card.id) <= 1500;
    default:
        return 1;
    }
}
