#include "../game/ov002_field.h"
#include "game/ov002_effect_cards.h"

enum { TYPE_DRAGON = 1 };

extern int Card_CanSpecialSummonByEffect(int a);
extern int Card_IsSpecialSummonOnly(int card);
extern int Card_IsToon(int id);
extern int Ov002_HasFaceUpToonWorld(int arg);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountTributableMonstersOfType(int tributingPlayer, int type);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

/* A card that can only be Special Summoned must carry the mark in its card word. */
int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex) {
    Ov002CardWord *grave = DUEL.players[gravePlayer & 1].grave;
    int id = grave[graveIndex].id;

    if (Card_CanSpecialSummonByEffect(id) == 0) {
        return 0;
    }
    if (Card_IsSpecialSummonOnly(id) != 0) {
        if (grave[graveIndex].marked == 0) {
            return 0;
        }
        if (Card_IsToon(id) != 0) {
            if (Ov002_HasFaceUpToonWorld(player) == 0) {
                return 0;
            }
        }
        switch (id) {
        case GRADIUS_OPTION:
            if (Ov002_CountFaceUpCardsOf(player, GRADIUS) == 0) {
                return 0;
            }
            break;
        case LAVA_GOLEM:
            if ((SLOT(player, PLAYER_EFFECTS).flags >> PLAYER_SUMMON_USED_BIT) & 1) {
                return 0;
            }
            if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, ULTIMATE_OFFERING) != 0) {
                return 0;
            }
            break;
        }
    } else {
        if (Ov002_CanSpecialSummonCard(player, id) == 0) {
            return 0;
        }
    }
    switch (id) {
    case 0x14b5:
    case HELPOEMER:
    case XY_DRAGON_CANNON:
    case XYZ_DRAGON_CANNON:
    case XZ_TANK_CANNON:
    case YZ_TANK_DRAGON:
    case 0x17c7:
    case 0x17c8:
    case 0x1820:
        return 0;
    case TYRANT_DRAGON:
        if (Ov002_CountTributableMonstersOfType(player, TYPE_DRAGON) == 0) {
            return 0;
        }
        break;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(player, id) == 0) {
        return 0;
    }
    return 1;
}
