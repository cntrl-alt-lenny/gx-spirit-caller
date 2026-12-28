#include "../game/ov002_ai.h"
#include "../game/ov002_list.h"
#include "game/ov002_ai_cards.h"

extern unsigned int Card_GetIcon(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Card_GetDeckLimit(int id);
extern int Card_IsMonster(int id);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountMonstersByPosition(u32 side, u32 id);
extern int Ov002_CountInGraveByType(int player, int type);
extern int Ov002_HasAttackOption(int player, int slot, int mode);
extern int Ov002_CountUnusedInGraveWithoutPlayerEffect(int player, int cardId);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountInHandAtOrAboveLevel(int player, int level);
extern void Ov002_AiEstimateCardStats(int player, int slot, int *stats);
extern int Ov002_AiIsListCardSelected(int index);
extern int Ov002_AiFindUnselectedCardById(int cardId);
extern int Ov002_AiFindMissingPriorityOrLimitedCard(int player);
extern int Ov002_AiFindMissingCardWithLimitBelowTwo(int player);
extern int Ov002_AiPickElementalHeroPartner(int player);
extern int Ov002_AiPickRandomListCardExceptId(u32 excludedId);
extern int Ov002_AiFindUnselectedCardByOwnerAndId(u32 owner, u32 cardId);
extern int Ov002_AiShouldAvoidListCard(int effectId, int index);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);
extern int Ov002_AiHasCardInDeckHandGraveOrField(int player, int cardId);
extern int Ov002_AiHasCardInHandOrField(int player, int cardId);
/* The callers pass a third argument, which this function does not read. */
int Ov002_AiPickListIndex(int player, int effectId, int unused) {
    int count = (int)CARD_LIST.count;
    Ov002CardWord *scan;
    int k, remaining;
    int result, i, value, bestScore, bestIndex, statOrId, opposingDefence, found;
    int cardId;
    Ov002CardWord *candidate;
    int stats[AI_STAT_WORDS];

    if (count == 0) {
        return -1;
    }
    if (Ov002_AiHasCardInDeckHandGraveOrField(player, EXODIA_THE_FORBIDDEN_ONE)) {
        if (Ov002_AiHasCardInDeckHandGraveOrField(player, EXODIA_NECROSS) &&
                (effectId == LAST_WILL || effectId == MYSTIC_TOMATO)) {
            if ((result = Ov002_AiFindUnselectedCardById(RIGHT_LEG_OF_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardById(LEFT_LEG_OF_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardById(RIGHT_ARM_OF_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardById(LEFT_ARM_OF_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardById(EXODIA_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
        }
        switch (effectId) {
        case SANGAN:
        case WITCH_OF_THE_BLACK_FOREST:
        case BACKUP_SOLDIER:
        case 0x1796:
            if ((result = Ov002_AiFindUnselectedCardById(RIGHT_LEG_OF_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardById(LEFT_LEG_OF_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardById(RIGHT_ARM_OF_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardById(LEFT_ARM_OF_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardById(EXODIA_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
            break;
        case PAINFUL_CHOICE:
            if ((result = Ov002_AiFindUnselectedCardById(LEFT_LEG_OF_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardById(RIGHT_ARM_OF_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardById(LEFT_ARM_OF_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
            return Ov002_AiPickRandomListCardExceptId(EXODIA_THE_FORBIDDEN_ONE);
        case MONSTER_REBORN:
        case 0x133b:
        case PREMATURE_BURIAL:
        case CALL_OF_THE_HAUNTED:
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, SANGAN)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                    WITCH_OF_THE_BLACK_FOREST)) >= 0) {
                return result;
            }
            break;
        case LAST_WILL:
        case MYSTIC_TOMATO:
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, SANGAN)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                    WITCH_OF_THE_BLACK_FOREST)) >= 0) {
                return result;
            }
            return Ov002_AiPickRandomListCardExceptId(EXODIA_THE_FORBIDDEN_ONE);
        }
    }
    switch (effectId) {
    case SANGAN: {
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                URIA_LORD_OF_SEARING_FLAMES)) >= 0) {
            return result;
        }
        break;
    }
    case MONSTER_REBORN:
    case PREMATURE_BURIAL:
    case CALL_OF_THE_HAUNTED: {
        if (DUEL.turnPlayer == player && DUEL.phase <= BATTLE_PHASE && Ov002_CountMonsters(1 -
                player) == 0) {
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                    THE_WINGED_DRAGON_OF_RA)) >= 0) {
                return result;
            }
        }
        break;
    }
    case THE_SHALLOW_GRAVE: {
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, NEEDLE_WORM)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, SANGAN)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                WITCH_OF_THE_BLACK_FOREST)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, CYBER_JAR)) >= 0) {
            return result;
        }
        break;
    }
    case GRAVEROBBER:
    case DISAPPEAR: {
        for (k = count - 1; k >= 0; k--) {
            if (Ov002_AiIsListCardSelected(k) == 0 && AI_STATE.choice == COPY(LIST_CARDS[k])) {
                return k;
            }
        }
    }
        /* Fall through to the ordinary search. */
    case MASK_OF_DARKNESS:
    case MAGICIAN_OF_FAITH:
    case EXCAVATION_OF_MAGE_STONES: {
        for (k = 0; k < count; k++) {
            if (Ov002_AiIsListCardSelected(k) == 0) {
                if (Ov002_AiIsPriorityCard(LIST_CARDS[k].id, 0)) {
                    return k;
                }
                statOrId = LIST_CARDS[k].id;
                if (Card_GetDeckLimit(statOrId) < 3) {
                    return k;
                }
            }
        }
        break;
    }
    case DARK_NECROFEAR:
    case 0x1483:
    case 0x1484:
    case 0x1485:
    case 0x1486:
    case 0x1487:
    case SKULL_LAIR: {
        int i;
        int value;
        int bestScore;
        int bestIndex;
        bestScore = -1;
        bestIndex = -1;
        for (i = 0; i < count; i++) {
            if (Ov002_AiIsListCardSelected(i) == 0) {
                cardId = LIST_CARDS[i].id;
                statOrId = Card_GetAttack(cardId);
                if (statOrId > Card_GetDefence(cardId)) {
                    value = Card_GetAttack(cardId);
                } else {
                    value = Card_GetDefence(cardId);
                }
                if (bestScore < 0 || value < bestScore) {
                    bestScore = value;
                    bestIndex = i;
                }
            }
        }
        return bestIndex;
    }
    case SOUL_RELEASE: {
        if (Ov002_AiHasCardInDeckHandGraveOrField(player, 0x16ca) ||
                Ov002_AiHasCardInDeckHandGraveOrField(player, GOLDEN_HOMUNCULUS) ||
                Ov002_AiHasCardInDeckHandGraveOrField(player, DIMENSION_FUSION) ||
                Ov002_AiHasCardInDeckHandGraveOrField(player,
                RETURN_FROM_THE_DIFFERENT_DIMENSION)) {
            for (k = 0; k < count; k++) {
                if (Ov002_AiIsListCardSelected(k) == 0 && player == LIST_CARDS[k].player &&
                        Card_IsMonster(LIST_CARDS[k].id)) {
                    return k;
                }
            }
        }
        for (k = 0; k < count; k++) {
            if (Ov002_AiIsListCardSelected(k) == 0 && 1 - player != LIST_CARDS[k].player) {
                break;
            }
        }
        count = k;
        if (k == 0) {
            return -1;
        }
        break;
    }
    case 0x133b: {
        if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) == 0) {
            for (k = 0; k < count; k++) {
                if (Ov002_AiIsListCardSelected(k) == 0 && effectId == LIST_CARDS[k].id) {
                    return k;
                }
            }
        }
        break;
    }
    case ELEGANT_EGOTIST: {
        if ((result = Ov002_AiFindUnselectedCardById(HARPIE_LADY_SISTERS)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(CYBER_HARPIE_LADY)) >= 0) {
            return result;
        }
        break;
    }
    case PAINFUL_CHOICE:
    case CHOSEN_ONE: {
        int i;
        do {
            i = Ov002_Random(count);
        } while (Ov002_AiIsListCardSelected(i));
        return i;
    }
    case MANJU_OF_THE_TEN_THOUSAND_HANDS: {
        int found;
        found = 0;
        k = 0;
        if (k < DUEL.players[player & 1].handCount) {
            do {
                if (Card_GetIcon(DUEL.players[player & 1].hand[k].id) == 6) {
                    found = 1;
                    break;
                }
            } while (++k < DUEL.players[player & 1].handCount);
        }
        if (!found) {
            for (k = 0; k < count; k++) {
                if (Card_GetIcon(LIST_CARDS[k].id) == 6) {
                    return k;
                }
            }
        }
        break;
    }
    case CYBER_STEIN: {
        if (Ov002_AiHasCardInHandOrField(player, LIMITER_REMOVAL)) {
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, CYBER_TWIN_DRAGON)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, CYBER_END_DRAGON)) >= 0) {
                return result;
            }
        } else if (Ov002_CountMonsters(1 - player)) {
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, CYBER_TWIN_DRAGON)) >= 0) {
                return result;
            }
        } else if (Ov002_CountMonstersByPosition(1 - player, 1)) {
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, CYBER_END_DRAGON)) >= 0) {
                return result;
            }
        }
        break;
    }
    case A_CAT_OF_ILL_OMEN: {
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, DESTINY_BOARD)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                EXCHANGE_OF_THE_SPIRIT)) >= 0) {
            return result;
        }
        break;
    }
    case 0x1445:
    case DIFFERENT_DIMENSION_CAPSULE: {
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, OBELISK_THE_TORMENTOR)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, SLIFER_THE_SKY_DRAGON)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                THE_WINGED_DRAGON_OF_RA)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, FINAL_COUNTDOWN)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindMissingPriorityOrLimitedCard(player)) >= 0) {
            return result;
        }
        break;
    }
    case TOON_TABLE_OF_CONTENTS: {
        if (Ov002_AiHasCardInDeckHandGraveOrField(player, TOON_WORLD)) {
            if (Ov002_AiHasCardInHandOrField(player, TOON_WORLD) == 0) {
                if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, TOON_WORLD)) >= 0) {
                    return result;
                }
            }
        } else {
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                    TOON_TABLE_OF_CONTENTS)) >= 0) {
                return result;
            }
        }
        break;
    }
    case FOOLISH_BURIAL: {
        if ((result = Ov002_AiFindUnselectedCardById(RIGHT_LEG_OF_THE_FORBIDDEN_ONE)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(LEFT_LEG_OF_THE_FORBIDDEN_ONE)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(RIGHT_ARM_OF_THE_FORBIDDEN_ONE)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(LEFT_ARM_OF_THE_FORBIDDEN_ONE)) >= 0) {
            return result;
        }
        if (Ov002_AiHasCardInDeckHandGraveOrField(player, EXODIA_NECROSS)) {
            if ((result = Ov002_AiFindUnselectedCardById(EXODIA_THE_FORBIDDEN_ONE)) >= 0) {
                return result;
            }
        }
        if ((result = Ov002_AiFindUnselectedCardById(TREEBORN_FROG)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(MANTICORE_OF_DARKNESS)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_NECROSHADE)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_NEOS)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(DESTINY_HERO_DASHER)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(DANDYLION)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(SKULL_SERVANT)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(KING_OF_THE_SKULL_SERVANTS)) >= 0) {
            return result;
        }
        break;
    }
    case BATTERY_CHARGER: {
        if (Ov002_CountActiveCardsOf(player, DNA_SURGERY, -1) == 0) {
            if ((result = Ov002_AiFindUnselectedCardById(0x18c3)) >= 0) {
                return result;
            }
        }
        break;
    }
    case APPRENTICE_MAGICIAN: {
        if (Ov002_CountInGraveByType(player, CARD_TYPE_SPELL)) {
            if ((result = Ov002_AiFindUnselectedCardById(MAGICIAN_OF_FAITH)) >= 0) {
                return result;
            }
        }
        break;
    }
    case FUSION_RECOVERY: {
        if (Ov002_AiHasCardInHandOrField(player, KING_OF_THE_SWAMP) == 0) {
            if ((result = Ov002_AiFindUnselectedCardById(KING_OF_THE_SWAMP)) >= 0) {
                return result;
            }
        }
        break;
    }
    case ROCK_BOMBARDMENT: {
        if ((result = Ov002_AiFindUnselectedCardById(GUARDIAN_SPHINX)) >= 0) {
            return result;
        }
        break;
    }
    case GIANT_RAT:
    case UFO_TURTLE:
    case SHINING_ANGEL:
    case MOTHER_GRIZZLY:
    case FLYING_KAMAKIRI_1:
    case MYSTIC_TOMATO:
    case PYRAMID_TURTLE:
    case 0x17e5:
    case MASKED_DRAGON:
    case UFOROID:
    case 0x1939: {
        if (DUEL.turnPlayer != player) {
            found = 0;
            for (k = 0; k < MONSTER_SLOTS; k++) {
                if (Ov002_HasAttackOption(1 - player, k, 1)) {
                    found++;
                }
            }
            if (found == 0) {
                if (Ov002_CountInHand(player, RED_EYES_B_DRAGON)) {
                    if ((result = Ov002_AiFindUnselectedCardById(RED_EYES_B_CHICK)) >= 0) {
                        return result;
                    }
                }
                if ((result = Ov002_AiFindUnselectedCardById(ARMED_DRAGON_LV3)) >= 0) {
                    return result;
                }
                if ((result = Ov002_AiFindUnselectedCardById(SATELLITE_CANNON)) >= 0) {
                    return result;
                }
                if ((result = Ov002_AiFindUnselectedCardById(0x1439)) >= 0) {
                    return result;
                }
                if (Ov002_AiHasCardInHandOrField(player, PROTO_CYBER_DRAGON) &&
                        Ov002_AiHasCardInHandOrField(player, THE_LIGHT_HEX_SEALED_FUSION) == 0) {
                    if ((result =
                            Ov002_AiFindUnselectedCardById(THE_LIGHT_HEX_SEALED_FUSION)) >= 0) {
                        return result;
                    }
                }
                if ((result = Ov002_AiFindUnselectedCardById(PROTO_CYBER_DRAGON)) >= 0) {
                    return result;
                }
                if (Ov002_CountInHandAtOrAboveLevel(player, 7)) {
                    if ((result = Ov002_AiFindUnselectedCardById(0x17e8)) >= 0) {
                        return result;
                    }
                    if ((result = Ov002_AiFindUnselectedCardById(0x1873)) >= 0) {
                        return result;
                    }
                    if ((result = Ov002_AiFindUnselectedCardById(0x1874)) >= 0) {
                        return result;
                    }
                }
            }
        }
        break;
    }
    case MAGICAL_HATS:
    case DE_SPELL_GERM_WEAPON:
    case VAMPIRE_LORD:
    case DARK_SCORPION_BURGLARS:
    case ARSENAL_ROBBER:
    case 0x1746: {
        k = 0;
        if (k < count) {
            candidate = LIST_CARDS;
            do {
                if (Ov002_AiIsListCardSelected(k) == 0) {
                    cardId = candidate->id;
                    if (Card_GetDeckLimit(cardId) >= 3 && Ov002_AiIsPriorityCard(cardId, 0) == 0) {
                        return k;
                    }
                }
                candidate++;
            } while (++k < count);
        }
        break;
    }
    case SEALED_GOLD_COFFER: {
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, SEALED_GOLD_COFFER) == 0) {
            if ((result = Ov002_AiFindUnselectedCardById(FUTURE_FUSION)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardById(OVERLOAD_FUSION)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                    RAVIEL_LORD_OF_PHANTASMS)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                    HAMON_LORD_OF_STRIKING_THUNDER)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player,
                    URIA_LORD_OF_SEARING_FLAMES)) >= 0) {
                return result;
            }
        }
        if ((result = Ov002_AiFindMissingCardWithLimitBelowTwo(player)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindMissingPriorityOrLimitedCard(player)) >= 0) {
            return result;
        }
        break;
    }
    case REINFORCEMENT_OF_THE_ARMY:
    case THE_WARRIOR_RETURNING_ALIVE:
    case MONSTER_REINCARNATION:
    case WROUGHTWEILER:
    case E_EMERGENCY_CALL:
    case ELEMENTAL_HERO_AIRMAN: {
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, CYBER_DRAGON)) >= 0) {
            return result;
        }
        if (DUEL.players[player & 1].handCount +
                Ov002_CountFieldCardsIncludingBattle(player) <= 1u) {
            if ((result = Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_BUBBLEMAN)) >= 0) {
                return result;
            }
        }
        if (Ov002_CountUnusedInGraveWithoutPlayerEffect(player, ELEMENTAL_HERO_NECROSHADE)) {
            if ((result = Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_BLADEDGE)) >= 0) {
                return result;
            }
            if ((result = Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_NEOS)) >= 0) {
                return result;
            }
        }
        if (Ov002_AiHasCardInHandOrField(player, POLYMERIZATION) == 0) {
            if ((result = Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_AIRMAN)) >= 0) {
                return result;
            }
        }
        if ((result = Ov002_AiPickElementalHeroPartner(player)) >= 0) {
            return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(ELEMENTAL_HERO_AIRMAN)) >= 0) {
            return result;
        }
        break;
    }
    case FUTURE_FUSION:
    case OVERLOAD_FUSION: {
        if (Ov002_CountInGraveByType(player, 1)) {
            if ((result = Ov002_AiFindUnselectedCardById(CYBERDARK_DRAGON)) >= 0) {
                return result;
            }
        }
        if ((result = Ov002_AiFindUnselectedCardById(CHIMERATECH_OVERDRAGON)) >= 0) {
            return result;
        }
        break;
    }
    }
    found = 0;
    i = 0;
    if (i < count) {
        scan = LIST_CARDS;
        do {
            if (Ov002_AiIsListCardSelected(i) == 0 && Card_IsMonster(scan->id)) {
                found = 1;
                break;
            }
            scan++;
        } while (++i < count);
    }
    if (!found) {
        if ((result = Ov002_AiFindMissingPriorityOrLimitedCard(player)) >= 0) {
            return result;
        }
    } else {
        /* First compare each candidate with the opposing field. */
        opposingDefence = 0;
        bestIndex = -1;
        bestScore = 0;
        found = 0;
        if (effectId == PREMATURE_BURIAL || effectId == CALL_OF_THE_HAUNTED ||
                effectId == AUTONOMOUS_ACTION_UNIT) {
            found = 1;
        }
        if (!found) {
            statOrId = 0;
            for (i = 0; i < MONSTER_SLOTS; i++) {
                Ov002_AiEstimateCardStats(1 - player, i, stats);
                if (statOrId < stats[AI_STAT_ATTACK]) {
                    statOrId = stats[AI_STAT_ATTACK];
                }
                if (opposingDefence < stats[AI_STAT_DEFENCE]) {
                    opposingDefence = stats[AI_STAT_DEFENCE];
                }
            }
            i = 0;
            if (i < count) {
                candidate = LIST_CARDS;
                do {
                    if (Ov002_AiIsListCardSelected(i) == 0 && Ov002_AiShouldAvoidListCard(effectId,
                            i) == 0) {
                        cardId = candidate->id;
                        value = Card_GetAttack(cardId);
                        if (value > Card_GetDefence(cardId)) {
                            value = Card_GetAttack(cardId);
                        } else {
                            value = Card_GetDefence(cardId);
                        }
                        if (bestScore < value) {
                            if (statOrId <= Card_GetAttack(cardId) ||
                                    opposingDefence < Card_GetAttack(cardId) ||
                                    statOrId <= Card_GetDefence(cardId)) {
                                bestScore = value;
                                bestIndex = i;
                            }
                        }
                    }
                    candidate++;
                } while (++i < count);
            }
            if (bestIndex > -1) {
                return bestIndex;
            }
        }
        /* The compiler needs these locals reused in reverse order here.
         * bestScore now holds the index, bestIndex the ATK score with a small pile bonus. */
        bestScore = -1;
        bestIndex = 0;
        for (i = 0; i < count; i++) {
            if (Ov002_AiIsListCardSelected(i) == 0 && Ov002_AiShouldAvoidListCard(effectId,
                    i) == 0) {
                value = Card_GetAttack(LIST_CARDS[i].id) * 4;
                switch (CARD_LIST.areaAndOrder[i]) {
                case DECK:
                    value += 2;
                    break;
                case GRAVE:
                    value++;
                    break;
                }
                if (bestIndex < value) {
                    bestIndex = value;
                    bestScore = i;
                }
            }
        }
        if (bestScore > -1) {
            return bestScore;
        }
    }
    /* Pick uniformly from the remaining eligible slots. */
    remaining = 0;
    for (i = 0; i < count; i++) {
        if (Ov002_AiIsListCardSelected(i) == 0) {
            remaining++;
        }
    }
    if (remaining == 0) {
        return -1;
    }
    value = Ov002_Random(remaining);
    for (i = 0; i < count; i++) {
        if (Ov002_AiIsListCardSelected(i) == 0) {
            if (value-- == 0) {
                break;
            }
        }
    }
    return i;
}
