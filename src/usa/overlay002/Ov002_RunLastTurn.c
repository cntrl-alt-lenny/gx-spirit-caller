#include "game/ov002_choice_ids.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* A battle already in progress resumes without another phase entry command. */
int Ov002_RunLastTurn(void) {
    int player = DUEL.turnPlayer;
    int attackerSlot, defenderSlot, other;

    switch (DUEL.lastTurnState) {
    case 0:
        DUEL.savedPhase = DUEL.phase;
        DUEL.lastTurnState++;
        return 0;
    case 1:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CanSpecialSummon(player) &&
                Ov002_CountListableCards(player, LAST_TURN, 0)) {
            Ov002_ShowPrompt(player, MSG_SUMMON_MONSTERS);
            DUEL.lastTurnState++;
        } else {
            DUEL.lastTurnState = 8;
        }
        return 0;
    case 2:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, LAST_TURN, 0);
        DUEL.lastTurnState++;
        return 0;
    case 3:
        Ov002_StartSpecialSummon(player, Ov002_GetChosenListCard(), 1, 0, (LAST_TURN << 16));
        DUEL.lastTurnState++;
        return 0;
    case 4:
        if (Ov002_IsBattlePhaseAllowed(player)) {
            attackerSlot = Ov002_FindLastTurnAttacker(player);
            other = 1 - player;
            defenderSlot = Ov002_FindLastTurnDefender(other);
            if (attackerSlot >= 0 && defenderSlot >= 0 &&
                    Ov002_CanAttack(player, attackerSlot, 1) &&
                    Ov002_CanAttackMonster(player, attackerSlot, other, defenderSlot, 1)) {
                DUEL.lastTurnState++;
                return 0;
            }
        }
        return 1;
    case 5:
        if (DUEL.savedPhase == BATTLE_PHASE) {
            DUEL.battleStep = 1;
            DUEL.battleStepState = 0;
        } else {
            DUEL.battleStep = 0;
            DUEL.battleStepState = 0;
        }
        DUEL.lastTurnState++;
        return 0;
    case 6:
        if (Ov002_RunBattleStep(player)) {
            DUEL.lastTurnState++;
        }
        return 0;
    case 7:
        if (DUEL.savedPhase != BATTLE_PHASE) {
            Ov002_QueueCommand((DUEL.savedPhase + DUEL_CMD_ENTER_DRAW_PHASE) |
                                       (player ? DUEL_CMD_PLAYER_BIT : 0),
                    0, 0, 0);
        }
        DUEL.lastTurnState++;
        return 0;
    default:
        return 1;
    }
}
