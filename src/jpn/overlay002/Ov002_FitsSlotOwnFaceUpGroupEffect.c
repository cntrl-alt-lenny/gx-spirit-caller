#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

/* Inferred from the cards that ask for them. */
#define TYPE_DRAGON 1
#define TYPE_MACHINE 7
#define TYPE_BEAST 11
#define ATTRIBUTE_WATER 3

extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_IsNormalMonsterInSlot(int player, int slot);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
extern int Card_IsToken(int id);
extern int Card_IsDestinyHero(int id);

/* A face-up monster of the effect's player that belongs to the group the card asks for. */
int Ov002_FitsSlotOwnFaceUpGroupEffect(Ov002Effect *effect, int player, int slot) {
    if (player != effect->player) {
        return 0;
    }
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
    case GRACEFUL_DICE:
    case PYRAMID_ENERGY:
    case D_TRIBE:
        return 1;
    case LIMITER_REMOVAL:
        return Ov002_GetSlotType(player, slot) == TYPE_MACHINE;
    case A_WINGBEAT_OF_GIANT_DRAGON:
        if (Ov002_GetSlotType(player, slot) == TYPE_DRAGON &&
                Ov002_GetSlotLevel(player, slot) >= 5) {
            return 1;
        }
        return 0;
    case 0x143f:
    case DARK_SCORPION_COMBINATION:
        switch (Ov002_GetSlotCardId(player, slot)) {
        case DON_ZALOOG:
        case CLIFF_THE_TRAP_REMOVER:
        case DARK_SCORPION_CHICK_THE_YELLOW:
        case DARK_SCORPION_GORG_THE_STRONG:
        case DARK_SCORPION_MEANAE_THE_THORN:
            return 1;
        }
        break;
    case THOUSAND_ENERGY:
        if (Ov002_IsNormalMonsterInSlot(player, slot) != 0 &&
                Card_IsToken(SLOT(player, slot).card.id) == 0 &&
                Ov002_GetSlotLevel(player, slot) == 2) {
            return 1;
        }
        return 0;
    case TRIANGLE_POWER:
        if (Ov002_IsNormalMonsterInSlot(player, slot) != 0 &&
                Card_IsToken(SLOT(player, slot).card.id) == 0 &&
                Ov002_GetSlotLevel(player, slot) == 1) {
            return 1;
        }
        return 0;
    case BIG_WAVE_SMALL_WAVE:
        return Ov002_SlotHasAttribute(player, slot, ATTRIBUTE_WATER);
    case THE_BIG_MARCH_OF_ANIMALS:
        return Ov002_GetSlotType(player, slot) == TYPE_BEAST;
    case 0x18cd:
        switch (Ov002_GetSlotCardId(player, slot)) {
        case 0x185a:
        case 0x18b8:
        case 0x18b9:
            return 1;
        }
        break;
    case 0x18d6:
        return Ov002_GetSlotCardId(player, slot) == 0x18b7;
    case 0x1a60:
        return Card_IsDestinyHero(Ov002_GetSlotCardId(player, slot));
    }
    return 0;
}
