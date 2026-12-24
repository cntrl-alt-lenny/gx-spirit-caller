#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
} Card021c1e44;
typedef Card021c1e44 Card;
struct node { char pad[8]; unsigned short arr8[5]; unsigned short f18; };

extern int func_ov002_021c1d64(Card021c1e44 *, int, int);
extern int func_ov002_021c1fa4(Card *, int, int, int);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotAttribute(int a, int b);
extern int func_ov002_021b3234(int, int);
extern int Ov002_GetSlotDefense(int, int);
extern int Ov002_GetSlotCardId(int, int);
extern int Card_IsOjama(int);
extern unsigned short Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_SlotHasAttribute(int, int, int);
extern unsigned int Card_GetAttribute(int);
int func_ov002_021e99d4(Card *self, int player, int idx) {
    int kind;
    unsigned short id;
    if (idx >= 5) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0) return 0;
    if (func_ov002_021c1fa4(self, player, idx, 0) == 0) return 0;
    kind = Ov002_GetSlotType(player, idx);
    id = self->f0;
    switch (id) {
    case 0x1542: return 1;
    case 0x1236:
    case 0x166d: return func_ov002_021b3234(player, idx) > 0;
    case 0x14e4: return Ov002_GetSlotDefense(player, idx) <= *(unsigned short *)((char *)self + 8);
    case 0x1233: return kind == 15;
    case 0x123a: return kind == 7;
    case 0x123c: return kind == 10;
    case 0x123d: return kind == 6;
    case 0x123e: return kind == 8;
    case 0x1304: return kind == 18;
    case 0x1305: return kind == 3;
    case 0x161c: return kind == *(unsigned short *)((char *)self + 8);
    case 0x1945:
        if (Card_IsOjama(Ov002_GetSlotCardId(player, idx)) != 0) {
            if ((unsigned short)((unsigned char)player | ((unsigned char)idx << 8)) != Ov002_GetTargetSlot((struct node *)self, 0)) return 1;
        }
        return 0;
    case 0x1977:
        if (data_ov002_022cf08c.players[player & 1].slots[idx].value != 0) return 0;
        return Ov002_GetSlotLevel(player, idx) == 3;
    case 0x197d: return Ov002_SlotHasAttribute(player, idx, *(unsigned short *)((char *)self + 8));
    case 0x1b45:
    case 0x1b46:
    case 0x1b47:
    case 0x1b48:
    case 0x1b49:
    case 0x1b4a:
        { int value = Ov002_GetSlotAttribute(player, idx);
        return value != Card_GetAttribute(id); }
    }
    return 0;
}
