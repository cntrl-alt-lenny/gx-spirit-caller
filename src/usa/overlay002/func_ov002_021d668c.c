#include "game/ov002_command_ids.h"
#include "../game/ov002_field.h"

extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

/* The second value of the command is 1 if the card was face down. */
void Ov002_QueueFlipCardForActivation(int player, int slot) {
    Ov002Player *state = &DUEL.players[player & 1];

    if (state->slots[slot].card.id == 0) {
        return;
    }
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_FLIP_CARD), (u16)slot,
            (u16)(SLOT(player, slot).faceUp == 0), 4);
}
