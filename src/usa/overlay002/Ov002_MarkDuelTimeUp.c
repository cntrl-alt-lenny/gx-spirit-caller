#include "../game/ov002_turn.h"

extern int Ov002_IsAdjustedLinkBalancePositive(void);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov002_MarkDuelTimeUp(void) {
    if (TURN.timeUpTurn == 0xffff) {
        if (Ov002_IsAdjustedLinkBalancePositive() == 0) {
            TURN.timeUpTurn = TURN.turnCount;
            u16 command = ((DUEL_INFO.localPlayer != 0) ? DUEL_CMD_PLAYER_BIT : 0) |
                          DUEL_CMD_SHOW_TIME_UP;
            Ov002_QueueCommand(command, 0, 0, 0);
        }
    }
}
