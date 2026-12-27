#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"
#include "ov002_core.h"

void Ov002_QueueCardActivation(int player, int area, int copy) {
    Ov002CardRecord *record = &data_ov002_022cf08c.records[copy];
    int cardId = record->id;
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CARD_ACTIVATION),
            (u16)area, (u16)cardId, (u16)copy);
}
