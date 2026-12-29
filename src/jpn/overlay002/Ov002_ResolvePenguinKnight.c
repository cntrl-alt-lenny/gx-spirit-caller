#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

typedef unsigned short u16;

int Ov002_ResolvePenguinKnight(Ov002Effect *self) {
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        return 0x7f;
    case 0x7f:
        Ov002_QueueCommand((self->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_RETURN_GRAVE_TO_DECK,
                1, 0, 0);
        return 0x7e;
    case 0x7e:
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    }
    return 0;
}
