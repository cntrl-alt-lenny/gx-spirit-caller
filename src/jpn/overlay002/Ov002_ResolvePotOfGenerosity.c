#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 count[2]; } Self;
typedef struct { char pad[0x5a8]; int state; int count; } State;
extern State gOv002_Chain;

extern int Ov002_CanActivateEffect(void *effect, void *context);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int flag);
extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void Ov002_QueueDeckShuffle(int player);
struct Ov002Effect;
int Ov002_ResolvePotOfGenerosity(Self *self, struct Ov002Effect *q) {
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanActivateEffect(self, q) == 0) return 0;
        Ov002_ShowPrompt(self->side, 0x1f);
        gOv002_Chain.count = 0;
        self->count[1] = 0;
        self->count[0] = 0;
        return 0x7f;
    case 0x7f:
        if (gOv002_Duel.players[self->side & 1].handCount == 0) return 0x7d;
        Ov002_RequestChooseHandCard(self->side, self->id);
        return 0x7e;
    case 0x7e:
        Ov002_QueueMoveCopyHandToDeck(self->side, gOv002_Duel.replyValues[0], 0);
        self->count[gOv002_Duel.replyValues[1] & 1]++;
        gOv002_Chain.count++;
        if (gOv002_Chain.count < 2) return 0x7f;
        return 0x7d;
    case 0x7d:
        if (self->count[self->side]) Ov002_QueueDeckShuffle(self->side);
        if (self->count[1-self->side]) Ov002_QueueDeckShuffle(1-self->side);
        return 0;
    }
    return 0;
}
