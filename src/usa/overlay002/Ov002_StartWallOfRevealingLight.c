#include "../game/ov002_duel.h"

struct Self {
    u16 id;
    u16 side : 1;
    u16 idx : 5;
    u16 type : 6;
    u16 rest : 4;
};
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_RequestNumber(int player, int effectId, int amount);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);

int Ov002_StartWallOfRevealingLight(struct Self *self) {
    int amount;
    switch (data_ov002_022ce1a8.step) {
    case 0:
        Ov002_RequestNumber(self->side, self->id, 0);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        amount = data_ov002_022cf08c.replyValues[0] * 1000;
        Ov002_QueueLoseLifePointsAsCost(self->side, amount);
        Ov002_QueueSetSlotCounter(self->side, self->idx, amount);
        return 1;
    }
    return 0;
}
