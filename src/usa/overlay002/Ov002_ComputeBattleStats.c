#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"
#include "game/ov002_core.h"
#include "game/card_ids.h"

typedef struct {
    int attacker, defender;
} Halvings;
/* The computer keeps five sets of field stats per player at offset 0x14. */
#define CACHED_STATS(p, s)                                                   \
    (*(Ov002CardStats *)((char *)&gOv002_AiState +                      \
                         (p) * MONSTER_SLOTS * (int)sizeof(Ov002CardStats) + \
                         (s) * (int)sizeof(Ov002CardStats) + 0x14))

enum {
    REVERSE_TRAP = 0x1257,
    HEART_OF_CLEAR_WATER = 0x150a,
    BUSTER_RANCHER = 0x159e,
    SKYSCRAPER = 0x18ff,
    WATER_DRAGON = 0x1951,
    CYBER_BLADER = 0x1955,
    ELEMENTAL_HERO_RAMPART_BLASTER = 0x1956,
    DARK_CITY = 0x1a66
};

extern int Card_IsElementalHero(int id);
extern int Card_IsDestinyHero(int id);
extern int Card_IsInSet1A90(int card);
extern void Ov002_DestroyMatchingEquips(unsigned player, int slot, int cardId, int destroyNext);
extern void Ov002_UpdateDuelRecordMax(int id, int value);
extern int Ov002_CountSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SumSlotEffectValues(int player, int slot, int effectId);
extern int Ov002_CountCounters1A90(int a, int b);
extern int Ov002_GetSlotCardIdBeforeAliases(int player, int slot);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsExceptSides(int cardId, int player, int immunity);
extern int Ov002_CountMonsters(int player);
extern int Ov002_GetSpellImmunityMask(int player, int slot);
extern int Ov002_CountEnabledMonsters1A90(void);
extern int Ov002_CountInHandByType(int player, int type);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *ctx);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_GetBattleStatModifier(int cardId, int attacking);

