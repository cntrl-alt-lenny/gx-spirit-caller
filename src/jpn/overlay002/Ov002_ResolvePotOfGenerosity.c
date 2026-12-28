#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

typedef struct { char pad[0x5a8]; int state; int count; } State;
extern State gOv002_Chain;

extern int Ov002_CanActivateEffect(struct Ov002Effect *effect, struct Ov002Effect *context);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int flag);
extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void Ov002_QueueDeckShuffle(int player);
struct Ov002Effect;
int Ov002_ResolvePotOfGenerosity(Ov002Effect *self, struct Ov002Effect *q) {
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanActivateEffect(self, q) == 0) return 0;
        Ov002_ShowPrompt(self->player, 0x1f);
        gOv002_Chain.count = 0;
        self->targets[1] = 0;
        self->targets[0] = 0;
        return 0x7f;
    case 0x7f:
        if (gOv002_Duel.players[self->player & 1].handCount == 0) return 0x7d;
        Ov002_RequestChooseHandCard(self->player, self->id);
        return 0x7e;
    case 0x7e:
        Ov002_QueueMoveCopyHandToDeck(self->player, gOv002_Duel.replyValues[0], 0);
        self->targets[gOv002_Duel.replyValues[1] & 1]++;
        gOv002_Chain.count++;
        if (gOv002_Chain.count < 2) return 0x7f;
        return 0x7d;
    case 0x7d:
        if (self->targets[self->player]) Ov002_QueueDeckShuffle(self->player);
        if (self->targets[1-self->player]) Ov002_QueueDeckShuffle(1-self->player);
        return 0;
    }
    return 0;
}
