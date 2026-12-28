#include "../game/ov002_effect_steps.h"

extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);
extern int Ov002_HasSendableHandCost(int player, int remaining, int excluded, int check, int kind);
extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Answers a Spell without an icon that the same player used from a field slot (category 0).
 * Every other card in the hand must be able to go to the grave as the cost. */
int Ov002_CanActivateSerialSpell(Ov002Effect *effect, Ov002Effect *previous) {
    int handCount;

    if (previous == 0) {
        return 0;
    }
    if (previous->slot > FIELD_SLOT) {
        return 0;
    }
    if (previous->category != 0) {
        return 0;
    }
    if (previous->player != effect->player) {
        return 0;
    }
    if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
        return 0;
    }
    if (Card_GetIcon(previous->id) != 0) {
        return 0;
    }

    handCount = Ov002_CountHandExceptSource(effect, effect->player);
    if (Ov002_HasSendableHandCost(effect->player, handCount, effect->copy, 0, 0) == 0) {
        return 0;
    }
    if (Ov002_CanActivateWithDiscardCost(effect, previous) != 0) {
        return 2;
    }
    return 0;
}
