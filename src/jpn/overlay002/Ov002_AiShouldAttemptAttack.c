#include "../game/ov002_prediction.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanChangeBattlePosition(int player, int slot);
extern int Ov002_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int Ov002_AiChooseSlotPosition(int player, int slot);
extern int Ov002_AiGetHighestCachedAttackExcept(int player, int exclude, int checkRestrictions);

int Ov002_AiShouldAttemptAttack(int player, int attacker, int target, int checkCost) {
    int direct = target > LAST_MONSTER_SLOT;
    int opponent = 1 - player;
    int minimumDamage;

    if (!((DUEL.players[player & 1].slots[attacker].flags >> 6) & 1)) {
        switch (Ov002_GetSlotCardId(player, attacker)) {
        case JIRAI_GUMO:
            if (!Ov002_CanAttackDirectlyWithoutBlockers(player, attacker) || CACHED_ATTACK(player,
                    attacker) < DUEL.players[opponent & 1].lifePoints) {
                if (checkCost && DUEL.players[player & 1].lifePoints > 4000) {
                    return 0;
                }
            }
            break;
        case PANTHER_WARRIOR:
        case INSECT_QUEEN:
            if (checkCost) {
                int i;
                int attack = CACHED_ATTACK(player, attacker);
                int hasWeaker = 0;
                Ov002Slot *slot = DUEL.players[player & 1].slots;
                Ov002WorkspaceAttack *row = (Ov002WorkspaceAttack *)AI_ROW(player);
                for (i = 0; i < MONSTER_SLOTS; i++, slot++, row++) {
                    if (slot->card.id && row->value < attack) {
                        hasWeaker = 1;
                    }
                }
                if (!hasWeaker) {
                    return 0;
                }
            }
            break;
        case GOBLIN_ATTACK_FORCE:
        case TOON_GOBLIN_ATTACK_FORCE:
        case GIANT_ORC:
        case 0x1912:
        case 0x1915:
            if (!direct) {
                if (DUEL.players[opponent & 1].slots[target].battlePosition) {
                    if (CACHED_DEFENCE(opponent, target) < 1900) {
                        return 0;
                    }
                } else {
                    int otherAttack = CACHED_ATTACK(opponent, target);
                    if (otherAttack > 1000 && otherAttack < 1900) {
                        return 0;
                    }
                }
            }
            break;
        case INJECTION_FAIRY_LILY:
            if (DUEL.players[opponent & 1].slots[target].battlePosition) {
                return 0;
            }
            if (DUEL.players[player & 1].lifePoints <= 2000) {
                return 0;
            }
            break;
        case 0x14d7:
            if (DUEL.players[opponent & 1].slots[target].battlePosition) {
                return 0;
            }
            break;
        case RAGING_FLAME_SPRITE:
            if (direct) {
                return 1;
            }
            break;
        case BERSERK_GORILLA:
            return 1;
        }
    }
    minimumDamage = DUEL.players[player & 1].lifePoints;
    if (minimumDamage >= 300) {
        minimumDamage = 300;
    }
    if (!direct) {
        if (Ov002_GetSlotCardId(opponent, target) == 0x148a && DUEL.players[opponent &
                1].slots[target].faceUp) {
            int i;
            for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                int id = Ov002_GetSlotCardId(opponent, i);
                if (id) {
                    if (!DUEL.players[opponent & 1].slots[i].faceUp || id != 0x148a) {
                        return 0;
                    }
                }
            }
        }
        if (Ov002_CanChangeBattlePosition(player, attacker) && Ov002_AiChooseSlotPosition(player,
                attacker) == 1) {
            int otherAttack = Ov002_AiGetHighestCachedAttackExcept(opponent, target, 1);
            if (CACHED_ATTACK(player, attacker) + 1000 <= otherAttack) {
                return 0;
            }
        }
    } else {
        Ov002CachedStat *attacks = gOv002_AiCachedAttacks[player];
        if (attacks[attacker].value >= DUEL.players[opponent & 1].lifePoints) {
            return 1;
        }
        switch (Ov002_GetSlotCardId(player, attacker)) {
        case GOBLIN_ATTACK_FORCE:
        case SPEAR_DRAGON:
        case TOON_GOBLIN_ATTACK_FORCE:
        case GIANT_ORC:
        case 0x1912:
        case 0x1915:
        case 0x1993:
        case SUBMARINEROID:
        case DESTINY_HERO_DASHER:
        case BLACK_STEGO:
            break;
        default:
            if (Ov002_CanChangeBattlePosition(player, attacker)) {
                if (attacks[attacker].value < minimumDamage || attacks[attacker].value +
                        1000 <= Ov002_AiGetHighestCachedAttackExcept(opponent, -1, 1)) {
                    return 0;
                }
            }
            break;
        }
    }
    return 1;
}
