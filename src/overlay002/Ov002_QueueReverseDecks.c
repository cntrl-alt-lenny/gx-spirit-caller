#include "game/ov002_command_ids.h"

#include "ov002_core.h"

void Ov002_QueueReverseDecks(int reversed) {
    Ov002_QueueCommand(DUEL_CMD_REVERSE_DECKS, (u16)reversed, 0, 0);
}
