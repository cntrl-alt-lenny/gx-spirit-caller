#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_queue.h"

int Ov002_ResolveSetLastTurnOfHalvedStats(Ov002Effect *self) {
    int player = self->player;
    int row = self->slot;
    Ov002Slot *slot = &gOv002_Duel.players[player & 1].slots[row];
    if (self->copy != slot->card.index * 2 + slot->card.player) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[row].active != 0) {
        Ov002_QueueSetSlotCounter(player, row,
                                  gOv002_Duel.turnCount + 1 + (gOv002_Duel.turnPlayer == player));
    }
    return 0;
}
