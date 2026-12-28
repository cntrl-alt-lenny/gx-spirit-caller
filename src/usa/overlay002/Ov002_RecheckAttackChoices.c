#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include <runtime/string.h>

extern int Ov002_CanAttack(int player, int slot, int mode);
extern int Ov002_HasAttackOption(int player, int slot, int mode);
extern int Ov002_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int Ov002_GetDirectAttackEffectMode(int player, int slot, int includeOwn);
extern int Ov002_CanAttackMonster(int player, int slot, int targetPlayer, int targetSlot,
        int checkRestrictions);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_QueueCommand(u16 command, u16 first, u16 second, u16 third);
extern int Ov002_StartScreenCommand(int command, int args, int second, int third);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

/* Return 1 if the current step must stop. Keep the attacker for a replay only
 * if it is still the same copy and has a legal attack. */
int Ov002_RecheckAttackChoices(void) {
    AttackSnapshot current;
    int replay = 0;

    Ov002_SaveAttackChoices(&current);
    if (BATTLE.snapshot.attackerCopy != current.attackerCopy ||
        BATTLE.snapshot.attackerCount != current.attackerCount) {
        BATTLE.direct = 0;
        DUEL.battleStepState = 0;
        DUEL.battleStep = CHOOSE_ATTACKER;
        return 1;
    }
    if (Ov002_CanAttack(BATTLE.player, BATTLE.slot, 0) == 0) {
        replay = 1;
    }
    if (memcmp(&gOv002_AttackSnapshot, &current, sizeof(current)) != 0) {
        replay = 1;
    }
    if (BATTLE.direct != 0) {
        if (Ov002_CanAttackDirectlyWithoutBlockers(BATTLE.player, BATTLE.slot) == 0) {
            if (Ov002_GetDirectAttackEffectMode(BATTLE.player, BATTLE.slot, 1) == 0) {
                replay = 1;
            }
        }
    } else {
        if (Ov002_CanAttackMonster(BATTLE.player, BATTLE.slot, BATTLE.other,
                                BATTLE.otherSlot, 0) == 0) {
            replay = 1;
        }
    }
    if (Ov002_SlotHasEffect(BATTLE.other, PLAYER_EFFECTS, EARTHBOUND_SPIRITS_INVITATION) != 0) {
        replay = 1;
    }
    if (replay != 0) {
        if (Ov002_HasAttackOption(BATTLE.player, BATTLE.slot, 0) == 0) {
            Ov002_QueueCommand((u16)((BATTLE.player ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_SET_ATTACK_USED),
                                (u16)BATTLE.slot, 1, 0);
            BATTLE.direct = 0;
            DUEL.battleStepState = 0;
            DUEL.battleStep = CHOOSE_ATTACKER;
            return 1;
        } else {
            BATTLE.direct = 0;
            DUEL.battleStepState = 0;
            DUEL.battleStep = CHOOSE_TARGET;
            BATTLE.replay = 1;
            Ov002_StartScreenCommand(SCREEN_CHOOSE_TARGET, BATTLE.slot, 1 - BATTLE.player, -1);
            Ov002_QueueSetSlotFlag(BATTLE.player, BATTLE.slot, 0x15, 1);
            return 1;
        }
    }
    return 0;
}
