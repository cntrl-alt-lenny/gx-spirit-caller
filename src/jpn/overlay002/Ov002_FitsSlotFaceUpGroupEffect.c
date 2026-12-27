#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotLevel(int player, int slot);
extern int func_ov002_021b8f20(int player, int slot);
extern int Card_IsElementalHero(int id);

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
    if (func_ov002_021c1d64(effect, player, slot) != 0) {
        return 0;
    }
    switch (effect->id) {
    case SHIELD_SWORD:
    case ZERO_GRAVITY:
        return 1;
    case ROULETTE_BARREL:
        return *(unsigned short *)((char *)effect + 0xc) == Ov002_GetSlotLevel(player, slot);
    case LABYRINTH_OF_NIGHTMARE:
        return player == DUEL.turnPlayer;
    case CURSE_OF_ANUBIS:
        if (SLOT(player, slot).value != 0) {
            return 0;
        }
        return func_ov002_021b8f20(player, slot);
    case TRIANGLE_ECSTASY_SPARK:
        return Ov002_GetSlotCardId(player, slot) == HARPIE_LADY_SISTERS;
    case BURST_RETURN:
        if (Card_IsElementalHero(Ov002_GetSlotCardId(player, slot)) && Ov002_GetSlotCardId(player,
                slot) != ELEMENTAL_HERO_BURSTINATRIX) {
            return 1;
        }
        return 0;
    }
    return 0;
}
