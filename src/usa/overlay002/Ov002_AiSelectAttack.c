#include "../game/ov002_prediction.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountMonstersByPosition(unsigned int side, unsigned int id);
extern int Ov002_HasAttackOption(int player, int slot, int mode);
extern int Ov002_HasPiercingDamage(int player, int slot);
extern int Ov002_AiIsMultipleAttackMonster(int cardId);
extern int Ov002_AiIsRiskyBattleTarget(int id);
extern int Ov002_AiPredictRemovalByEffect(int player, int source, int target);
extern int Ov002_AiEvaluateAttackTargets(int player, int attacker, int checkCost,
        Ov002AttackPrediction *out, int mandatory);
extern void Ov002_CopyDuelBytes(void *destination, const void *source, int size);

/* Chooses the computer's next attack and leaves it in AI_ATTACK; 0 when there is none it wants.
 * mode AI_SIMULATE leaves out some monsters that have attacked; above 0 a rejected attack is taken
 * too. */
int Ov002_AiSelectAttack(int player, int mode) {
    int slots[MONSTER_SLOTS];
    int count;
    int maximiseDamage = 0;
    int i, j, k;
    unsigned int bestKey, key;
    int bestIndex, swap;
    int score, attack;
    Ov002Slot *target;
    int slot;

    AI_STATE.acceptable = 0;
    AI_STATE.direct = 0;
    AI_STATE.damageTaken = 0;
    AI_STATE.damage = 0;
    AI_STATE.removeAttacker = 0;
    AI_STATE.removeTarget = 0;
    count = 0;
    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (!Ov002_HasAttackOption(player, i, 1)) {
            continue;
        }
        /* bit 22: SLOT_ATTACK_USED */
        if (mode < 0 && ((SLOT(player, i).flags >> 22) & 1)) {
            unsigned int flags, faceUp;
            int id;

            if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION)) {
                continue;
            }
            if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, FEATHER_SHOT)) {
                continue;
            }
            flags = SLOT(player, i).flags;
            faceUp = SLOT(player, i).faceUp;
            faceUp &= ~((flags >> 6) & 1);
            if (faceUp & ~(((flags >> 1) | (flags >> 2)) & 1)) {
                id = Ov002_GetSlotCardId(player, i);
                if (Ov002_AiIsMultipleAttackMonster(id)) {
                    switch (id) {
                    case ULTIMATE_TYRANNO:
                        if (SLOT(player, i).counter) {
                            continue;
                        }
                        break;
                    default:
                        continue;
                    }
                }
            }
        }
        slots[count] = i;
        count++;
    }
    if (!count) {
        return 0;
    }
    /* Lower keys go first. Piercing reverses the attack tie-break. */
    for (i = 0; i < count - 1; i++) {
        bestIndex = i;
        bestKey = 0xffffffff;
        for (j = i; j < count; j++) {
            slot = slots[j];
            attack = AI_CACHED(AI_ROW(player), slot, AI_STAT_ATTACK);
            score = 10;
            if (attack >= 0xffff) {
                attack = 0xffff;
            }
            if (!((SLOT(player, slot).flags >> 6) & 1)) {
                switch (Ov002_GetSlotCardId(player, slot)) {
                case ASURA_PRIEST:
                case 0x1644:
                case 0x186c:
                case ELEMENTAL_HERO_WILDEDGE:
                case 0x19c1:
                case CHIMERATECH_OVERDRAGON:
                    score -= 5;
                    break;
                case TIMEATER:
                case MYSTICAL_BEAST_SERKET:
                case TYRANT_DRAGON:
                case 0x1520:
                case 0x1529:
                case 0x158f:
                case 0x1592:
                case 0x15dc:
                case SHINATO_KING_OF_A_HIGHER_PLANE:
                case 0x164d:
                case INFERNO:
                case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
                case 0x1704:
                case 0x170b:
                case 0x172a:
                case 0x172b:
                case 0x174a:
                case 0x174b:
                case 0x1791:
                case 0x1792:
                case 0x17c7:
                case 0x17c8:
                case HORUS_THE_BLACK_FLAME_DRAGON_LV4:
                case HORUS_THE_BLACK_FLAME_DRAGON_LV6:
                case MYSTIC_SWORDSMAN_LV2:
                case MYSTIC_SWORDSMAN_LV4:
                case ARMED_DRAGON_LV5:
                case ELEMENT_DRAGON:
                case 0x1826:
                case 0x1861:
                case 0x18ae:
                case ELEMENTAL_HERO_FLAME_WINGMAN:
                case 0x193b:
                case ELEMENTAL_HERO_SHINING_FLARE_WINGMAN:
                case HYDROGEDDON:
                case ELEMENTAL_HERO_STEAM_HEALER:
                case HAMON_LORD_OF_STRIKING_THUNDER:
                case 0x19d3:
                case RUIN_QUEEN_OF_OBLIVION:
                case HELIOS_TRIS_MEGISTUS:
                case 0x1a23:
                case 0x1a93:
                case 0x1a95:
                    if (Ov002_CountMonsters((1 - player))) {
                        score -= 2;
                    }
                    break;
                case SASUKE_SAMURAI:
                case 0x15e0:
                case 0x1752:
                case NINJA_GRANDMASTER_SASUKE:
                case MYSTIC_SWORDSMAN_LV6:
                case SASUKE_SAMURAI_4:
                case DRILLROID:
                case 0x1963:
                case 0x19c2:
                    for (k = 0, target = DUEL.players[(1 - player) & 1].slots; k < MONSTER_SLOTS;
                            target++, k++) {
                        if (target->card.id && Ov002_AiPredictRemovalByEffect(player, slot, k)) {
                            score--;
                            break;
                        }
                    }
                    break;
                case CYBER_BLADER:
                    if (Ov002_CountMonsters((1 - player)) == 2) {
                        if (Ov002_CountMonstersByPosition((1 - player), 0)) {
                            score -= 2;
                        }
                    }
                    break;
                case ZOMBYRA_THE_DARK:
                    score--;
                    break;
                case DARK_ELF:
                case PANTHER_WARRIOR:
                case INSECT_QUEEN:
                case 0x18a4:
                    score++;
                    break;
                }
            }
            if (Ov002_HasPiercingDamage(player, slot)) {
                score -= 3;
                attack = 0xffff - attack;
            }
            key = (unsigned short)attack | ((unsigned)(unsigned short)score << 16);
            if (key < bestKey) {
                bestIndex = j;
                bestKey = key;
            }
        }
        swap = slots[i];
        slots[i] = slots[bestIndex];
        slots[bestIndex] = swap;
    }
    if (Ov002_CountActiveCards(THE_DARK_DOOR)) {
        maximiseDamage = 1;
    }
    {
        /* the opponent's monsters, by position; those in attack position by risk */
        int defending = 0, safeTargets = 0, riskyTargets = 0;

        for (i = 0; i < MONSTER_SLOTS; i++) {
            if (SLOT(1 - player, i).card.id) {
                if (SLOT(1 - player, i).battlePosition) {
                    defending++;
                } else if (!Ov002_AiIsRiskyBattleTarget(SLOT(1 - player, i).card.id)) {
                    safeTargets++;
                } else {
                    riskyTargets++;
                }
            }
        }
        if (defending && safeTargets == 1 && riskyTargets == 0) {
            maximiseDamage = 1;
        }
    }
    {
        Ov002AttackPrediction candidate;

        for (i = 0; i < count; i++) {
            if (Ov002_AiEvaluateAttackTargets(player, slots[i], 1, &candidate, 0)) {
                if (!AI_STATE.acceptable ||candidate.damageDealt > AI_STATE.damage) {
                    Ov002_CopyDuelBytes(&AI_ATTACK, &candidate, sizeof(Ov002AttackPrediction));
                    if (!maximiseDamage) {
                        return 1;
                    }
                }
            }
        }
    }
    if (maximiseDamage && AI_STATE.acceptable) {
        return 1;
    }
    /* A mandatory attack can use a target that was rejected on the first pass. */
    if (mode > 0) {
        for (i = count - 1; i >= 0; i--) {
            Ov002AttackPrediction fallback;

            if (Ov002_AiEvaluateAttackTargets(player, slots[i], 1, &fallback, 1)) {
                Ov002_CopyDuelBytes(&AI_ATTACK, &fallback, sizeof(Ov002AttackPrediction));
                return 1;
            }
        }
    }
    return 0;
}
