#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include <runtime/string.h>
#include "../game/ov002_attack.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

#include "../game/ov002_screen_command.h"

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
