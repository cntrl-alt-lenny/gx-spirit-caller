#include "../game/ov002_prediction.h"
#include "../game/ov002_battle.h"
#include "game/ov002_decision_cards.h"

/* BATTLE.sides[player], with the offset added first: indexing does not match for atk. */
#define BATTLE_SIDE(player) \
    (((Ov002Battle *)((char *)&BATTLE + (player) * (int)sizeof(Ov002BattleCard)))->sides[0])

extern void Ov002_ComputeBattleStats(int apply, int cached);
extern void Ov002_ComputeBattleDamage(int apply, int cached);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountCounters1439(int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountMonstersByPosition(u32 side, u32 id);
extern int Ov002_AiPredictRemovalByEffect(int player, int source, int target);
extern int Ov002_AiGetHighestCachedAttackExcept(int player, int exclude, int checkRestrictions);

/* Works out the damage and the monsters lost if source attacks target, and whether the computer
 * should do it. */
void Ov002_AiPredictAttack(int player, int source, int target, int mandatory,
        Ov002AttackPrediction *out) {
    Ov002Battle saved;
    int forceIfMandatory;
    int i;
    u32 flags, faceUp;

    out->direct = target >= MONSTER_SLOTS;
    out->attackerSlot = source;
    out->targetSlot = target;
    out->damageTaken = 0;
    out->damageDealt = 0;
    out->removeAttacker = 0;
    out->removeTarget = 0;
    if (!out->direct) {
        flags = SLOT(player, source).flags;
        faceUp = SLOT(player, source).faceUp;
        if (EFFECT_ACTIVE(faceUp, flags)) {
            if (Ov002_AiPredictRemovalByEffect(player, source, target)) {
                out->acceptable = 1;
                out->removeTarget = 1;
                return;
            }
        }
    }
    /* Run battle calculations on the live workspace, then restore it. */
    saved = BATTLE;
    BATTLE.direct = out->direct;
    BATTLE.player = player;
    BATTLE.slot = source;
    BATTLE.other = (1 - player);
    forceIfMandatory = 0;
    BATTLE.otherSlot = target;
    Ov002_ComputeBattleStats(0, 1);
    i = Ov002_CountActiveCardsOf((1 - player), MIRROR_WALL, -1);
    if (i) {
        do {
            /* Halve the attacker's ATK for each Mirror Wall. */
            BATTLE_SIDE(player).atk /= 2;
        } while (--i);
    }
    Ov002_ComputeBattleDamage(0, 1);
    for (int j = 0; j < 2; ++j) {
        if (player == BATTLE.damage[j].target) {
            out->damageTaken += BATTLE.damage[j].amount;
        } else {
            out->damageDealt += BATTLE.damage[j].amount;
        }
    }
    if (out->direct) {
        out->acceptable = 1;
    } else {
        if (!((SLOT(player, source).flags >> 6) & 1)) {
            switch (Ov002_GetSlotCardId(player, source)) {
            case D_D_WARRIOR:
                out->removeTarget = 1;
                out->removeAttacker = 1;
                break;
            case D_D_WARRIOR_LADY:
            case D_D_ASSAILANT:
                if (out->removeAttacker) {
                    out->removeTarget = 1;
                }
                break;
            case ROCKET_WARRIOR:
                if (!DUEL.players[(1 - player) & 1].slots[target].battlePosition &&
                        Ov002_CountMonstersByPosition(player, 0) > 1) {
                    out->damageDealt += 500;
                }
                break;
            case BERSERK_GORILLA:
                forceIfMandatory = 1;
                break;
            }
        }
        flags = DUEL.players[(1 - player) & 1].slots[target].flags;
        faceUp = DUEL.players[(1 - player) & 1].slots[target].faceUp;
        if (EFFECT_ACTIVE(faceUp, flags)) {
            switch (Ov002_GetSlotCardId((1 - player), target)) {
            case D_D_WARRIOR:
            case D_D_WARRIOR_LADY:
                out->removeTarget = 1;
                out->removeAttacker = 1;
                break;
            case D_D_ASSAILANT:
                if (out->removeTarget) {
                    out->removeAttacker = 1;
                }
                break;
            case REFLECT_BOUNDER:
                if (!DUEL.players[(1 - player) & 1].slots[target].battlePosition) {
                    out->damageTaken += CACHED_ATTACK(player, source);
                    out->removeTarget = 1;
                }
                break;
            }
        }
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, STAUNCH_DEFENDER)) {
            forceIfMandatory = 1;
        }
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, AMAZONESS_ARCHERS)) {
            forceIfMandatory = 1;
        }
        /* The simulation also marks losses from effects such as Getsu Fuhma in unk30. */
        out->removeAttacker |= BATTLE.sides[player].destroy | BATTLE.sides[player].unk30;
        out->removeTarget |= BATTLE.sides[1 - player].destroy | BATTLE.sides[1 - player].unk30;
        out->acceptable = out->damageDealt > 0 || out->removeTarget > out->removeAttacker;
        if (out->removeTarget && out->removeAttacker) {
            if (CACHED_ATTACK(player, source) > CACHED_DEFENCE(player, source)) {
                i = CACHED_LEVEL(player, source);
                if (i <= 4 || i <= CACHED_LEVEL((1 - player), target)) {
                    /* A trade is fine if the highest ATK that is left beats the other player's. */
                    int highestLeft = Ov002_AiGetHighestCachedAttackExcept(player, source, 1);

                    if (highestLeft <= CACHED_ATTACK(player, source) && highestLeft >= 1600) {
                        if (highestLeft >
                                Ov002_AiGetHighestCachedAttackExcept((1 - player), target, 1)) {
                            out->acceptable = 1;
                        }
                    }
                }
            }
        }
        if (!out->removeAttacker && !out->removeTarget && !Ov002_CountActiveCards(SKILL_DRAIN)) {
            if (Ov002_CountEnabledSlotLinksById(player, source, 0x143a)) {
                if (Ov002_CountCounters1439((1 - player), target)) {
                    out->acceptable = 1;
                }
            }
            switch (Ov002_GetSlotCardId((1 - player), target)) {
            case BIG_SHIELD_GARDNA:
                if (Ov002_AiGetHighestCachedAttackExcept(player, source, 1) >= 1000 &&
                        DUEL.players[player & 1].lifePoints > 1000 && out->damageTaken <= 1000) {
                    out->acceptable = 1;
                }
                break;
            case GUARDIAN_SPHINX:
                if (!DUEL.players[(1 - player) & 1].slots[target].faceUp &&
                        DUEL.players[player & 1].lifePoints > 1000 && out->damageTaken <= 1000) {
                    out->acceptable = 1;
                }
                break;
            }
        }
        if (DUEL.players[player & 1].lifePoints <= out->damageTaken) {
            out->acceptable = 0;
        }
        if (mandatory && forceIfMandatory) {
            out->acceptable = 1;
        }
    }
    BATTLE = saved;
}
