typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 id; u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1; u16 low:6, index:9, high:1; u16 pad; u32 a, b, c, value; } Card;
struct CardWord { u32 id:13, flag:1, pad:8, type:8, rest:2; };
typedef struct { struct CardWord card; char pad[4]; u16 active; char pad2[10]; } Slot;
typedef struct { int value; char pad[0x2c]; Slot slots[11]; char tail[0x75c]; } Player;
typedef struct { int count; char pad[0x864]; } HandCount;
typedef struct { struct CardWord cards[538]; } Hand;
typedef struct { struct CardWord card; char pad[16]; } SlotCard;
typedef struct { SlotCard slots[11]; char pad[0x78c]; } SlotCards;
typedef struct { u16 value; char pad[18]; } SlotActive;
typedef struct { SlotActive slots[11]; char pad[0x78c]; } SlotActives;
typedef struct { int pad, side; } Context;
typedef struct { char pad[0xd80]; int message; } State;
typedef struct { char pad[0x5c8]; int flag; } Flags;
/* These five symbols are the addresses of fields inside the per-player records
 * at data_ov002_022cf16c (+0xc, +0x30, +0x38, +0x11c, +0x120), so the arrays
 * below overlap one another. They are declared with a type that is never
 * completed because five separate arrays would tell the compiler that they do
 * not overlap. Written against the one Player record the function compiles to
 * the same instructions, but its literals then name data_ov002_022cf16c instead
 * of the symbols the original has. */
struct PlayerField;
extern struct PlayerField data_ov002_022cf178;
extern struct PlayerField data_ov002_022cf19c;
extern struct PlayerField data_ov002_022cf1a4;
extern struct PlayerField data_ov002_022cf288;
extern struct PlayerField data_ov002_022cf28c;
#define HAND_COUNT(player) (((HandCount *)&data_ov002_022cf178)[(player) & 1].count)
#define HAND(player) (((Hand *)&data_ov002_022cf28c)[(player) & 1].cards)
/* One word below the hand, so that index count is its last card. */
#define HAND_END(player) (((Hand *)&data_ov002_022cf288)[(player) & 1].cards)
#define SLOT_CARD(player, slot) (((SlotCards *)&data_ov002_022cf19c)[(player) & 1].slots[slot].card)
#define SLOT_ACTIVE(player, slot) (((SlotActives *)&data_ov002_022cf1a4)[(player) & 1].slots[slot].value)
extern Player data_ov002_022cf16c[];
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
extern void func_ov002_0229cd5c(void *dst, int size);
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
    if (data_ov002_022cf16c[side & 1].value <= cost) {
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
            struct CardWord saved;
            int slot = func_ov002_021bd030(player);
            int index = func_ov002_021b9aa8(player, self->index);
            saved = HAND(player)[index];
            SLOT_ACTIVE(player, slot) = 1;
            SLOT_CARD(player, slot) = saved;
            HAND(player)[index] = HAND_END(player)[HAND_COUNT(player)];
            HAND_COUNT(player)--;
            self->zone = slot;
            result = func_ov002_02257b48(self, other);
            self->zone = 11;
            HAND_COUNT(player)++;
            HAND(player)[index] = saved;
            func_ov002_0229cd5c(&data_ov002_022cf16c[player & 1].slots[slot], 20);
        } else if (zone < 10) {
            SLOT_ACTIVE(player, zone) = 1;
            result = func_ov002_02257b48(self, other);
            SLOT_ACTIVE(player, self->zone) = 0;
        }
    } else {
        result = func_ov002_02257b48(self, other);
    }
    data_ov002_022ce288.flag = 0;
    return result;
}