/* Read live or cached stats first. Apply the halving effects to each bonus before adding it. */
void Ov002_ComputeBattleStats(int apply, int cached) {
    Ov002CardStats stats[2];
    int defendingPlayer;
    int attackingPlayer = BATTLE.player;
    Ov002BattleCard *attacker = &gOv002_BattleSides[attackingPlayer];
    Ov002BattleCard *defender = &gOv002_BattleSides[1 - attackingPlayer];
    defendingPlayer = BATTLE.other;
    Halvings halves;
    int i, player, slot, id;
    int halfAttackSources, heroBoost, suppressDefenderBonus;
    int attackBonus, defenceBonus, bothHalvings, attackHalvings, suppressAttackBonus;
    int bonusSign, defenderAttackHalvings, defenderBothHalvings, otherAttackBonus,
            otherDefenceBonus;
    u32 flags, faceUp;
    unsigned head;
    Ov002Node *node;
    Ov002BattleCard *out = gOv002_BattleSides;
    Ov002CardStats *currentStats = stats;
    for (i = 0; i < 2; i++) {
        player = i == attackingPlayer ? BATTLE.player : BATTLE.other;
        slot = i == attackingPlayer ? BATTLE.slot : BATTLE.otherSlot;
        if (cached) {
            *currentStats = CACHED_STATS(player, slot);
            id = currentStats->id;
        } else {
            Ov002_ComputeCardStats(player, slot, currentStats);
            id = Ov002_GetSlotCardIdBeforeAliases(player, slot);
        }
        out->player = player;
        out->slot = slot;
        out->mode = SLOT(player, slot).battlePosition;
        out->packed = COPY(SLOT(player, slot).card);
        out->id = id;
        out->unk14 = 0;
        out->unk18 = 0;
        out->atk = 0;
        out->def = 0;
        out->type = currentStats->kind;
        out->level = currentStats->unk10; /* ComputeCardStats stores GetSlotLevel here. */
        out->destroy = 0;
        out->unk30 = 0;
        out->unk34 = 0;
        BATTLE.damage[i].amount = 0;
        currentStats++;
        out++;
    }
    if (BATTLE.direct) {
        defender->id = 0;
        defender->atk = 0;
        defender->def = 0;
    }
    attackBonus = 0;
    defenceBonus = 0;
    attackHalvings = Ov002_CountSlotLinksById(attackingPlayer, BATTLE.slot, MIRROR_WALL);
    bothHalvings = Ov002_CountActiveCardsOf(1 - attackingPlayer, DARK_DREADROUTE, -1);
    bothHalvings += Ov002_CountActiveCardsOf(attackingPlayer, DARK_DREADROUTE, BATTLE.slot);
    halves.attacker = attackHalvings + bothHalvings;
    suppressAttackBonus = 0;
    if ((stats[attackingPlayer].kind == 4 || (stats[attackingPlayer].flags & 16)) ? 1 : 0) {
        if (Ov002_CountActiveCards(WATER_DRAGON)) {
            suppressAttackBonus = 1;
        }
    }
    if (Ov002_IsCardActiveAt(attackingPlayer, BATTLE.slot, CYBER_BLADER)) {
        if (Ov002_CountMonsters(1 - attackingPlayer) == 2) {
            halves.attacker--;
        }
    }
    flags = SLOT(attackingPlayer, BATTLE.slot).flags;
    faceUp = SLOT(attackingPlayer, BATTLE.slot).faceUp;
    faceUp &= ~((flags >> 6) & 1);
    if (faceUp & ~(((flags >> 1) | (flags >> 2)) & 1)) {
        switch (attacker->id) {
        case INJECTION_FAIRY_LILY:
            if (cached && DUEL.players[attackingPlayer & 1].lifePoints > 2000) {
                attackBonus += 3000;
            }
            break;
        case 0x14d7:
            if (cached) {
                attackBonus += Ov002_CountInHandByType(attackingPlayer, 1) * 1000;
            }
            break;
        case KINETIC_SOLDIER:
            if (!BATTLE.direct && cached && defender->type == 15) {
                attackBonus += 2000;
                defenceBonus += 2000;
            }
            break;
        case 0x14cc:
            if (!BATTLE.direct && cached && defender->type &&
                    defender->type == SLOT(attackingPlayer, BATTLE.slot).counter) {
                attackBonus += 1000;
            }
            break;
        case 0x1643:
            if (!BATTLE.direct) {
                attackBonus += stats[1 - attackingPlayer].baseAttack;
            }
            break;
        case ELEMENTAL_HERO_RAMPART_BLASTER:
            if (attacker->mode) {
                halves.attacker++;
                stats[attackingPlayer].attack /= 2;
            }
            break;
        case CYBERDARK_EDGE:
            if (Ov002_SlotHasEffect(attackingPlayer, PLAYER_EFFECTS, attacker->id)) {
                halves.attacker++;
                stats[attackingPlayer].attack /= 2;
            }
            break;
        }
        if (cached && !(DUEL.flags & 1)) {
            int adjustment = Ov002_GetBattleStatModifier(attacker->id, 1);
            if (adjustment != -1 && adjustment) {
                attackBonus += adjustment;
            }
        }
    }
    if (Ov002_SlotHasEffect(attackingPlayer, PLAYER_EFFECTS, BALLISTA_OF_RAMPART_SMASHING)) {
        attackBonus += Ov002_CountEffectiveSlotLinksById(
                               attackingPlayer, BATTLE.slot, BALLISTA_OF_RAMPART_SMASHING) *
                       1500;
    }
    if (!BATTLE.direct && Card_IsInSet1A90(defender->id)) {
        int adjustment = Ov002_CountCounters1A90(attackingPlayer, BATTLE.slot);
        adjustment = adjustment * Ov002_CountEnabledMonsters1A90() * 300;
        attackBonus -= adjustment;
        defenceBonus -= adjustment;
    }
    head = SLOT(attackingPlayer, BATTLE.slot).chain;
    if (head) {
        do {
            int effectKey;
            node = &DUEL.nodes[head];
            effectKey = node->pair;
            head = node->next;
            switch (effectKey) {
            case SANGA_OF_THE_THUNDER:
                if (node->kind == 4) {
                    stats[attackingPlayer].attack = 0;
                    attackBonus = 0;
                }
                break;
            case INJECTION_FAIRY_LILY:
                if (node->value == 1) {
                    attackBonus += 3000;
                }
                break;
            case KINETIC_SOLDIER:
                attackBonus += 2000;
                defenceBonus += 2000;
                break;
            case 0x14cc:
                attackBonus += 1000;
                break;
            case 0x152d:
                stats[attackingPlayer].attack = 2400;
                suppressAttackBonus = 1;
                break;
            }
        } while (head);
    }
    if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, REVERSE_TRAP)) {
        attackBonus = -attackBonus;
        defenceBonus = -defenceBonus;
    }
    for (i = 0; i < -halves.attacker; i++) {
        attackBonus <<= 1;
    }
    for (i = 0; i < halves.attacker; i++) {
        attackBonus = (attackBonus + 1) >> 1;
    }
    for (i = 0; i < bothHalvings; i++) {
        defenceBonus = (defenceBonus + 1) >> 1;
    }
    if (suppressAttackBonus) {
        attackBonus = 0;
    }
    stats[attackingPlayer].attack += attackBonus;
    stats[attackingPlayer].defense += defenceBonus;
    if (!BATTLE.direct) {
        otherAttackBonus = 0;
        otherDefenceBonus = 0;
        bonusSign = Ov002_SlotHasEffect(0, PLAYER_EFFECTS, REVERSE_TRAP) ? -1 : 1;
        defenderAttackHalvings =
                Ov002_CountSlotLinksById(defendingPlayer, BATTLE.otherSlot, MIRROR_WALL);
        defenderBothHalvings = Ov002_CountActiveCardsOf(1 - defendingPlayer, DARK_DREADROUTE, -1);
        defenderBothHalvings +=
                Ov002_CountActiveCardsOf(defendingPlayer, DARK_DREADROUTE, BATTLE.otherSlot);
        halves.defender = defenderAttackHalvings + defenderBothHalvings;
        suppressDefenderBonus = 0;
        if (stats[attackingPlayer].kind == 4 || (stats[attackingPlayer].flags & 16)) {
            if (Ov002_CountActiveCards(WATER_DRAGON)) {
                suppressDefenderBonus = 1;
            }
        }
        if (Ov002_IsCardActiveAt(defendingPlayer, BATTLE.otherSlot, CYBER_BLADER)) {
            if (Ov002_CountMonsters(1 - defendingPlayer) == 2) {
                halves.defender--;
            }
        }
        flags = SLOT(defendingPlayer, BATTLE.otherSlot).flags;
        faceUp = SLOT(defendingPlayer, BATTLE.otherSlot).faceUp;
        faceUp &= ~((flags >> 6) & 1);
        if (faceUp & ~(((flags >> 1) | (flags >> 2)) & 1)) {
            switch (defender->id) {
            case INJECTION_FAIRY_LILY:
                if ((cached && DUEL.players[defendingPlayer & 1].lifePoints > 2000) ||
                        Ov002_SlotHasEffectValue(
                                defendingPlayer, BATTLE.otherSlot, defender->id, 1)) {
                    otherAttackBonus += 3000;
                }
                break;
            case KINETIC_SOLDIER:
                if ((cached && attacker->type == 15) ||
                        Ov002_SlotHasEffect(defendingPlayer, BATTLE.otherSlot, defender->id)) {
                    otherAttackBonus += 2000;
                    otherDefenceBonus += 2000;
                }
                break;
            case 0x14cc:
                if ((cached && attacker->type &&
                            attacker->type == SLOT(defendingPlayer, BATTLE.otherSlot).counter) ||
                        Ov002_SlotHasEffect(defendingPlayer, BATTLE.otherSlot, defender->id)) {
                    otherAttackBonus += 1000;
                }
                break;
            case 0x1643:
                if (!BATTLE.direct) {
                    otherAttackBonus += stats[attackingPlayer].baseAttack;
                }
                break;
            case BLACK_STEGO:
                if (cached) {
                    defender->mode = 1;
                }
                break;
            }
            if (cached && !(DUEL.flags & 1)) {
                int adjustment = Ov002_GetBattleStatModifier(defender->id, 0);
                if (adjustment != -1 && adjustment) {
                    switch (defender->id) {
                    case DARK_ARTIST:
                        defenderBothHalvings++;
                        break;
                    case 0x1621:
                        stats[attackingPlayer].attack += 200 - stats[attackingPlayer].baseAttack;
                        break;
                    default:
                        otherAttackBonus += adjustment;
                        break;
                    }
                }
            }
        }
        otherAttackBonus +=
                Ov002_SumSlotEffectValues(defendingPlayer, BATTLE.otherSlot, COVERING_FIRE);
        if (Card_IsInSet1A90(attacker->id)) {
            int adjustment = Ov002_CountCounters1A90(defendingPlayer, BATTLE.otherSlot);
            adjustment = adjustment * Ov002_CountEnabledMonsters1A90() * 300;
            otherAttackBonus -= adjustment;
            otherDefenceBonus -= adjustment;
        }
        for (i = 0; i < -halves.defender; i++) {
            otherAttackBonus <<= 1;
        }
        for (i = 0; i < halves.defender; i++) {
            otherAttackBonus = (otherAttackBonus + 1) >> 1;
        }
        for (i = 0; i < defenderBothHalvings; i++) {
            otherDefenceBonus = (otherDefenceBonus + 1) >> 1;
        }
        if (suppressDefenderBonus) {
            otherAttackBonus = 0;
        }
        stats[1 - attackingPlayer].attack += bonusSign * otherAttackBonus;
        stats[1 - attackingPlayer].defense += bonusSign * otherDefenceBonus;
        halfAttackSources =
                Ov002_CountEffectiveSlotLinksById(attackingPlayer, BATTLE.slot, METALMORPH);
        halfAttackSources += Ov002_IsCardActiveAt(attackingPlayer, BATTLE.slot, 0x1ac8);
        heroBoost = 0;
        {
            int adjustment = halfAttackSources * ((stats[1 - attackingPlayer].attack + 1) >> 1);
            for (i = 0; i < -halves.attacker; i++) {
                adjustment <<= 1;
            }
            for (i = 0; i < halves.attacker; i++) {
                adjustment = (adjustment + 1) >> 1;
            }
            stats[attackingPlayer].attack += adjustment;
        }
        if (apply > 1) {
            head = SLOT(attackingPlayer, BATTLE.slot).chain;
            if (head) {
                do {
                    node = &DUEL.nodes[head];
                    head = node->next;
                    if (node->kind == 10) {
                        int sourcePlayer = node->source & 0xff,
                            sourceSlot = (node->source >> 8) & 0xff;
                        if (Ov002_IsCardActiveAt(sourcePlayer, sourceSlot, METALMORPH)) {
                            Ov002_QueueCardActivation(sourcePlayer, sourceSlot,
                                    COPY(SLOT(sourcePlayer, sourceSlot).card));
                        }
                    }
                } while (head);
            }
        }
        if (Card_IsElementalHero(attacker->id)) {
            int immunity = Ov002_GetSpellImmunityMask(attackingPlayer, BATTLE.slot);
            if (Ov002_CountActiveCardsExceptSides(SKYSCRAPER, attackingPlayer, immunity)) {
                heroBoost = 1;
            }
        }
        if (Card_IsDestinyHero(attacker->id)) {
            int immunity = Ov002_GetSpellImmunityMask(attackingPlayer, BATTLE.slot);
            if (Ov002_CountActiveCardsExceptSides(DARK_CITY, attackingPlayer, immunity)) {
                heroBoost = 1;
            }
        }
        if (heroBoost && stats[attackingPlayer].attack < stats[1 - attackingPlayer].attack) {
            int adjustment = 1000;
            for (i = 0; i < -halves.attacker; i++) {
                adjustment <<= 1;
            }
            for (i = 0; i < halves.attacker; i++) {
                adjustment = (adjustment + 1) >> 1;
            }
            stats[attackingPlayer].attack += bonusSign * adjustment;
            heroBoost = 0;
        }
        {
            int adjustment = Ov002_CountEnabledSlotLinksById(
                    defendingPlayer, BATTLE.otherSlot, BUSTER_RANCHER);
            if (adjustment) {
                if (stats[1 - attackingPlayer].attack > 1000) {
                    if (apply) {
                        Ov002_DestroyMatchingEquips(
                                defendingPlayer, BATTLE.otherSlot, BUSTER_RANCHER, 1);
                    }
                } else if ((attacker->mode ? stats[attackingPlayer].defense
                                           : stats[attackingPlayer].attack) >= 2500) {
                    if (adjustment > 1 && apply) {
                        Ov002_DestroyMatchingEquips(
                                defendingPlayer, BATTLE.otherSlot, BUSTER_RANCHER, 0);
                    }
                    if (Ov002_CountEffectiveSlotLinksById(
                                defendingPlayer, BATTLE.otherSlot, BUSTER_RANCHER)) {
                        int reflectedBonus;
                        adjustment = 2500;
                        for (i = 0; i < -halves.defender; i++) {
                            adjustment <<= 1;
                        }
                        for (i = 0; i < halves.defender; i++) {
                            adjustment = (adjustment + 1) >> 1;
                        }
                        stats[1 - attackingPlayer].attack += bonusSign * adjustment;
                        reflectedBonus = ((adjustment + 1) >> 1) * halfAttackSources;
                        for (i = 0; i < -halves.attacker; i++) {
                            reflectedBonus <<= 1;
                        }
                        for (i = 0; i < halves.attacker; i++) {
                            reflectedBonus = (reflectedBonus + 1) >> 1;
                        }
                        stats[attackingPlayer].attack += bonusSign * reflectedBonus;
                    }
                }
            }
        }
        if (heroBoost && stats[attackingPlayer].attack < stats[1 - attackingPlayer].attack) {
            int adjustment = 1000;
            for (i = 0; i < -halves.attacker; i++) {
                adjustment <<= 1;
            }
            for (i = 0; i < halves.attacker; i++) {
                adjustment = (adjustment + 1) >> 1;
            }
            stats[attackingPlayer].attack += bonusSign * adjustment;
        }
        {
            int adjustment =
                    Ov002_CountEnabledSlotLinksById(attackingPlayer, BATTLE.slot, BUSTER_RANCHER);
            if (adjustment) {
                if (stats[attackingPlayer].attack > 1000) {
                    if (apply) {
                        Ov002_DestroyMatchingEquips(
                                attackingPlayer, BATTLE.slot, BUSTER_RANCHER, 1);
                    }
                } else if ((defender->mode ? stats[1 - attackingPlayer].defense
                                           : stats[1 - attackingPlayer].attack) >= 2500) {
                    if (adjustment > 1 && apply) {
                        Ov002_DestroyMatchingEquips(
                                attackingPlayer, BATTLE.slot, BUSTER_RANCHER, 0);
                    }
                    if (Ov002_CountEffectiveSlotLinksById(
                                attackingPlayer, BATTLE.slot, BUSTER_RANCHER)) {
                        adjustment = 2500;
                        for (i = 0; i < -halves.attacker; i++) {
                            adjustment <<= 1;
                        }
                        for (i = 0; i < halves.attacker; i++) {
                            adjustment = (adjustment + 1) >> 1;
                        }
                        stats[attackingPlayer].attack += bonusSign * adjustment;
                    }
                }
            }
        }
    }
    if (stats[attackingPlayer].attack >= 1300 && apply) {
        Ov002_DestroyMatchingEquips(attackingPlayer, BATTLE.slot, HEART_OF_CLEAR_WATER, 1);
    }
    if (!BATTLE.direct && stats[1 - attackingPlayer].attack >= 1300 && apply) {
        Ov002_DestroyMatchingEquips(defendingPlayer, BATTLE.otherSlot, HEART_OF_CLEAR_WATER, 1);
    }
    /* The first two stat words hold base attack and defence. */
    for (i = 0; i < 2; i++) {
        BATTLE.sides[i].unk14 = stats[i].baseAttack < 0 ? 0 : stats[i].baseAttack;
        BATTLE.sides[i].unk18 = stats[i].baseDefense < 0 ? 0 : stats[i].baseDefense;
        BATTLE.sides[i].atk = stats[i].attack < 0 ? 0 : stats[i].attack;
        BATTLE.sides[i].def = stats[i].defense < 0 ? 0 : stats[i].defense;
        if (apply && !cached && DUEL_INFO.localPlayer == BATTLE.sides[i].player) {
            Ov002_UpdateDuelRecordMax(0, stats[i].attack);
        }
    }
}
