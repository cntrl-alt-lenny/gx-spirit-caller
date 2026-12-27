#include "../game/ov002_turn.h"

int func_ov002_021b1c10(void) {
    int remoteTurn = 0;

    if (TURN.linked != 0 && PLAYER_TYPE[TURN.turnPlayer] == REMOTE_PLAYER) {
        remoteTurn = 1;
    }
    return (remoteTurn + LINK_BUFFER.balance) > 0;
}
