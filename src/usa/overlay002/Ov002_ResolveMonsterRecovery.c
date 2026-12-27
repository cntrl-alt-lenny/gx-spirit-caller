#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 side:1; u16 pad2:15; u16 pad4:2; u16 blocked:1; u16 rest:13; };
struct Node;
struct node;
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_ReturnSlotToDeck(int a, int b, int c);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, int flag);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_DrawCards(int player, int count);
struct State { char pad[0x5a8]; int state, value, flag; };
extern struct State data_ov002_022ce1a8;

int Ov002_ResolveMonsterRecovery(struct Self *self) {
    int raw;
    if (self->blocked) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
            raw = Ov002_GetTargetSlot((struct node *)self, 0);
            if (!Ov002_ReturnSlotToDeck((int)self, (u8)raw, (u8)((u16)raw >> 8))) return 0;
            data_ov002_022ce1a8.value = data_ov002_022cf08c.players[self->side & 1].handCount;
            data_ov002_022ce1a8.flag = 0;
            return 0x7f;
        }
        return 0;
    case 0x7f:
        if (data_ov002_022cf08c.players[self->side & 1].handCount) {
            if (self->side != data_ov002_022cf08c.players[self->side & 1].hand[0].player)
                data_ov002_022ce1a8.flag = 1;
            Ov002_QueueMoveCopyHandToDeck(self->side, 0, 1);
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov002_QueueDeckShuffle(self->side);
        if (data_ov002_022ce1a8.flag) Ov002_QueueDeckShuffle(1 - self->side);
        return 0x7d;
    case 0x7d:
        Ov002_DrawCards(self->side, data_ov002_022ce1a8.value);
        return 0x7c;
    default: return 0;
    }
}
