#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_screen.h"
#include "../game/ov002_turn.h"

#include "../game/ov002_screen_command.h"

void Ov002_EnterPhase(int phase) {
    int player = COMMAND_PLAYER;
    if (COMMAND_QUEUE.step == 0) {
        Ov002_StartScreenCommand(4, player, phase, 0);
        DUEL.phase = phase;
        Ov002_ExpirePhaseLinks();
        Ov002_ClearBattleEffects();
        COMMAND_QUEUE.step++;
        return;
    }
    if (Ov002_IsScreenCommandBusy(4) != 0) {
        return;
    }
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
