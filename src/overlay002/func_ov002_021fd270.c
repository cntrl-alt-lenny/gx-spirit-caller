/* func_ov002_021fd270: whether the effect of a card can be used now. A card that is still in the hand
 * (zone 11) is put into a free slot for the test and taken back afterwards. */
#include "game/ov002_duel.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 id; u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1; u16 low:6, index:9, high:1; u16 pad; u32 a, b, c, value; } Card;
typedef struct { int pad, side; } Context;
typedef struct { char pad[0xd80]; int message; } State;
typedef struct { char pad[0x5c8]; int flag; } Flags;
extern Context data_ov002_022cd73c;
extern State data_ov002_022d016c;
extern Flags data_ov002_022ce288;
extern int func_ov002_021fca38(Card *self);
extern int func_02030c7c(int id);
extern int func_0202e234(int x);
extern unsigned int func_0202b8c0(int id);
extern int func_ov002_021f3458(Card *card);
extern int func_ov002_021bb068(int id);
extern int func_ov002_021bd030(int self);
extern int func_ov002_021b9aa8(u32 a, u32 b);
extern int func_ov002_02257b48(void *p, void *q);
extern void *func_ov002_0229cd5c(void *dst, int size);
int func_ov002_021fd270(Card *self, Card *other) {
    int result = 0;
    int side = self->side ^ self->flip;
    int cost;
    if (func_ov002_021fca38(self)) return result;
    if (other) {
        int rank = func_02030c7c(self->id);
        if (rank < func_02030c7c(other->id)) return result;
        if (other->id == 0x19a3 && !func_0202e234(self->id)) return result;
    }
    cost = func_ov002_021f3458(self);
    if (self->zone == 11) cost += func_ov002_021bb068(0x132c) * 500;
    if (data_ov002_022cf16c.players[side & 1].lifePoints <= cost) {
        if (side == data_ov002_022cd73c.side) data_ov002_022d016c.message = 23;
        return 0;
    }
    switch (self->tag) {
    case 31:
    case 32:
    case 33:
        data_ov002_022ce288.flag = 1;
        break;
    }
    if (self->mode == 0 && !func_0202e234(self->id) && func_0202b8c0(self->id) != 2) {
        int player = self->side;
        u32 zone = self->zone;
        if (zone == 11) {
            Ov002CardWord saved;
            int slot = func_ov002_021bd030(player);
            int index = func_ov002_021b9aa8(player, self->index);
            saved = data_ov002_022cf16c.players[player & 1].hand[index];
            data_ov002_022cf16c.players[player & 1].slots[slot].active = 1;
            data_ov002_022cf16c.players[player & 1].slots[slot].card = saved;
            data_ov002_022cf16c.players[player & 1].hand[index] =
                *(data_ov002_022cf16c.players[player & 1].hand + data_ov002_022cf16c.players[player & 1].handCount - 1);
            data_ov002_022cf16c.players[player & 1].handCount--;
            self->zone = slot;
            result = func_ov002_02257b48(self, other);
            self->zone = 11;
            data_ov002_022cf16c.players[player & 1].handCount++;
            data_ov002_022cf16c.players[player & 1].hand[index] = saved;
            func_ov002_0229cd5c(&data_ov002_022cf16c.players[player & 1].slots[slot], sizeof(Ov002Slot));
        } else if (zone < 10) {
            data_ov002_022cf16c.players[player & 1].slots[zone].active = 1;
            result = func_ov002_02257b48(self, other);
            data_ov002_022cf16c.players[player & 1].slots[self->zone].active = 0;
        }
    } else {
        result = func_ov002_02257b48(self, other);
    }
    data_ov002_022ce288.flag = 0;
    return result;
}
