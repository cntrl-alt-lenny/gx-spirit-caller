#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_events.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

/* Ov002_IsBattlePhaseSkipped  Whether the Battle Phase is skipped. */

#define MSG_SKIP_BATTLE 0x136

/* Start the phase, then consume one pending 0x1a7a effect per call. */
int Ov002_StartBattlePhase(int player) {
    int value;

    switch (DUEL.battleStepState) {
    case 0:
        if (Ov002_IsBattlePhaseSkipped(player)) {
            Ov002_QueueRemoveSlotEffect(player, PLAYER_EFFECTS, FROZEN_SOUL, 1);
            Ov002_ShowPrompt(player, MSG_SKIP_BATTLE);
            DUEL.battleStep = BATTLE_CLEANUP;
            DUEL.battleStepState = 0;
            DUEL.endAfterBattle = 1;
            return 0;
        }
        Ov002_QueueCommand((u16)((player ? SECOND_PLAYER : 0) | DUEL_CMD_RESET_ATTACKS), 1, 0, 0);
        Ov002_QueueCommand((u16)((player ? SECOND_PLAYER : 0) | DUEL_CMD_ENTER_BATTLE_PHASE), 0, 0,
                0);
        DUEL.battleStepState++;
        /* Fall through. */
    case 1:
        value = Ov002_GetCurrentTurnEffectValue(player, PLAYER_EFFECTS, 0x1a7a);
        if (value >= 0) {
            Ov002_QueueUpdateEffectNodeToClear(player, PLAYER_EFFECTS, 0x1a7a, value);
            Ov002_TryTriggerEffect((((u32)player << 31) & 0x80000000) | 0x0a501a7a, 0, value);
            return 0;
        }
        break;
    }
    return 1;
}
