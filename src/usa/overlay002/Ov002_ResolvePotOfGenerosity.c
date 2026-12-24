#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 count[2]; } Self;
typedef struct { char pad[0x5a8]; int state; int count; } State;
extern State data_ov002_022ce1a8;

extern int Ov002_CanActivateEffect(void *p, void *q);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_QueueMoveCopyHandToDeck(int a, int b, int c);
extern void func_ov002_0226aec4(int arg0, int arg1);
extern void Ov002_QueueDeckShuffle(int arg0);
int Ov002_ResolvePotOfGenerosity(Self *self, void *q) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_CanActivateEffect(self, q) == 0) return 0;
        func_ov002_021ae320(self->side, 0x1f);
        data_ov002_022ce1a8.count = 0;
        self->count[1] = 0;
        self->count[0] = 0;
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf08c.players[self->side & 1].handCount == 0) return 0x7d;
        func_ov002_0226aec4(self->side, self->id);
        return 0x7e;
    case 0x7e:
        Ov002_QueueMoveCopyHandToDeck(self->side, data_ov002_022cf08c.replyValues[0], 0);
        self->count[data_ov002_022cf08c.replyValues[1] & 1]++;
        data_ov002_022ce1a8.count++;
        if (data_ov002_022ce1a8.count < 2) return 0x7f;
        return 0x7d;
    case 0x7d:
        if (self->count[self->side]) Ov002_QueueDeckShuffle(self->side);
        if (self->count[1-self->side]) Ov002_QueueDeckShuffle(1-self->side);
        return 0;
    }
    return 0;
}
