#include "../game/ov002_battle.h"
#include "game/card_ids.h"

enum {
    STONE_STATUE_OF_THE_AZTECS = 0x1292,
    TORNADO_WALL = 0x13f7,
    FAIRY_METEOR_CRUSH = 0x1408,
    OBNOXIOUS_CELTIC_GUARD = 0x147c,
    CYCLON_LASER = 0x1496,
    HEART_OF_CLEAR_WATER = 0x150a,
    KISHIDO_SPIRIT = 0x15ec,
    BIG_BANG_SHOT = 0x1625,
    WICKED_BREAKING_FLAMBERGE_BAOU = 0x165f,
    ROD_OF_THE_MIND_S_EYE = 0x1663,
    DARK_SCORPION_COMBINATION = 0x16a3,
    THE_SANCTUARY_IN_THE_SKY = 0x175e,
    SPIRIT_BARRIER = 0x17fe,
    NINJITSU_ART_OF_DECOY = 0x17ff,
    HALLOWED_LIFE_BARRIER = 0x1805,
    HARPIE_LADY_2 = 0x182b,
    UNION_ATTACK = 0x1890,
    WINGED_KURIBOH = 0x18aa,
    GYROID = 0x18f1,
    OXYGEDDON = 0x1950,
    CYBER_BLADER = 0x1955,
    ELEMENTAL_HERO_TEMPEST = 0x1957,
    BUBBLE_BLASTER = 0x1989,
    MISTOBODY = 0x1992,
    CANYON = 0x19f2
};

extern int Card_IsUnion(int id);
extern int Card_IsGravekeeper(int id);
extern int Card_IsDestinyHero(int id);
extern int Card_GetFlipKind(int id);
extern void Ov002_RecordBattleDamage(Ov002BattleCard *source, Ov002BattleCard *recipient,
        int amount);
extern void Ov002_UpdateDuelRecordMax(int id, int value);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountEffectiveLinksFromPlayer(int player, int slot, int sourceId,
        int sourcePlayer);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov002_IsEffectMonsterInSlot(int player, int slot);
