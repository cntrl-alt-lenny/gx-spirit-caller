#include "../game/ov002_turn.h"
#include "game/card_ids.h"

enum { SPECIAL_SUMMON_MASK = 4 };
enum { GRADIUS = 0x1414, TOON_DARK_MAGICIAN_GIRL = 0x154a, GRAVITY_AXE_GRARL = 0x165e };

extern int Card_IsMonster(int id);
extern s32 Ov002_FindInDeck(s32 side, s32 copy);
extern s32 Ov002_FindInHand(int player, u32 copy);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpCards(int cardId);
extern int Ov002_CountFaceUpSlotMatches(int player, int cardId);
extern int Ov002_HasFaceUpToonWorld(int arg);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_PassesCardBanAndLifePointChecks(int player, int cardId);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_HasMothSummonTribute(int summoner, int cardId);
extern int Ov002_HasSpecialSummonTribute(int summoner, int cardId);
extern int Ov002_HasRequiredSpecialSummonTributes(int summoner, int cardId);
extern int Ov002_HasTributesForCard6757(int player, int cardId);
extern int Ov002_HasSpellTrapSummonMaterials(int player, int id);
extern int Ov002_HasRequiredSummonMonster(int player, int cardId);
extern int Ov002_CanSummonElementalHeroNeoBubbleman(int player, int cardId);
extern int Ov002_CanSummonGateGuardian(int player);
extern int Ov002_CanSummonValkyrionTheMagnaWarrior(int player);
extern int Ov002_HasTributesForCard5097(int player);
extern int Ov002_HasPairedSummonMaterials(int player, int cardId);
extern int Ov002_CanSummonLavaGolem(int player);
extern int Ov002_HasLowLevelOpposingTribute(int player);
extern int Ov002_HasExtraDeckSummonMaterials(int player, int cardId);
extern int Ov002_HasSummonRemovalMaterials(int player, int card);
extern int Ov002_HasLightAndDarkSummonMaterials(int player, int card);
extern int Ov002_HasFreeOrTributableMonsterZone(int player, int useGeneralTributeCheck);

