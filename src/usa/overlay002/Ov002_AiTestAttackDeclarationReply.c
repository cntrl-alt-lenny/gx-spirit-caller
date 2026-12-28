#include "../game/ov002_battle.h"
#include "../game/ov002_ai.h"
#include "game/ov002_ai_cards.h"

struct Field { u16 value; char pad[18]; };
struct Rows { struct Field cards[12]; char pad[1912]; };
struct Count { unsigned value; char pad[2148]; };
extern struct Count gOv002_HandCounts[], gOv002_Duel_PlayerFlags[];
extern struct Rows gOv002_Duel_BattlePosition[];
extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int id);
extern int Card_IsFusion(int id);
extern int Card_IsElementalHero(int id);
extern int Card_GetFlipKind(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountSlotMatches(int player, int cardId);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int Ov002_CountMonstersWithFilters(int side, int x, int y);
extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountInHandAtOrAboveLevel(int player, int level);
extern int Ov002_GetSlotAttack(int player, int slot), Ov002_GetSlotDefense(int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_FindExtremeMonsterStat(Ov002Effect *effect, unsigned short *out);
/* This dispatcher forwards the integer player to its handler. */
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern int Ov002_AiGetHighestEligibleAttack(int player, int skipSlot, int mode);
extern int Ov002_AiRateLifeGain(int player);
extern int Ov002_AiChooseOneListCard(int player, int effectId, int filter);
extern int Ov002_AiCompareBoards(int player);
extern int Ov002_AiGetHighestPositionStat(int player);
extern int Ov002_AiGetBestMonsterStat(int viewer, int player, int skipSlot, int useAttack,
        int useDefence);
extern int Ov002_AiAtRiskOfLethalAttack(int player);
extern int Ov002_AiHasListableCards(Ov002Effect *effect, Ov002Effect *previous);
#define LIFE(p) DUEL.players[(p) & 1].lifePoints
#define ID(p, i) SLOT(p, i).card.id
#define POSITION_AT(p, i) gOv002_Duel_BattlePosition[(p)&1].cards[i].value
#define FACE_UP_AT(p, i) ((struct Rows *)gOv002_Duel_SlotActive)[(p) & 1].cards[i].value

int Ov002_AiTestAttackDeclarationReply(Ov002Effect *effect, Ov002Effect *previous) {
    int side, targetSlot, attack, player, defense, direct, attackerSlot, target;
    int i;
    u16 buf;
    u16 eventOffset = (u16)(effect->event + (0x10000 - EVENT_ATTACK));

    if (eventOffset <= EVENT_REPLY - EVENT_ATTACK) {
        side = effect->player;
        targetSlot = BATTLE.otherSlot;
        player = BATTLE.player;
        attackerSlot = BATTLE.slot;
        target = BATTLE.other;
        direct = targetSlot >= MONSTER_SLOTS ? 1 : 0;
        attack = Ov002_GetSlotAttack(player, attackerSlot);
        defense = direct ? 0 : POSITION_AT(target, targetSlot) ? Ov002_GetSlotDefense(target,
                targetSlot) : Ov002_GetSlotAttack(target, targetSlot);
        switch (effect->id) {
        case WIDESPREAD_RUIN:
            if (Ov002_FindExtremeMonsterStat(effect, &buf) < 0) {
                return 0;
            }
            if (Ov002_IsSlotUnaffectedByEffect(effect, buf & 255, (buf >> 8) & 255) != 0) {
                return 0;
            }
            return player == 1 - effect->player;
        case MAGICAL_ARM_SHIELD:
        case JAM_DEFENDER:
        case 0x143b:
        case BLAST_HELD_BY_A_TRIBUTE:
        case ORDEAL_OF_A_TRAVELER:
        case MONSTER_RELIEF:
        case 0x15f5:
        case DARK_MIRROR_FORCE:
        case SPIRIT_BARRIER:
        case D_SHIELD:
        case D_COUNTER:
            return player == 1 - effect->player;
        case DES_COUNTERBLOW:
            if (direct) {
                if (player == 1 - effect->player) {
                    return 1;
                }
            }
            return 0;
        case CALAMITY_OF_THE_WICKED: {
            int n = Ov002_CountSpellsAndTraps(1 - effect->player);
            return n >= Ov002_CountSpellsAndTraps(effect->player);
        }
        case COMPULSORY_EVACUATION_DEVICE:
            if (player == 1 - effect->player) {
                int id = ID(player, attackerSlot);
                if ((int)Card_GetLevel(id) > 4 || Card_IsSpecialSummonOnly(id) != 0) {
                    return 1;
                }
                if (direct) {
                    if (attack >= LIFE(side)) {
                        return 1;
                    }
                }
            }
            return 0;
        case SHIFT: {
            if (player == 1 - side && !direct) {
                if (attack >= defense) {
                    for (i = 0; i < MONSTER_SLOTS; i++) {
                        if (i != targetSlot && ID(side, i) != 0 && SLOT(side,
                                i).battlePosition == 0) {
                            if (Ov002_GetSlotAttack(side, i) > attack) {
                                return 1;
                            }
                        }
                    }
                }
            }
            return 0;
        }
        case MONSTER_RECOVERY:
            if (player == 1 - side && !direct) {
                if (attack >= defense) {
                    if (attack >= LIFE(side)) {
                        return 0;
                    }
                    if (FACE_UP_AT(target, targetSlot) == 0) {
                        return 0;
                    }
                    return Card_GetFlipKind(ID(target, targetSlot)) != 0;
                }
            }
            return 0;
        case DARK_SPIRIT_OF_THE_SILENT: {
            side = 1 - side;
            if (player == side && !direct) {
                if (attack >= defense) {
                    for (i = 0; i < MONSTER_SLOTS; i++) {
                        if (i != attackerSlot && ID(side, i) != 0 && SLOT(side, i).faceUp != 0) {
                            if (Ov002_GetSlotAttack(side, i) < defense) {
                                return 1;
                            }
                        }
                    }
                }
            }
            return 0;
        }
        case WABOKU:
        case MIRROR_FORCE:
        case MIRROR_WALL:
        case FAIRY_BOX:
        case HALLOWED_LIFE_BARRIER:
        case BUBBLE_SHUFFLE:
        case 0x1aac:
        case 0x1b2c:
            if (player == 1 - side) {
                if (!direct) {
                    if (attack >= defense) {
                        return 1;
                    }
                } else {
                    if (attack >= LIFE(side)) {
                        return 1;
                    }
                    if (attack >= 0x5dc) {
                        return 1;
                    }
                    Ov002_CountMonstersWithFilters(1 - side, 1, 1);
                    return 1;
                }
                if (Ov002_AiAtRiskOfLethalAttack(side) != 0) {
                    return 1;
                }
            }
            return 0;
        case THE_FLUTE_OF_SUMMONING_KURIBOH:
            if (Ov002_AiHasListableCards(effect, previous) == 0) {
                return 0;
            }
            if (player == 1 - side) {
                if (direct) {
                    if (attack >= LIFE(side)) {
                        return 1;
                    }
                    if (attack >= 2000) {
                        return 1;
                    }
                }
            }
        case TRANSCENDENT_WINGS:
            if (player == 1 - side) {
                return Ov002_CountMonstersWithFilters(1 - side, 0, 1) > 1;
            }
            return 0;
        case DE_FUSION:
            if (player == 1 - side) {
                if (Card_IsFusion(ID(player, attackerSlot)) != 0) {
                    return 1;
                }
            }
            return 0;
        case HERO_BARRIER:
            if (Ov002_CountFaceUpMonstersWhere(side, Card_IsElementalHero) == 0) {
                return 0;
            }
        case NEGATE_ATTACK:
            if (player == 1 - side) {
                if (direct) {
                    return 1;
                }
                if (attack >= defense) {
                    return 1;
                }
                if (previous != 0) {
                    if (1 - side == previous->player) {
                        return 1;
                    }
                }
            }
            return 0;
        case MAGIC_CYLINDER:
            if (player == 1 - side) {
                if (attack >= LIFE(1 - side)) {
                    return 1;
                }
                if (direct) {
                    if (attack >= LIFE(side)) {
                        return 1;
                    }
                }
                if (attack < Ov002_AiGetHighestEligibleAttack(1 - side, attackerSlot, 1)) {
                    return 0;
                }
                if (attack >= 1500) {
                    return 1;
                }
                if (!direct) {
                    if (attack >= defense) {
                        return 1;
                    }
                }
            }
            return 0;
        case BEGONE_KNAVE:
            if (player == 1 - side) {
                if (direct) {
                    return 1;
                }
                if (attack > defense) {
                    if (POSITION_AT(target, targetSlot) == 0) {
                        return 1;
                    }
                }
            }
            return 0;
        case DIMENSION_WALL: {
            int damage;
            if (player == 1 - side) {
                damage = attack - defense;
                if (!direct) {
                    if (POSITION_AT(target, targetSlot) != 0) {
                        return 0;
                    }
                }
                if (damage >= LIFE(1 - side)) {
                    return 1;
                }
                if (damage >= LIFE(side)) {
                    return 1;
                }
                if (damage >= 1500) {
                    return 1;
                }
            }
            return 0;
        }
        case ENCHANTED_JAVELIN:
        case DRAINING_SHIELD:
            if (Ov002_AiRateLifeGain(side) == 0) {
                return 0;
            }
        case SPELLBINDING_CIRCLE:
        case SHADOW_SPELL:
        case NIGHTMARE_WHEEL:
        case SAKURETSU_ARMOR:
            if (player == 1 - side) {
                if (direct) {
                    if (attack >= LIFE(side)) {
                        return 1;
                    }
                }
                if (attack < Ov002_AiGetHighestEligibleAttack(1 - side, attackerSlot, 1)) {
                    return 0;
                }
                return 1;
            }
            return 0;
        case GRAVITY_BIND:
            if (player == 1 - side) {
                return Ov002_GetSlotLevel(player, attackerSlot) >= 4;
            }
            return 0;
        case WALL_OF_REVEALING_LIGHT:
            if (player == 1 - side) {
                if (LIFE(side) > 3000) {
                    if (Ov002_AiGetHighestEligibleAttack(1 - side, -1, 0) <= 3000) {
                        return 1;
                    }
                }
                return 0;
            }
            return 0;
        case BOOK_OF_MOON:
        case SURVIVAL_INSTINCT:
            if (player == 1 - side) {
                if (direct) {
                    if (attack >= LIFE(side)) {
                        return 1;
                    }
                }
            }
            return 0;
        case CALL_OF_THE_HAUNTED:
            if (player == 1 - side) {
                if (direct) {
                    if (Ov002_CountMonsters(effect->player) == 0) {
                        if (LIFE(effect->player) <= attack) {
                            return 1;
                        }
                        Ov002_AiChooseOneListCard(side, effect->id, 0);
                        if (Card_GetAttack(Ov002_GetChosenListCard()->id) >= attack) {
                            return 1;
                        }
                    }
                }
            }
            return 0;
        case SCAPEGOAT:
            if (Ov002_CountActiveCardsOf(1 - side, KING_TIGER_WANGHU, -1) != 0) {
                return 0;
            }
        case METAL_REFLECT_SLIME:
        case ARCHFIEND_S_ROAR:
        case SOUL_RESURRECTION:
            if (player == 1 - side) {
                if (direct) {
                    if (Ov002_CountMonsters(effect->player) == 0) {
                        return 1;
                    }
                }
            }
            return 0;
        case MAGICAL_HATS:
            if (player == 1 - side && !direct) {
                int id = ID(target, targetSlot);
                if (Ov002_CountListableCards(side, effect->id, 0) < 2) {
                    return 0;
                }
                if (Card_GetFlipKind(id) != 0) {
                    return FACE_UP_AT(target, targetSlot);
                }
                if (attack >= defense) {
                    if (defense >= 1800) {
                        return 1;
                    }
                    if (Ov002_CountSlotMatches(side, ULTIMATE_OFFERING) != 0) {
                        for (i = 0; i < gOv002_HandCounts[effect->player & 1].value; i++) {
                            switch (DUEL.players[effect->player & 1].hand[i].id) {
                            case OBELISK_THE_TORMENTOR:
                            case SLIFER_THE_SKY_DRAGON:
                            case THE_WINGED_DRAGON_OF_RA:
                            case MOISTURE_CREATURE:
                            case GILFORD_THE_LIGHTNING:
                            case DARK_DREADROUTE:
                                return 1;
                            }
                        }
                    }
                }
            }
            return 0;
        case KUNAI_WITH_CHAIN:
            if (player == 1 - side && !direct) {
                if (attack >= defense) {
                    if (Ov002_CountMonstersWithFilters(side, 1, 0) != 0) {
                        return 1;
                    }
                }
            }
            return 0;
        case TOON_DEFENSE:
        case ASTRAL_BARRIER:
            if (player == 1 - side && !direct) {
                if (LIFE(effect->player) <= attack) {
                    return 0;
                }
                if (attack <= defense) {
                    return 0;
                }
                return Ov002_CountInHandAtOrAboveLevel(effect->player, 5) != 0;
            }
            return 0;
        case STAUNCH_DEFENDER: {
            int max;
            int opponent = 1 - side;
            if (Ov002_CountMonstersWithFilters(opponent, 1, 1) < 2) {
                return 0;
            }
            max = Ov002_AiGetBestMonsterStat(side, opponent, -1, 1, 0);
            return max < Ov002_AiGetHighestPositionStat(side);
        }
        case HERO_RING:
            if (!direct && player == 1 - side) {
                if (Ov002_EffectFitsSlot(effect, target, defense) == 0) {
                    return 0;
                }
                return attack >= 1900;
            }
            break;
        case CURSE_OF_ANUBIS:
            if (player == 1 - side) {
                if (attack < defense) {
                    return 0;
                }
                if (Ov002_CountMonstersWithFilters(1 - side, 1, 1) > 1) {
                    return 1;
                }
            }
            break;
        case 0x19b5:
            if (!direct && player == 1 - side) {
                if (Ov002_GetSlotCardId(target, targetSlot) != CYBER_DRAGON) {
                    return 0;
                }
                if (Ov002_CountListableCards(side, effect->id, 0) != 0) {
                    if (attack <= 2800) {
                        if (attack >= defense) {
                            return 1;
                        }
                    }
                    return 0;
                }
                return 0;
            }
            break;
        case GRAND_CONVERGENCE:
            if (player == 1 - side) {
                if ((gOv002_Duel_PlayerFlags[(1 - side) & 1].value >> 17 & 1) == 0) {
                    return 0;
                }
                if (Ov002_AiCompareBoards(side) < 0) {
                    return 1;
                }
            }
            break;
        case AMAZONESS_ARCHERS:
            if (player == 1 - side) {
                if (attack - 500 <= defense) {
                    return 1;
                }
            }
            return 0;
        case HERO_SPIRIT:
            if (player == 1 - side && !direct) {
                if (attack > defense) {
                    return 1;
                }
            }
            return 0;
        case JUSTI_BREAK:
            return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) > 0;
        case EDGE_HAMMER:
            if (player == 1 - side) {
                if (Ov002_GetSlotCardId(target, targetSlot) == ELEMENTAL_HERO_BLADEDGE && !direct) {
                    if (attack > defense) {
                        return 1;
                    }
                }
            }
            return 0;
        }
    }
    return 0;
}
