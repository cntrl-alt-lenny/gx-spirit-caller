#include "../game/ov002_battle.h"
#include "game/card_ids.h"

#define MSG_SKIP_BATTLE 0x136

extern int Ov002_IsBattlePhaseSkipped(int player); /* Whether the Battle Phase is skipped. */
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_QueueCommand(u16 command, u16 first, u16 second, u16 third);
extern int Ov002_GetCurrentTurnEffectValue(int player, int slot, int effectId);
extern void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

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