extern int Ov002_IsNormalMonsterInSlot(int player, int slot);
extern int Ov002_CountCounters1A90(int player, int slot);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveMonstersWithFlag18Of(int player, int cardId);
extern int Ov002_CountFaceUpMonstersOfTypeExcept(int player, int type, int exceptSlot);
extern int Ov002_CountFaceUpMonstersOfAttribute(int player, int attr);
extern int Ov002_CountMonsters(int player);
extern int Ov002_IsFieldSpell(int cardId);
extern int Ov002_HasPiercingDamage(int player, int slot);
extern int Ov002_GetTrapImmunityMask(int player, int slot);
extern int Ov002_GetSlotBaseAttack(int player, int slot);
extern unsigned int Ov002_GetSlotAttributeMask(int player, int slot);
extern int Ov002_SlotHasAttribute(int player, int slot, int bit);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        u16 value);
extern void Ov002_QueueChangeCountersByEffect(int player, int slot, int amount, int effectId);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* Compute damage and destruction. Some effects also queue commands when apply is set. */
void Ov002_ComputeBattleDamage(int apply, int cached) {
    int attackingPlayer = BATTLE.player;
    int defendingPlayer = BATTLE.other;
    Ov002BattleCard *attacker = &BATTLE.sides[attackingPlayer];
    Ov002BattleCard *defender = &BATTLE.sides[1 - attackingPlayer];
    int attackerFlag6 = (SLOT(attackingPlayer, BATTLE.slot).flags >> 6) & 1;
    int defenderFlag6 =
            BATTLE.direct ? 0 : (SLOT(defendingPlayer, BATTLE.otherSlot).flags >> 6) & 1;
    int doubled, i, amount;
    Ov002BattleDamage *damage;
    Ov002_GetTrapImmunityMask(attackingPlayer, BATTLE.slot);
    doubled = 0;
    for (i = 0; i < 2; i++) {
        BATTLE.sides[i].destroy = 0;
        BATTLE.sides[i].unk30 = 0;
        BATTLE.sides[i].unk34 = 0;
        BATTLE.damage[i].amount = 0;
    }
    if (BATTLE.direct) {
        Ov002_RecordBattleDamage(attacker, 0, attacker->atk);
    } else {
        amount = defender->mode ? defender->def : defender->atk;
        if (attacker->atk == amount) {
            if (!defender->mode && attacker->atk > 0) {
                attacker->destroy = 1;
                defender->destroy = 1;
            }
        } else if (attacker->atk > amount) {
            amount = attacker->atk - amount;
            if (!defender->mode) {
                Ov002_RecordBattleDamage(attacker, defender, amount);
            } else {
                if (Ov002_HasPiercingDamage(attackingPlayer, BATTLE.slot)) {
                    if (attackingPlayer != defendingPlayer) {
                        Ov002_RecordBattleDamage(attacker, defender, amount);
                    } else {
                        Ov002_RecordBattleDamage(attacker, 0, amount);
                    }
                }
                if (Ov002_CountEffectiveLinksFromPlayer(attackingPlayer, BATTLE.slot,
                            FAIRY_METEOR_CRUSH, 1 - attackingPlayer) ||
                        Ov002_CountEffectiveLinksFromPlayer(
                                attackingPlayer, BATTLE.slot, BIG_BANG_SHOT, 1 - attackingPlayer) ||
                        Ov002_CountEffectiveLinksFromPlayer(
                                attackingPlayer, BATTLE.slot, CYCLON_LASER, 1 - attackingPlayer) ||
                        Ov002_CountEffectiveLinksFromPlayer(
                                attackingPlayer, BATTLE.slot, 0x15ce, 1 - attackingPlayer) ||
                        Ov002_CountEffectiveLinksFromPlayer(
                                attackingPlayer, BATTLE.slot, KOITSU, 1 - attackingPlayer)) {
                    Ov002_RecordBattleDamage(attacker, attacker, amount);
                }
            }
            defender->destroy = 1;
        } else {
            amount = amount - attacker->atk;
            if (defender->mode &&
                    Ov002_SlotHasEffect(1 - attackingPlayer, PLAYER_EFFECTS, CROSS_COUNTER)) {
                amount *= 2;
                doubled = 1;
            } else if (defender->mode && defender->type == 6 && Ov002_CountActiveCards(CANYON)) {
                amount *= 2;
                doubled = 1;
            }
            Ov002_RecordBattleDamage(defender, attacker, amount);
            if (!defender->mode) {
                attacker->destroy = 1;
            } else if (apply) {
                if (Ov002_SlotHasEffect(1 - attackingPlayer, PLAYER_EFFECTS, DESTRUCTION_PUNCH)) {
                    Ov002_QueueAddSlotEffect(attackingPlayer, BATTLE.slot, DESTRUCTION_PUNCH, 4, 0);
                }
                if (Ov002_SlotHasEffect(1 - attackingPlayer, PLAYER_EFFECTS, CROSS_COUNTER)) {
                    Ov002_QueueAddSlotEffect(attackingPlayer, BATTLE.slot, CROSS_COUNTER, 4, 0);
                }
                if (Ov002_CountActiveCardsOf(
                            1 - attackingPlayer, CONTINUOUS_DESTRUCTION_PUNCH, -1)) {
                    Ov002_QueueAddSlotEffect(
                            attackingPlayer, BATTLE.slot, CONTINUOUS_DESTRUCTION_PUNCH, 4, 0);
                }
            }
        }
    }
    /* Apply prevention to the recipient after any redirection. */
    damage = BATTLE.damage;
    for (i = 0; i < 2; i++, damage++) {
        if (!damage->amount) {
            continue;
        }
        if (damage->source != damage->target) {
            if (Ov002_IsCardActiveAt(damage->source, damage->slot, 0x1589)) {
                if (apply) {
                    Ov002_AddPlayerEffect(damage->source, 0x1589, 4,
                            (u16)(damage->amount > MAX_DAMAGE ? MAX_DAMAGE : damage->amount));
                }
                if (!cached) {
                    damage->amount = 0;
                }
                continue;
            }
            if ((SLOT(damage->target, PLAYER_EFFECTS).flags >> 23) & 1) {
                damage->amount = 0;
                continue;
            }
            if (Ov002_SlotHasEffectKind(damage->target, PLAYER_EFFECTS, HERO_SPIRIT, 1)) {
                damage->amount = 0;
                continue;
            }
        }
        if (damage->source == attackingPlayer && Ov002_IsFieldSpell(UMI) &&
                Ov002_CountActiveCardsOf(damage->target, TORNADO_WALL, -1)) {
            damage->amount = 0;
            continue;
        }
        if (Ov002_CountActiveCards(THE_SANCTUARY_IN_THE_SKY)) {
            if (damage->target == attackingPlayer && attacker->type == 17) {
                damage->amount = 0;
                continue;
            }
            if (!BATTLE.direct && damage->target == defendingPlayer && defender->type == 17) {
                damage->amount = 0;
                continue;
            }
        }
        if (Ov002_CountActiveCardsOf(damage->target, 0x179d, -1)) {
            if (Ov002_IsNormalMonsterInSlot(attackingPlayer, attacker->slot) &&
                    attacker->level <= 3) {
                damage->amount = 0;
                continue;
            }
            if (!BATTLE.direct && Ov002_IsNormalMonsterInSlot(defendingPlayer, defender->slot) &&
                    defender->level <= 3) {
                damage->amount = 0;
                continue;
            }
        }
        if (Ov002_SlotHasEffect(damage->target, PLAYER_EFFECTS, WINGED_KURIBOH)) {
            damage->amount = 0;
            continue;
        }
        if (Ov002_CountMonsters(damage->target) &&
                Ov002_CountActiveCardsOf(damage->target, SPIRIT_BARRIER, -1)) {
            damage->amount = 0;
            continue;
        }
        if (!BATTLE.direct) {
            if (damage->target == attackingPlayer &&
                    Ov002_CountEnabledSlotLinksById(attackingPlayer, BATTLE.slot, BUBBLE_BLASTER)) {
                damage->amount = 0;
                continue;
            }
            if (damage->target == defendingPlayer &&
                    Ov002_CountEnabledSlotLinksById(
                            defendingPlayer, BATTLE.otherSlot, BUBBLE_BLASTER)) {
                damage->amount = 0;
                continue;
            }
        }
        if (Ov002_CountActiveMonstersWithFlag18Of(damage->target, DESTINY_HERO_DREADMASTER)) {
            if (damage->target == attackingPlayer && Card_IsDestinyHero(attacker->id)) {
                damage->amount = 0;
                continue;
            }
            if (damage->target == defendingPlayer && Card_IsDestinyHero(defender->id)) {
                damage->amount = 0;
                continue;
            }
        }
        if (Ov002_IsCardActiveAt(damage->target, FIELD_SLOT, CLOCK_TOWER_PRISON) &&
                SLOT(damage->target, FIELD_SLOT).counter >= 4) {
            damage->amount = 0;
            continue;
        }
        if (damage->source != damage->target &&
                Ov002_SlotHasEffect(damage->target, PLAYER_EFFECTS, HALLOWED_LIFE_BARRIER)) {
            damage->amount = 0;
        }
    }
    if (Ov002_SlotHasEffectKind(attackingPlayer, PLAYER_EFFECTS, LAST_TURN, 4)) {
        for (i = 0; i < 2; i++) {
            BATTLE.damage[i].amount = 0;
        }
    }
    if (attacker->atk == defender->atk) {
        if (Ov002_CountActiveCardsOf(attackingPlayer, KISHIDO_SPIRIT, -1)) {
            attacker->destroy = 0;
        }
        if (Ov002_CountActiveCardsOf(defendingPlayer, KISHIDO_SPIRIT, -1)) {
            defender->destroy = 0;
        }
    }
    if (BATTLE.direct) {
        if (!attackerFlag6) {
            switch (attacker->id) {
            case 0x1500:
            case 0x168d:
                BATTLE.damage[0].amount = (BATTLE.damage[0].amount + 1) >> 1;
                break;
            case 0x1750:
                BATTLE.damage[0].amount *= 2;
                break;
            }
        }
        if (BATTLE.damage[0].amount &&
                Ov002_SlotHasEffect(attackingPlayer, BATTLE.slot, DARK_SCORPION_COMBINATION)) {
            BATTLE.damage[0].amount = 400;
        }
        if (BATTLE.damage[0].amount &&
                Ov002_CountEffectiveLinksFromPlayer(
                        attackingPlayer, BATTLE.slot, ROD_OF_THE_MIND_S_EYE, attackingPlayer)) {
            BATTLE.damage[0].amount = 1000;
        }
        if (BATTLE.damage[0].amount &&
                Ov002_SlotHasEffect(attackingPlayer, PLAYER_EFFECTS, 0x1a41)) {
            BATTLE.damage[0].amount = Ov002_GetSlotBaseAttack(attackingPlayer, attacker->slot);
        }
        if (BATTLE.damage[0].amount &&
                Ov002_SlotHasEffect(attackingPlayer, PLAYER_EFFECTS, SUBMARINEROID)) {
            BATTLE.damage[0].amount = Ov002_GetSlotBaseAttack(attackingPlayer, attacker->slot);
        }
        if (BATTLE.damage[0].amount &&
                Ov002_SlotHasEffect(attackingPlayer, BATTLE.slot, UNION_ATTACK)) {
            BATTLE.damage[0].amount = 0;
        }
    } else {
        if (!attackerFlag6) {
            switch (attacker->id) {
            case SATELLITE_CANNON:
                if (defender->level <= 7) {
                    attacker->destroy = 0;
                }
                break;
            case ROCKET_WARRIOR:
                if (DUEL.turnPlayer == attackingPlayer && DUEL.phase == BATTLE_PHASE) {
                    attacker->destroy = 0;
                    for (i = 0; i < 2; i++) {
                        if (attackingPlayer == BATTLE.damage[i].target &&
                                attacker->slot == BATTLE.damage[i].targetSlot) {
                            BATTLE.damage[i].amount = 0;
                        }
                    }
                }
                break;
            case OBNOXIOUS_CELTIC_GUARD:
                if (defender->atk >= 1900) {
                    attacker->destroy = 0;
                }
                break;
            case VISER_DES:
                if (Ov002_GetEquippedSlot(attackingPlayer, BATTLE.slot) != 0xffff) {
                    attacker->destroy = 0;
                }
                break;
            case 0x1570:
                if (Ov002_CountMonsters(attacker->player) == 1) {
                    defender->unk34 = Card_GetFlipKind(defender->id) == 1;
                }
                break;
            case 0x157e:
                if (Ov002_GetSlotAttributeMask(defendingPlayer, BATTLE.otherSlot) & 0x7c) {
                    attacker->destroy = 0;
                }
                break;
            case 0x1837:
            case 0x1913:
            case 0x1962:
            case 0x19bf:
                if (cached) {
                    break;
                }
            case 0x1437:
            case SPIRIT_REAPER:
            case 0x1598:
            case EXODIA_NECROSS:
            case MARSHMALLON:
            case 0x1855:
            case 0x19ff:
            case 0x1a00:
            case 0x1aad:
                attacker->destroy = 0;
                break;
            case 0x1140:
                if (Ov002_SlotHasAttribute(defendingPlayer, BATTLE.otherSlot, 2) && apply) {
                    Ov002_QueueAddSlotEffect(
                            defendingPlayer, BATTLE.otherSlot, (u16)attacker->id, 1, 0);
                }
                break;
            case 0x1441:
                attacker->destroy = 0;
            case 0x14af:
            case 0x1642:
            case 0x18b8:
                for (i = 0; i < 2; i++) {
                    if (attackingPlayer == BATTLE.damage[i].target) {
                        BATTLE.damage[i].amount = 0;
                    }
                }
                break;
            case 0x14e9:
                if (attacker->atk == defender->atk) {
                    attacker->destroy = 0;
                }
                break;
            case 0x1500:
            case 0x168d:
                for (i = 0; i < 2; i++) {
                    if (attackingPlayer == BATTLE.damage[i].source &&
                            attacker->slot == BATTLE.damage[i].slot &&
                            1 - attackingPlayer == BATTLE.damage[i].target) {
                        BATTLE.damage[i].amount = (BATTLE.damage[i].amount + 1) >> 1;
                    }
                }
                break;
            case THE_UNHAPPY_GIRL:
                if (SLOT(attackingPlayer, BATTLE.slot).battlePosition == 0) {
                    attacker->destroy = 0;
                    if (apply) {
                        Ov002_QueueCardActivation(
                                attackingPlayer, attacker->slot, attacker->packed);
                        Ov002_QueueAddSlotEffect(defendingPlayer, BATTLE.otherSlot,
                                (u16)((u8)attackingPlayer | ((u8)BATTLE.slot << 8)), 6, 0);
                    }
                }
                break;
            case 0x1439:
                if (SLOT(attackingPlayer, BATTLE.slot).battlePosition == 0) {
                    attacker->destroy = 0;
                }
                break;
            case 0x14bc:
                if (Ov002_CountFaceUpMonstersOfTypeExcept(attackingPlayer, 3, BATTLE.slot)) {
                    defender->unk34 = Card_GetFlipKind(defender->id) == 1;
                }
                break;
            case 0x14b6:
            case 0x1622:
            case 0x164d:
            case 0x1691:
                defender->unk34 = Ov002_IsEffectMonsterInSlot(defendingPlayer, BATTLE.otherSlot);
                break;
            case HARPIE_LADY_2:
                defender->unk34 = Card_GetFlipKind(defender->id) == 1;
                break;
            case 0x18ac:
            case 0x1adc:
                defender->unk34 = attackingPlayer != defendingPlayer &&
                                  Ov002_IsEffectMonsterInSlot(defendingPlayer, BATTLE.otherSlot);
                break;
            case 0x1add:
            case 0x1ade:
                if (Ov002_SlotHasEffect(attackingPlayer, BATTLE.slot, attacker->id)) {
                    defender->unk34 = attackingPlayer != defendingPlayer &&
                                      Ov002_IsEffectMonsterInSlot(defendingPlayer, BATTLE.otherSlot);
                }
                break;
            case 0x17e4:
            case 0x1827:
            case 0x1861:
                if (Ov002_CountFaceUpMonstersOfAttribute(0, 5) ||
                        Ov002_CountFaceUpMonstersOfAttribute(1, 5)) {
                    defender->unk34 = Ov002_IsEffectMonsterInSlot(defendingPlayer, BATTLE.otherSlot);
                }
                break;
            case 0x1949:
                if (!attacker->mode && !DUEL.players[attackingPlayer & 1].handCount) {
                    attacker->destroy = 0;
                }
                break;
            case CYBER_BLADER:
                if (Ov002_CountMonsters(1 - attackingPlayer) == 1) {
                    attacker->destroy = 0;
                }
                break;
            }
        }
        switch (attacker->id) {
        case GETSU_FUHMA:
            if (defender->type != 2 && defender->type != 3) {
                break;
            }
            if (cached) {
                defender->unk30 = 1;
            }
            if (apply) {
                Ov002_QueueAddSlotEffect(
                        defendingPlayer, BATTLE.otherSlot, (u16)attacker->id, 4, 0);
            }
            break;
        case RYU_KOKKI:
            if (defender->type != 15 && defender->type != 18) {
                break;
            }
            if (cached) {
                defender->unk30 = 1;
            }
            if (apply) {
                Ov002_QueueAddSlotEffect(
                        defendingPlayer, BATTLE.otherSlot, (u16)attacker->id, 4, 0);
            }
            break;
        case 0x1441:
        case 0x1700:
        case ELEMENTAL_HERO_NEO_BUBBLEMAN:
            if (attackingPlayer == defendingPlayer) {
                break;
            }
        case 0x1703:
            if (cached) {
                defender->unk30 = 1;
            }
            if (apply) {
                Ov002_QueueAddSlotEffect(
                        defendingPlayer, BATTLE.otherSlot, (u16)attacker->id, 4, 0);
            }
            break;
        case 0x17d6:
            if (apply && attacker->destroy &&
                    Ov002_SlotHasEffect(attackingPlayer, BATTLE.slot, 0x17d5)) {
                Ov002_AddPlayerEffect(
                        attacker->packed & 1, (u16)attacker->id, 4, (u16)attacker->packed);
            }
            break;
        case OXYGEDDON:
            if (apply && attacker->destroy && defender->type == 4) {
                Ov002_AddPlayerEffect(
                        attacker->packed & 1, (u16)attacker->id, 4, (u16)attacker->packed);
            }
            break;
        case 0x1a93:
            if (apply && defender->destroy &&
                    Ov002_CountCounters1A90(defendingPlayer, BATTLE.otherSlot)) {
                Ov002_QueueAddSlotEffect(attackingPlayer, BATTLE.slot, (u16)attacker->id, 4, 0);
            }
            break;
        }
        for (i = 0; i < 2; i++) {
            if (attackingPlayer == BATTLE.damage[i].source &&
                    attacker->slot == BATTLE.damage[i].slot && BATTLE.damage[i].amount) {
                if (Ov002_CountEffectiveLinksFromPlayer(attackingPlayer, attacker->slot,
                            ROD_OF_THE_MIND_S_EYE, 1 - BATTLE.damage[i].target)) {
                    BATTLE.damage[i].amount = 1000;
                }
                if (attackingPlayer != BATTLE.damage[i].target &&
                        Ov002_SlotHasEffect(attackingPlayer, attacker->slot, UNION_ATTACK)) {
                    BATTLE.damage[i].amount = 0;
                }
            }
        }
        if (attackingPlayer != defendingPlayer) {
            if ((SLOT(attackingPlayer, PLAYER_EFFECTS).flags >> 23) & 1) {
                attacker->destroy = 0;
            }
            if (Ov002_SlotHasEffect(attackingPlayer, PLAYER_EFFECTS, HALLOWED_LIFE_BARRIER)) {
                attacker->destroy = 0;
            }
            if (Ov002_SlotHasEffectKind(attackingPlayer, PLAYER_EFFECTS, HERO_SPIRIT, 1)) {
                attacker->destroy = 0;
            }
        }
        if (attacker->destroy && Card_IsGravekeeper(attacker->id) &&
                Ov002_SlotHasEffect(attackingPlayer, PLAYER_EFFECTS, 0x1594)) {
            attacker->destroy = 0;
        }
        if (Ov002_CountEffectiveSlotLinksById(attackingPlayer, BATTLE.slot, HEART_OF_CLEAR_WATER)) {
            attacker->destroy = 0;
        }
        if (Ov002_CountEffectiveSlotLinksById(
                    attackingPlayer, BATTLE.slot, NINJITSU_ART_OF_DECOY)) {
            attacker->destroy = 0;
        }
        if (Ov002_CountEffectiveSlotLinksById(attackingPlayer, BATTLE.slot, MISTOBODY)) {
            attacker->destroy = 0;
        }
        if (Ov002_CountEffectiveSlotLinksById(attackingPlayer, BATTLE.slot, D_SHIELD)) {
            attacker->destroy = 0;
        }
        if (Ov002_CountEnabledSlotLinksById(attackingPlayer, BATTLE.slot, ELEMENTAL_HERO_TEMPEST)) {
            attacker->destroy = 0;
        }
        if (Card_IsDestinyHero(attacker->id) &&
                Ov002_CountActiveMonstersWithFlag18Of(attackingPlayer, DESTINY_HERO_DREADMASTER)) {
            attacker->destroy = 0;
        }

        if (!cached && attacker->destroy) {
            unsigned head = SLOT(attackingPlayer, BATTLE.slot).chain;
            while (head) {
                Ov002Node *node = &DUEL.nodes[head];
                head = node->next;
                if (node->kind >= 6) {
                    int sourcePlayer, sourceSlot, sourceId, replacesDestruction = 0;
                    sourcePlayer = (u8)node->source;
                    sourceSlot = (u8)(node->source >> 8);
                    sourceId = SLOT(sourcePlayer, sourceSlot).card.id;
                    if (node->kind == 13 && !attackerFlag6) {
                        replacesDestruction = 1;
                    } else if (Card_IsUnion(sourceId) && (node->kind == 10 || node->kind == 11) &&
                               (SLOT(sourcePlayer, sourceSlot).faceUp &
                                       ~((SLOT(sourcePlayer, sourceSlot).flags >> 6) & 1)) &
                                       ~(((SLOT(sourcePlayer, sourceSlot).flags >> 1) |
                                                 (SLOT(sourcePlayer, sourceSlot).flags >> 2)) &
                                               1)) {
                        replacesDestruction = 1;
                    } else if (sourceId == BUBBLE_BLASTER &&
                               ((SLOT(sourcePlayer, sourceSlot).faceUp &
                                        ~((SLOT(sourcePlayer, sourceSlot).flags >> 6) & 1)) &
                                       ~(((SLOT(sourcePlayer, sourceSlot).flags >> 1) |
                                                 (SLOT(sourcePlayer, sourceSlot).flags >> 2)) &
                                               1))) {
                        replacesDestruction = 1;
                    }
                    if (replacesDestruction) {
                        attacker->destroy = 0;
                        if (apply) {
                            Ov002_QueueAddSlotEffect(
                                    sourcePlayer, sourceSlot, EFFECT_KEY_UNION_REPLACE, 1, 0);
                        }
                    }
                }
            }
        }
        if (Ov002_IsEffectMonsterInSlot(defendingPlayer, BATTLE.otherSlot)) {
            if (Ov002_SlotHasEffectValue(attackingPlayer, BATTLE.slot, DIFFUSION_WAVE_MOTION, 1)) {
                defender->unk34 = 1;
                if (apply) {
                    Ov002_AddPlayerEffect(
                            attackingPlayer, DIFFUSION_WAVE_MOTION, 4, (u16)defender->packed);
                }
            }
            if (Ov002_CountEffectiveLinksFromPlayer(attackingPlayer, BATTLE.slot,
                        WICKED_BREAKING_FLAMBERGE_BAOU, defendingPlayer ^ 1)) {
                defender->unk34 = 1;
            }
            if (attacker->type == 3 && Ov002_CountActiveCardsOf(attackingPlayer, 0x14b5, -1)) {
                defender->unk34 =
                        1 + (Ov002_CountActiveCardsOf(attackingPlayer, 0x14b5, BATTLE.slot) > 0);
            }
        }
        if (apply && Ov002_SlotHasEffect(attackingPlayer, BATTLE.slot, 0x18cd)) {
            Ov002_QueueAddSlotEffect(defendingPlayer, BATTLE.otherSlot, 0x18cd, 4, 0);
        }
        if (!defenderFlag6) {
            switch (defender->id) {
            case SATELLITE_CANNON:
                if (attacker->level <= 7) {
                    defender->destroy = 0;
                }
                break;
            case ROCKET_WARRIOR:
                if (DUEL.turnPlayer == defendingPlayer && DUEL.phase == BATTLE_PHASE) {
                    defender->destroy = 0;
                    for (i = 0; i < 2; i++) {
                        if (defendingPlayer == BATTLE.damage[i].target &&
                                defender->slot == BATTLE.damage[i].targetSlot) {
                            BATTLE.damage[i].amount = 0;
                        }
                    }
                }
                break;
            case OBNOXIOUS_CELTIC_GUARD:
                if (attacker->atk >= 1900) {
                    defender->destroy = 0;
                }
                break;
            case VISER_DES:
                if (Ov002_GetEquippedSlot(defendingPlayer, BATTLE.otherSlot) != 0xffff) {
                    defender->destroy = 0;
                }
                break;
            case 0x1570:
                if (Ov002_CountMonsters(defender->player) == 1) {
                    attacker->unk34 = Card_GetFlipKind(attacker->id) == 1;
                }
                break;
            case 0x157e:
                if (Ov002_GetSlotAttributeMask(attackingPlayer, BATTLE.slot) & 0x7c) {
                    defender->destroy = 0;
                }
                break;
            case 0x1837:
            case 0x1913:
            case 0x1962:
            case 0x19bf:
                if (cached) {
                    break;
                }
            case 0x1437:
            case SPIRIT_REAPER:
            case 0x1598:
            case EXODIA_NECROSS:
            case MARSHMALLON:
            case 0x1855:
            case 0x19ff:
            case 0x1a00:
            case 0x1aad:
                defender->destroy = 0;
                break;
            case 0x1441:
                defender->destroy = 0;
            case 0x14af:
            case 0x1642:
            case 0x18b8:
                for (i = 0; i < 2; i++) {
                    if (defendingPlayer == BATTLE.damage[i].target) {
                        BATTLE.damage[i].amount = 0;
                    }
                }
                break;
            case 0x14e9:
                if (attacker->atk == defender->atk) {
                    defender->destroy = 0;
                }
                break;
            case STONE_STATUE_OF_THE_AZTECS:
                if (!doubled) {
                    for (i = 0; i < 2; i++) {
                        if (1 - defendingPlayer == BATTLE.damage[i].target) {
                            BATTLE.damage[i].amount *= 2;
                        }
                    }
                }
                break;
            case 0x1500:
            case 0x168d:
                for (i = 0; i < 2; i++) {
                    if (defendingPlayer == BATTLE.damage[i].source &&
                            defender->slot == BATTLE.damage[i].slot &&
                            1 - defendingPlayer == BATTLE.damage[i].target) {
                        BATTLE.damage[i].amount = (BATTLE.damage[i].amount + 1) >> 1;
                    }
                }
                break;
            case THE_UNHAPPY_GIRL:
                if (SLOT(defendingPlayer, BATTLE.otherSlot).battlePosition == 0) {
                    defender->destroy = 0;
                    if (apply) {
                        Ov002_QueueCardActivation(
                                defendingPlayer, defender->slot, defender->packed);
                        Ov002_QueueAddSlotEffect(attackingPlayer, BATTLE.slot,
                                (u16)((u8)defendingPlayer | ((u8)BATTLE.otherSlot << 8)), 6, 0);
                    }
                }
                break;
            case 0x1439:
                if (SLOT(defendingPlayer, BATTLE.otherSlot).battlePosition == 0) {
                    defender->destroy = 0;
                }
                if (apply) {
                    Ov002_QueueCardActivation(defendingPlayer, defender->slot, defender->packed);
                    Ov002_QueueChangeCountersByEffect(attackingPlayer, BATTLE.slot, 1, 0x1439);
                }
                break;
            case 0x14b6:
            case 0x1622:
            case 0x164d:
            case 0x1691:
                attacker->unk34 = Ov002_IsEffectMonsterInSlot(attackingPlayer, BATTLE.slot);
                break;
            case HARPIE_LADY_2:
                attacker->unk34 = Card_GetFlipKind(attacker->id) == 1;
                break;
            case 0x18ac:
            case 0x1adc:
                attacker->unk34 = attackingPlayer != defendingPlayer &&
                                  Ov002_IsEffectMonsterInSlot(attackingPlayer, BATTLE.slot);
                break;
            case 0x1add:
            case 0x1ade:
                if (Ov002_SlotHasEffect(defendingPlayer, BATTLE.otherSlot, defender->id)) {
                    attacker->unk34 = attackingPlayer != defendingPlayer &&
                                      Ov002_IsEffectMonsterInSlot(attackingPlayer, BATTLE.slot);
                }
                break;
            case 0x17e4:
            case 0x1827:
            case 0x1861:
                if (Ov002_CountFaceUpMonstersOfAttribute(0, 5) ||
                        Ov002_CountFaceUpMonstersOfAttribute(1, 5)) {
                    attacker->unk34 = Ov002_IsEffectMonsterInSlot(attackingPlayer, BATTLE.slot);
                }
                break;
            case 0x1949:
                if (!defender->mode && !DUEL.players[defendingPlayer & 1].handCount) {
                    defender->destroy = 0;
                }
                break;
            case CYBER_BLADER:
                if (Ov002_CountMonsters(1 - defendingPlayer) == 1) {
                    defender->destroy = 0;
                }
                break;
            }
        }
        switch (defender->id) {
        case GETSU_FUHMA:
            if (attacker->type != 2 && attacker->type != 3) {
                break;
            }
            if (cached) {
                attacker->unk30 = 1;
            }
            if (apply) {
                Ov002_QueueAddSlotEffect(attackingPlayer, BATTLE.slot, (u16)defender->id, 4, 0);
            }
            break;
        case RYU_KOKKI:
            if (attacker->type != 15 && attacker->type != 18) {
                break;
            }
            if (cached) {
                attacker->unk30 = 1;
            }
            if (apply) {
                Ov002_QueueAddSlotEffect(attackingPlayer, BATTLE.slot, (u16)defender->id, 4, 0);
            }
            break;
        case 0x1441:
        case 0x1700:
        case ELEMENTAL_HERO_NEO_BUBBLEMAN:
            if (attackingPlayer == defendingPlayer) {
                break;
            }
        case 0x1703:
            if (cached) {
                attacker->unk30 = 1;
            }
            if (apply) {
                Ov002_QueueAddSlotEffect(attackingPlayer, BATTLE.slot, (u16)defender->id, 4, 0);
            }
            break;
        case 0x17d6:
            if (apply && defender->destroy &&
                    Ov002_SlotHasEffect(defendingPlayer, BATTLE.otherSlot, 0x17d5)) {
                Ov002_AddPlayerEffect(
                        defender->packed & 1, (u16)defender->id, 4, (u16)defender->packed);
            }
            break;
        case OXYGEDDON:
            if (apply && defender->destroy && attacker->type == 4) {
                Ov002_AddPlayerEffect(
                        defender->packed & 1, (u16)defender->id, 4, (u16)defender->packed);
            }
            break;
        }
        for (i = 0; i < 2; i++) {
            if (defendingPlayer == BATTLE.damage[i].source &&
                    defender->slot == BATTLE.damage[i].slot && BATTLE.damage[i].amount) {
                if (Ov002_CountEffectiveLinksFromPlayer(defendingPlayer, defender->slot,
                            ROD_OF_THE_MIND_S_EYE, 1 - BATTLE.damage[i].target)) {
                    BATTLE.damage[i].amount = 1000;
                }
                if (defendingPlayer != BATTLE.damage[i].target &&
                        Ov002_SlotHasEffect(defendingPlayer, defender->slot, UNION_ATTACK)) {
                    BATTLE.damage[i].amount = 0;
                }
            }
        }
        if (attackingPlayer != defendingPlayer) {
            if ((SLOT(defendingPlayer, PLAYER_EFFECTS).flags >> 23) & 1) {
                defender->destroy = 0;
            }
            if (Ov002_SlotHasEffect(defendingPlayer, PLAYER_EFFECTS, HALLOWED_LIFE_BARRIER)) {
                defender->destroy = 0;
            }
            if (Ov002_SlotHasEffectKind(defendingPlayer, PLAYER_EFFECTS, HERO_SPIRIT, 1)) {
                defender->destroy = 0;
            }
        }
        if (defender->destroy && Card_IsGravekeeper(defender->id) &&
                Ov002_SlotHasEffect(defendingPlayer, PLAYER_EFFECTS, 0x1594)) {
            defender->destroy = 0;
        }
        if (Ov002_CountEffectiveSlotLinksById(
                    defendingPlayer, BATTLE.otherSlot, HEART_OF_CLEAR_WATER)) {
            defender->destroy = 0;
        }
        if (Ov002_CountEffectiveSlotLinksById(
                    defendingPlayer, BATTLE.otherSlot, NINJITSU_ART_OF_DECOY)) {
            defender->destroy = 0;
        }
        if (Ov002_CountEffectiveSlotLinksById(defendingPlayer, BATTLE.otherSlot, MISTOBODY)) {
            defender->destroy = 0;
        }
        if (Ov002_CountEffectiveSlotLinksById(defendingPlayer, BATTLE.otherSlot, D_SHIELD)) {
            defender->destroy = 0;
        }
        if (Ov002_CountEnabledSlotLinksById(
                    defendingPlayer, BATTLE.otherSlot, ELEMENTAL_HERO_TEMPEST)) {
            defender->destroy = 0;
        }
        if (Card_IsDestinyHero(defender->id) &&
                Ov002_CountActiveMonstersWithFlag18Of(defendingPlayer, DESTINY_HERO_DREADMASTER)) {
            defender->destroy = 0;
        }
        if (Ov002_SlotHasEffect(defendingPlayer, BATTLE.otherSlot, 0x1aac)) {
            defender->destroy = 0;
        }
        if (Ov002_SlotHasEffect(defendingPlayer, BATTLE.otherSlot, 0x1b2c)) {
            defender->destroy = 0;
        }
        if (!cached && defender->destroy) {
            unsigned head = SLOT(defendingPlayer, BATTLE.otherSlot).chain;
            while (head) {
                Ov002Node *node = &DUEL.nodes[head];
                head = node->next;
                if (node->kind >= 6) {
                    int sourcePlayer, sourceSlot, sourceId, replacesDestruction = 0;
                    sourcePlayer = (u8)node->source;
                    sourceSlot = (u8)(node->source >> 8);
                    sourceId = SLOT(sourcePlayer, sourceSlot).card.id;
                    if (node->kind == 13 && !defenderFlag6) {
                        replacesDestruction = 1;
                    } else if (Card_IsUnion(sourceId) && (node->kind == 10 || node->kind == 11) &&
                               (SLOT(sourcePlayer, sourceSlot).faceUp &
                                       ~((SLOT(sourcePlayer, sourceSlot).flags >> 6) & 1)) &
                                       ~(((SLOT(sourcePlayer, sourceSlot).flags >> 1) |
                                                 (SLOT(sourcePlayer, sourceSlot).flags >> 2)) &
                                               1)) {
                        replacesDestruction = 1;
                    } else if (sourceId == BUBBLE_BLASTER &&
                               ((SLOT(sourcePlayer, sourceSlot).faceUp &
                                        ~((SLOT(sourcePlayer, sourceSlot).flags >> 6) & 1)) &
                                       ~(((SLOT(sourcePlayer, sourceSlot).flags >> 1) |
                                                 (SLOT(sourcePlayer, sourceSlot).flags >> 2)) &
                                               1))) {
                        replacesDestruction = 1;
                    }
                    if (replacesDestruction) {
                        defender->destroy = 0;
                        if (apply) {
                            Ov002_QueueAddSlotEffect(
                                    sourcePlayer, sourceSlot, EFFECT_KEY_UNION_REPLACE, 1, 0);
                        }
                    }
                }
            }
        }
        if (Ov002_IsEffectMonsterInSlot(attackingPlayer, BATTLE.slot)) {
            if (Ov002_CountEffectiveLinksFromPlayer(defendingPlayer, BATTLE.otherSlot,
                        WICKED_BREAKING_FLAMBERGE_BAOU, attackingPlayer ^ 1)) {
                attacker->unk34 = 1;
            }
            if (defender->type == 3 && Ov002_CountActiveCardsOf(defendingPlayer, 0x14b5, -1)) {
                attacker->unk34 = 1 + (Ov002_CountActiveCardsOf(
                                               defendingPlayer, 0x14b5, BATTLE.otherSlot) > 0);
            }
        }
        if (apply && Ov002_SlotHasEffect(defendingPlayer, BATTLE.otherSlot, 0x18cd)) {
            Ov002_QueueAddSlotEffect(attackingPlayer, BATTLE.slot, 0x18cd, 4, 0);
        }
        if (apply) {
            if (Ov002_CountEnabledSlotLinksById(
                        attackingPlayer, BATTLE.slot, SWORD_OF_DRAGONS_SOUL) &&
                    defender->type == 1) {
                Ov002_QueueAddSlotEffect(
                        defendingPlayer, BATTLE.otherSlot, SWORD_OF_DRAGONS_SOUL, 1, 0);
            }
            if (Ov002_CountEnabledSlotLinksById(
                        defendingPlayer, BATTLE.otherSlot, SWORD_OF_DRAGONS_SOUL) &&
                    attacker->type == 1) {
                Ov002_QueueAddSlotEffect(attackingPlayer, BATTLE.slot, SWORD_OF_DRAGONS_SOUL, 1, 0);
            }
        }
    }
    if (!BATTLE.direct && !cached) {
        if (attacker->destroy && !attackerFlag6 && attacker->id == GYROID) {
            if (!Ov002_SlotHasEffect(attackingPlayer, BATTLE.slot, EFFECT_KEY_ONCE_PER_TURN)) {
                attacker->destroy = 0;
                if (apply) {
                    Ov002_QueueCardActivation(attackingPlayer, attacker->slot, attacker->packed);
                    Ov002_QueueAddSlotEffect(
                            attackingPlayer, BATTLE.slot, EFFECT_KEY_ONCE_PER_TURN, 2, 0);
                    Ov002_QueueAddSlotEffect(attackingPlayer, BATTLE.slot, GYROID, 4, 0);
                }
            } else if (Ov002_SlotHasEffect(attackingPlayer, BATTLE.slot, GYROID)) {
                attacker->destroy = 0;
            }
        }
        if (defender->destroy && !defenderFlag6 && defender->id == GYROID) {
            if (apply) {
                if (!Ov002_SlotHasEffect(
                            defendingPlayer, BATTLE.otherSlot, EFFECT_KEY_ONCE_PER_TURN)) {
                    defender->destroy = 0;
                    Ov002_QueueCardActivation(defendingPlayer, defender->slot, defender->packed);
                    Ov002_QueueAddSlotEffect(
                            defendingPlayer, BATTLE.otherSlot, EFFECT_KEY_ONCE_PER_TURN, 2, 0);
                    Ov002_QueueAddSlotEffect(defendingPlayer, BATTLE.otherSlot, GYROID, 4, 0);
                }
            } else if (Ov002_SlotHasEffect(defendingPlayer, BATTLE.otherSlot, GYROID)) {
                defender->destroy = 0;
            }
        }
    }
    if (apply && attackingPlayer != defendingPlayer && attacker->destroy && defender->destroy) {
        Ov002_UpdateDuelRecordMax(17, 1);
    }
    if (!attacker->destroy) {
        attacker->unk34 = 0;
    }
    if (!defender->destroy) {
        defender->unk34 = 0;
    }
    if (attacker->destroy && defender->destroy) {
        if (attacker->unk34 < 2) {
            attacker->unk34 = 0;
        }
        if (defender->unk34 < 2) {
            defender->unk34 = 0;
        }
    }
    BATTLE.damage[0].amount =
            BATTLE.damage[0].amount > MAX_DAMAGE ? MAX_DAMAGE : BATTLE.damage[0].amount;
    BATTLE.damage[1].amount =
            BATTLE.damage[1].amount > MAX_DAMAGE ? MAX_DAMAGE : BATTLE.damage[1].amount;
}
