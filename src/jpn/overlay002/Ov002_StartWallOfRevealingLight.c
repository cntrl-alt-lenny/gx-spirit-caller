#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"

int Ov002_StartWallOfRevealingLight(Ov002Effect *self) {
    int amount;
    switch (gOv002_Chain.startState) {
    case 0:
        Ov002_RequestNumber(self->player, self->id, 0);
        gOv002_Chain.startState++;
        return 0;
    case 1:
        amount = gOv002_Duel.replyValues[0] * 1000;
        Ov002_QueueLoseLifePointsAsCost(self->player, amount);
        Ov002_QueueSetSlotCounter(self->player, self->slot, amount);
        return 1;
    }
    return 0;
}
