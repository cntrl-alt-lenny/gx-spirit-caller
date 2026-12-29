#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"

struct Self {
    u16 id;
    u16 side : 1;
    u16 idx : 5;
    u16 type : 6;
    u16 rest : 4;
};

int Ov002_StartWallOfRevealingLight(struct Self *self) {
    int amount;
    switch (gOv002_Chain.startState) {
    case 0:
        Ov002_RequestNumber(self->side, self->id, 0);
        gOv002_Chain.startState++;
        return 0;
    case 1:
        amount = gOv002_Duel.replyValues[0] * 1000;
        Ov002_QueueLoseLifePointsAsCost(self->side, amount);
        Ov002_QueueSetSlotCounter(self->side, self->idx, amount);
        return 1;
    }
    return 0;
}
