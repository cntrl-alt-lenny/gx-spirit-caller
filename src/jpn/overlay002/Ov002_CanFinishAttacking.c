#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_IsBattlePhaseSkipped(int player);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_HasAttackOption(int player, int slot, int mode);
extern int Ov002_CanAttack(int player, int slot, int mode);
extern int Ov002_CanAttackMonster(int player, int slot, int targetPlayer, int targetSlot,
        int checkRestrictions);

/* 0 while a card still forces one of the player's monsters to attack, 1 otherwise. */
int Ov002_CanFinishAttacking(int player) {
    int attacker, target;
    int opponent;
    char *row;
    if (TURN.phase != BATTLE_PHASE) {
        if (Ov002_CanStillEnterBattlePhase(player) == 0) {
            return 1;
        }
    }
    if (Ov002_IsBattlePhaseSkipped(player) != 0) {
        return 1;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION) != 0) {
        int effectValue;
        opponent = 1 - player;
        effectValue = Ov002_GetSlotEffectValue(opponent, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION);
        switch (effectValue) {
        case -1:
        case 1:
            for (attacker = 0; attacker < MONSTER_SLOTS; attacker++) {
                if (Ov002_CanAttack(player, attacker, 1) != 0) {
                    for (target = 0; target <= LAST_MONSTER_SLOT; target++) {
                        if (Ov002_CanAttackMonster(player, attacker, opponent, target, 1) != 0) {
                            return 0;
                        }
                    }
                }
            }
            break;
        case 0:
            break;
        }
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, STAUNCH_DEFENDER) != 0 ||
            Ov002_SlotHasEffect(player, PLAYER_EFFECTS, AMAZONESS_ARCHERS) != 0 ||
            Ov002_CountActiveCards(0x1443) != 0) {
        for (attacker = 0; attacker < MONSTER_SLOTS; attacker++) {
            if (Ov002_HasAttackOption(player, attacker, 1) != 0) {
                return 0;
            }
        }
    }
    for (attacker = 0; attacker < MONSTER_SLOTS; attacker++) {
        if (Ov002_IsCardActiveAt(player, attacker, BERSERK_GORILLA) != 0) {
            if (Ov002_HasAttackOption(player, attacker, 1) != 0) {
                return 0;
            }
        }
    }
    row = ROW_BYTES(player);
    opponent = 1 - player;
    for (attacker = 0; attacker < MONSTER_SLOTS; attacker++, row += sizeof(Ov002Slot)) {
        if (Ov002_IsCardActiveAt(player, attacker, ULTIMATE_TYRANNO) != 0 &&
                CURSOR_SLOT(row).counter != 0) {
            if (Ov002_CanAttack(player, attacker, 1) != 0) {
                for (target = 0; target <= LAST_MONSTER_SLOT; target++) {
                    if (Ov002_CanAttackMonster(player, attacker, opponent, target, 1) != 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
