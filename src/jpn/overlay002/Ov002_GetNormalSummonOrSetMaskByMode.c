#include "../game/ov002_turn.h"
#include "game/card_ids.h"

enum { NORMAL_SUMMON_MASK = 0x10, SET_MONSTER_MASK = 0x40 };
enum { ANCIENT_GEAR_FACTORY = 0x19ad };

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Card_IsMonster(int id);
extern int Card_IsArchfiend(int id);
extern int Card_IsElementalHero(int id);
extern int Card_IsAncientGear(int id);
extern int Card_CanBeNormalSummoned(int arg);
extern int Card_GetCardNeededForSummon(int cardId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountEnabledCardsWithCounter(int player, int cardId, int counter);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CountTributesForSummon(int player, int cardId, int checkNeededCard);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_PassesCardBanAndLifePointChecks(int player, int cardId);
extern int Ov002_CanSetMonster(int player);
extern int Ov002_IsNormalSummonAllowed(int player);
extern int Ov002_HasThreeSameTypeTributes(int player, int card);
extern int Ov002_HasAlternativeSummonTribute(int summoner, int cardId);
extern int Ov002_CanUseElementalHeroNecroshade(int player, int copy);
extern int Ov002_CanUseAncientGearCastle(int player, int copy);
extern int Ov002_CanUseBigEvolutionPill(int player, int copy);
extern int Ov002_HasFreeOrTributableMonsterZone(int player, int useGeneralTributeCheck);

int Ov002_GetNormalSummonOrSetMaskByMode(int player, int copy, int mode, int option) {
    int id = DUEL.records[copy].id;
    int actions = 0;
    int summonMask = NORMAL_SUMMON_MASK;
    int setMask = SET_MONSTER_MASK;
    if (!id) {
        return 0;
    }
    if (!Card_IsMonster(id)) {
        return 0;
    }
    if (Ov002_IsCardProhibited(id, -1)) {
        if (player == DUEL_INFO.localPlayer) {
            DUEL.actionBlockReason = 0x10;
        }
        return 0;
    }
    if (!Ov002_PassesCardBanAndLifePointChecks(player, id)) {
        if (player == DUEL_INFO.localPlayer) {
            DUEL.actionBlockReason = 0x17;
        }
        return 0;
    }
    if (!Card_CanBeNormalSummoned(id)) {
        return 0;
    }
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION)) {
        summonMask = NORMAL_SUMMON_MASK | SET_MONSTER_MASK;
        setMask = 0;
    }
    if (!Ov002_IsNormalSummonAllowed(player)) {
        summonMask = 0;
        if (player == DUEL_INFO.localPlayer) {
            DUEL.actionBlockReason = 0x11;
        }
    }
    if (Ov002_CountEnabledCardsWithCounter(1 - player, 0x197d, Card_GetAttribute(id))) {
        summonMask = 0;
        if (player == DUEL_INFO.localPlayer) {
            DUEL.actionBlockReason = 0x11;
        }
    }
    if (!Ov002_CanSetMonster(player)) {
        setMask = 0;
    }
    switch (id) {
    case OBELISK_THE_TORMENTOR:
    case SLIFER_THE_SKY_DRAGON:
    case THE_WINGED_DRAGON_OF_RA:
    case DARK_DREADROUTE:
        if (option) {
            return 0;
        }
        if (!Ov002_HasFreeOrTributableMonsterZone(player, 0)) {
            if (player == DUEL_INFO.localPlayer) {
                DUEL.actionBlockReason = 0xb;
            }
            return 0;
        }
        if (Ov002_CountTributesForSummon(player, id, 1) >= 3) {
            actions |= summonMask;
            actions |= setMask;
        }
        if (!actions) {
            if (player == DUEL_INFO.localPlayer) {
                DUEL.actionBlockReason = 0;
            }
            return 0;
        }
        return actions;
    case VICTORY_DRAGON:
    case 0x1725:
    case 0x1729:
    case 0x1985:
    case 0x1986:
    case 0x1b2e:
    case 0x1b2f:
        if (Ov002_HasThreeSameTypeTributes(player, id)) {
            actions |= summonMask | setMask;
        }
        return actions;
    case SWIFT_GAIA_THE_FIERCE_KNIGHT:
        if (!option && DUEL.players[player & 1].handCount == 1) {
            if (Ov002_CountFreeMonsterZones(player) && mode) {
                actions |= summonMask;
            }
        }
        break;
    case 0x14db:
        if (Ov002_CountMonsters(player)) {
            summonMask = 0;
        }
        break;
    case 0x158b:
    case AMAZONESS_TIGER:
        if (Ov002_CountFaceUpCardsOf(player, id)) {
            summonMask = 0;
        }
        break;
    case 0x164a:
    case 0x164b:
    case 0x164c:
    case 0x164d:
    case 0x164e:
    case 0x164f:
        if (!Ov002_CountFaceUpCardsOf(player, Card_GetCardNeededForSummon(id))) {
            summonMask = 0;
        }
        break;
    case 0x1691:
        if (!Ov002_CountFaceUpMonstersWhere(player, Card_IsArchfiend)) {
            summonMask = 0;
        }
        break;
    case MYSTIC_SWORDSMAN_LV4:
    case MYSTIC_SWORDSMAN_LV6:
        summonMask = 0;
        break;
    case FUSILIER_DRAGON_THE_DUAL_MODE_BEAST:
        if (!option && Ov002_CountFreeMonsterZones(player) && mode) {
            actions |= summonMask | setMask;
        }
        break;
    case 0x1864:
        if (mode && !option) {
            if (!Ov002_HasFreeOrTributableMonsterZone(player, 0)) {
                if (player == DUEL_INFO.localPlayer) {
                    DUEL.actionBlockReason = 0xb;
                }
            } else {
                if (Ov002_CountTributesForSummon(player, id, 1) >= 1) {
                    actions |= summonMask;
                    actions |= setMask;
                }
                if (!actions && player == DUEL_INFO.localPlayer) {
                    DUEL.actionBlockReason = 0;
                }
            }
        }
        break;
    case 0x194c:
        if (DUEL.players[player & 1].handCount <= 1) {
            return 0;
        }
        if (!Ov002_HasFreeOrTributableMonsterZone(player, 0)) {
            if (player == DUEL_INFO.localPlayer) {
                DUEL.actionBlockReason = 0xb;
            }
            return 0;
        }
        if (Ov002_CountTributesForSummon(player, id, 1) >= 1) {
            actions |= summonMask | setMask;
        }
        return actions;
    case 0x1a20:
        if (!option && Ov002_CountFreeMonsterZones(player) && mode) {
            actions |= summonMask;
        }
        break;
    case 0x1a21:
        if (mode && !option) {
            if (!Ov002_HasFreeOrTributableMonsterZone(player, 0)) {
                if (player == DUEL_INFO.localPlayer) {
                    DUEL.actionBlockReason = 0xb;
                }
            } else {
                if (Ov002_CountTributesForSummon(player, id, 1) >= 1) {
                    actions |= summonMask;
                }
                if (!actions && player == DUEL_INFO.localPlayer) {
                    DUEL.actionBlockReason = 0;
                }
            }
        }
        break;
    case 0x1a96:
    case 0x1b2d:
        if (!option && mode && Ov002_HasAlternativeSummonTribute(player, id)) {
            actions |= summonMask;
        }
        break;
    }
    if (!option && mode) {
        if (Card_IsElementalHero(id) && Ov002_CanUseElementalHeroNecroshade(player, copy)) {
            actions |= summonMask;
        }
        if (Card_IsAncientGear(id) && Ov002_CanUseAncientGearCastle(player, copy)) {
            actions |= summonMask | setMask;
        }
        if (Card_GetType(id) == 9 && Ov002_CanUseBigEvolutionPill(player, copy)) {
            actions |= summonMask;
        }
        if (mode != 2 && Card_IsAncientGear(id) &&
                Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, ANCIENT_GEAR_FACTORY, copy) &&
                Ov002_CountFreeMonsterZones(player)) {
            actions |= summonMask;
        }
    }
    /* Mode 2 stops before the ordinary level and tribute checks. */
    if (mode == 2) {
        return actions;
    }
    switch (Ov002_GetHandCardLevel(player, copy)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        if (!option) {
            if (!Ov002_CountFreeMonsterZones(player)) {
                if (player == DUEL_INFO.localPlayer) {
                    DUEL.actionBlockReason = 0xb;
                }
            } else {
                actions |= summonMask | setMask;
            }
        }
        break;
    case 5:
    case 6:
        if (option == 1 && Ov002_CountFreeMonsterZones(player)) {
            actions |= summonMask;
            actions |= setMask;
        } else if (option) {
            break;
        }
        if (!Ov002_HasFreeOrTributableMonsterZone(player, 0)) {
            if (player == DUEL_INFO.localPlayer) {
                DUEL.actionBlockReason = 0xb;
            }
        } else {
            if (Ov002_CountTributesForSummon(player, id, 1) >= 1) {
                actions |= summonMask;
            }
            if (Ov002_CountTributesForSummon(player, id, 0) >= 1) {
                actions |= setMask;
            }
            if (!actions && player == DUEL_INFO.localPlayer) {
                DUEL.actionBlockReason = 0;
            }
        }
        break;
    default:
        if (option == 2 && Ov002_CountFreeMonsterZones(player)) {
            actions |= summonMask;
            actions |= setMask;
        } else if (option) {
            break;
        }
        if (!Ov002_HasFreeOrTributableMonsterZone(player, 0)) {
            if (player == DUEL_INFO.localPlayer) {
                DUEL.actionBlockReason = 0xb;
            }
        } else {
            if (Ov002_CountTributesForSummon(player, id, 1) >= 2) {
                actions |= summonMask;
            }
            if (Ov002_CountTributesForSummon(player, id, 0) >= 2) {
                actions |= setMask;
            }
            if (!actions && player == DUEL_INFO.localPlayer) {
                DUEL.actionBlockReason = 0;
            }
        }
        break;
    }
    return actions;
}
