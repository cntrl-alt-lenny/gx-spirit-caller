#include "../game/ov002_turn.h"
#include "../game/ov002_duel_link.h"

int Ov002_IsAdjustedLinkBalancePositive(void) {
    int remoteTurn = 0;

    if (TURN.linked != 0 && PLAYER_TYPE[TURN.turnPlayer] == REMOTE_PLAYER) {
        remoteTurn = 1;
    }
    return (remoteTurn + LINK_BUFFER.balance) > 0;
}