int Ov002_GetSpecialSummonMask(int player, int copy) {
    int card = DUEL.records[copy].id;
    int actions = 0;
    if (card == 0) {
        return actions;
    }
    if (Card_IsMonster(card) == 0) {
        return actions;
    }
    if (Ov002_IsCardProhibited(card, -1) != 0) {
        if (player == DUEL_INFO.localPlayer) {
            DUEL.actionBlockReason = 0x10;
        }
        return 0;
    }
    if (Ov002_CanSpecialSummon(player) == 0) {
        if (player == DUEL_INFO.localPlayer) {
            DUEL.actionBlockReason = 0x11;
        }
        return 0;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(player, card) == 0) {
        return actions;
    }
    switch (card) {
    case METALZOA:
    case RED_EYES_BLACK_METAL_DRAGON:
    case XY_DRAGON_CANNON:
    case XYZ_DRAGON_CANNON:
    case XZ_TANK_CANNON:
    case YZ_TANK_DRAGON:
    case 0x1953:
    case 0x1954:
    case 0x1a6d:
    case ELEMENTAL_HERO_AQUA_NEOS:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        if (DUEL.phase != MAIN_PHASE_1 && DUEL.phase != MAIN_PHASE_2) {
            return 0;
        }
        if (DUEL.turnPlayer != player) {
            return 0;
        }
        break;
    case 0x196b:
    case 0x196c:
    case 0x196d:
    case 0x196e:
        if (Ov002_FindInHand(player, copy) < 0) {
            if (DUEL.phase != MAIN_PHASE_1 && DUEL.phase != MAIN_PHASE_2) {
                return 0;
            }
            if (DUEL.turnPlayer != player) {
                return 0;
            }
            break;
        }
    default:
        if (Ov002_PassesCardBanAndLifePointChecks(player, card) == 0) {
            if (player == DUEL_INFO.localPlayer) {
                DUEL.actionBlockReason = 0x17;
            }
            return 0;
        }
        break;
    }
    switch (card) {
    case GILASAURUS:
        if (Ov002_CountFreeMonsterZones(player)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case THE_FIEND_MEGACYBER:
        if (Ov002_CountFreeMonsterZones(player) &&
                Ov002_CountMonsters(player) + 1 < Ov002_CountMonsters(1 - player)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case 0x164c:
        if (Ov002_CountFreeMonsterZones(player) && DUEL.players[player & 1].handCount <= 1 &&
                Ov002_CountFaceUpCardsOf(player, GRAVITY_AXE_GRARL)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case 0x17c7:
    case 0x17c8:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CountFaceUpCards(0x17bf) &&
                DUEL.players[player & 1].lifePoints >
                        Ov002_CountActiveCards(CHAIN_ENERGY) * 500 + 500) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case THE_TRICKY:
        if (Ov002_CountFreeMonsterZones(player) && DUEL.players[player & 1].handCount > 1) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case CYBER_DRAGON:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CountMonsters(player) == 0 &&
                Ov002_CountMonsters(1 - player) != 0) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case ELEMENTAL_HERO_BUBBLEMAN:
        if (Ov002_CountFreeMonsterZones(player) && DUEL.players[player & 1].handCount == 1) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case 0x196b:
    case 0x196c:
    case 0x196d:
    case 0x196e:
        if (Ov002_HasPairedSummonMaterials(player, card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case 0x19aa:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CountFaceUpSlotMatches(player, card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case 0x1a92:
        if (Ov002_HasLowLevelOpposingTribute(player)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case LARVAE_MOTH:
    case GREAT_MOTH:
    case PERFECTLY_ULTIMATE_GREAT_MOTH:
        if (Ov002_HasMothSummonTribute(player, card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case METALZOA:
    case RED_EYES_BLACK_METAL_DRAGON:
        if (Ov002_FindInDeck(player, copy) >= 0 && Ov002_HasSpecialSummonTribute(player, card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case GATE_GUARDIAN:
        if (Ov002_CanSummonGateGuardian(player)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case VALKYRION_THE_MAGNA_WARRIOR:
        if (Ov002_CanSummonValkyrionTheMagnaWarrior(player)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case DARK_NECROFEAR:
    case 0x1483:
    case 0x1484:
    case 0x1485:
    case 0x1486:
    case 0x1487:
    case INFERNO:
    case 0x16c6:
    case GIGANTES:
    case 0x16c8:
    case 0x18b4:
    case 0x19ca:
        if (Ov002_HasSummonRemovalMaterials(player, (u16)card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case CHAOS_SORCERER:
    case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
    case CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END:
        if (Ov002_HasLightAndDarkSummonMaterials(player, card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case 0x13e9:
        if (Ov002_HasTributesForCard5097(player)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case GRADIUS_OPTION:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CountFaceUpCardsOf(player, GRADIUS)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case LAVA_GOLEM:
        if (Ov002_CanSummonLavaGolem(player)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case URIA_LORD_OF_SEARING_FLAMES:
    case HAMON_LORD_OF_STRIKING_THUNDER:
    case 0x19c8:
        if (Ov002_HasSpellTrapSummonMaterials(player, card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case ELEMENTAL_HERO_NEO_BUBBLEMAN:
        if (Ov002_CanSummonElementalHeroNeoBubbleman(player, card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case 0x1758:
    case 0x176c:
    case BLUE_EYES_SHINING_DRAGON:
    case RED_EYES_DARKNESS_DRAGON:
    case 0x18b9:
    case 0x18e8:
    case 0x1982:
    case ARMED_DRAGON_LV10:
    case 0x19f0:
    case HELIOS_DUO_MEGISTUS:
    case HELIOS_TRIS_MEGISTUS:
        if (Ov002_HasSpecialSummonTribute(player, card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case 0x17c6:
    case RAVIEL_LORD_OF_PHANTASMS:
        if (Ov002_HasRequiredSpecialSummonTributes(player, card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case 0x1a65:
        if (Ov002_HasTributesForCard6757(player, card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case VAMPIRE_GENESIS:
        if (Ov002_HasRequiredSummonMonster(player, card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case XY_DRAGON_CANNON:
    case XYZ_DRAGON_CANNON:
    case XZ_TANK_CANNON:
    case YZ_TANK_DRAGON:
    case 0x1953:
    case 0x1954:
    case 0x1a6d:
    case ELEMENTAL_HERO_AQUA_NEOS:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        if (Ov002_HasExtraDeckSummonMaterials(player, card)) {
            actions |= SPECIAL_SUMMON_MASK;
        }
        break;
    case MANGA_RYU_RAN:
    case TOON_MERMAID:
    case TOON_SUMMONED_SKULL:
    case BLUE_EYES_TOON_DRAGON:
    case TOON_DARK_MAGICIAN_GIRL:
        if (Ov002_HasFaceUpToonWorld(player) == 0) {
            return 0;
        }
        switch (Ov002_GetHandCardLevel(player, copy)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            if (Ov002_CountFreeMonsterZones(player) == 0) {
                if (player == DUEL_INFO.localPlayer) {
                    DUEL.actionBlockReason = 0xb;
                }
            } else {
                actions |= SPECIAL_SUMMON_MASK;
            }
            break;
        case 5:
        case 6:
            if (Ov002_CountTributableMonstersExcept(player, -1) < 1) {
                if (player == DUEL_INFO.localPlayer) {
                    DUEL.actionBlockReason = 0;
                }
            } else if (Ov002_HasFreeOrTributableMonsterZone(player, 1) == 0) {
                if (player == DUEL_INFO.localPlayer) {
                    DUEL.actionBlockReason = 0xb;
                }
            } else {
                actions |= SPECIAL_SUMMON_MASK;
            }
            break;
        default:
            if (Ov002_CountTributableMonstersExcept(player, -1) < 2) {
                if (player == DUEL_INFO.localPlayer) {
                    DUEL.actionBlockReason = 0;
                }
            } else if (Ov002_HasFreeOrTributableMonsterZone(player, 1) == 0) {
                if (player == DUEL_INFO.localPlayer) {
                    DUEL.actionBlockReason = 0xb;
                }
            } else {
                actions |= SPECIAL_SUMMON_MASK;
            }
            break;
        }
        break;
    }
    return actions;
}
