#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_IsEffectMonsterInSlot(int player, int slot); /* Is it an Effect Monster? */
extern int Card_IsElementalHero(int id);

/* Face-up monsters that are not immune to the effect, then a rule for each card. */
int Ov002_FitsSlotFaceUpGroupEffect(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    switch (effect->id) {
    case SHIELD_SWORD:
    case ZERO_GRAVITY:
        return 1;
    case ROULETTE_BARREL:
        /* The die roll to test is the Level to look for. */
        return effect->targets[2] == Ov002_GetSlotLevel(player, slot);
    case LABYRINTH_OF_NIGHTMARE:
        return player == DUEL.turnPlayer;
    case CURSE_OF_ANUBIS:
        /* Only attack position, which is zero. */
        if (SLOT(player, slot).battlePosition != 0) {
            return 0;
        }
        return Ov002_IsEffectMonsterInSlot(player, slot);
    case TRIANGLE_ECSTASY_SPARK:
        return Ov002_GetSlotCardId(player, slot) == HARPIE_LADY_SISTERS;
    case BURST_RETURN:
        if (Card_IsElementalHero(Ov002_GetSlotCardId(player, slot)) &&
                Ov002_GetSlotCardId(player, slot) != ELEMENTAL_HERO_BURSTINATRIX) {
            return 1;
        }
        return 0;
    }
    return 0;
}
