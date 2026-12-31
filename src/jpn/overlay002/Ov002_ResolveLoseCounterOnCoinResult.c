#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"

int Ov002_ResolveLoseCounterOnCoinResult(Ov002Effect *self) {
    int player = self->player;
    int slot = self->slot;
    Ov002CardWord *key = &gOv002_Duel.players[player & 1].slots[slot].card;
    if (self->copy != key->index * 2 + key->player) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[slot].active == 0) {
        return 0;
    }
    switch (gOv002_Chain.resolveResult) {
    case 128:
        if (gOv002_PlayerTypes[player] == 1) {
            gOv002_Duel.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 127;
    case 127:
        Ov002_RequestCoinToss(player, slot, 1, gOv002_Duel.dialogResult);
        return 126;
    case 126:
        if (gOv002_Duel.replyValues[1] == 0) {
            Ov002_QueueChangeUncappedCounters(player, slot, -1);
        }
        return 0;
    }
    return 0;
}
