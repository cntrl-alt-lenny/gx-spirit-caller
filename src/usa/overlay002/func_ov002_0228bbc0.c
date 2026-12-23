#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1; u16 pad4:6, code:9, rest4:1; char pad[14]; u32 value; } Card;
struct Card97050;
typedef struct { u16 side:1; u16 rest:15; char pad[22]; } Flag;
typedef struct { int id; int (*test)(Card *, Card *); } Request;
extern char data_ov002_022ce1a8[];
extern char data_ov002_022ce4aa[];

extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b86c(int id);
extern int func_02031538(int x);
extern int func_ov002_021b9dec(int side, int zone);
extern int func_ov002_021c3a04(int arg0, int arg1);
extern int func_ov002_021c3a80(int player, int arg1);
extern int func_ov002_021fc0b0(Card *self, Card *other);
extern int func_ov002_021fc2f8(Card *self, Card *other);
extern void func_ov002_0225968c(int bit0, int val5, int val8, int flag);
extern int func_ov002_022818c4(int arg0);
extern int func_ov002_02296f40(struct Card97050 *card);
int func_ov002_0228bbc0(int side, Request *req, Card *other) {
    int id = req->id;
    int i, j, player, index;
    if (func_0202b824(id) == 23) {
        Flag *flag;
        char *p = data_ov002_022ce1a8;
        int count = *(int *)(p + 0x480);
        i = 0;
        if (count > 0) {
          flag = (Flag *)data_ov002_022ce4aa;
          do {
            if (side == flag->side && id == *(u16 *)(p + 0x300)) return 0;
            i++; flag++; p += 24;
          } while (i < count);
        }
        if (func_0202b86c(id) == 4 && func_ov002_021c3a04(side, 0x19a3)) {
            int k = 5;
            for (; k < 10; k++) {
                if (id == func_ov002_021b9dec(side, k) && data_ov002_022cf08c.players[side & 1].slots[k].active == 0) {
                    Card card = {0};
                    card.id = (u16)id;
                    card.side = (u16)side;
                    card.zone = (u16)k;
                    card.code = (u16)(data_ov002_022cf08c.players[side & 1].slots[k].card.player + (data_ov002_022cf08c.players[side & 1].slots[k].card.index << 1));
                    card.flip = 0;
                    if (func_ov002_021fc2f8(&card, other)) {
                        data_ov002_022cf08c.selectionPlayer = side;
                        func_ov002_0225968c(side, k, 0, 3);
                        return 1;
                    }
                }
            }
        }
    }
    for (j = 0; j < 2; j++) {
        player = side ^ j;
        for (i = 0; i <= 10; i++) {
            if (id == func_ov002_021b9dec(player, i)) {
                if (player == side || (func_02031538(id) && data_ov002_022cf08c.players[player & 1].slots[i].active)) {
                    Card card = {0};
                    int valid;
                    card.id = (u16)id;
                    card.side = (u16)player;
                    card.zone = (u16)i;
                    card.code = (u16)(data_ov002_022cf08c.players[player & 1].slots[i].card.player + (data_ov002_022cf08c.players[player & 1].slots[i].card.index << 1));
                    card.flip = player != side;
                    if (data_ov002_022cf08c.players[player & 1].slots[i].active) valid = func_ov002_021fc0b0(&card, other);
                    else valid = func_ov002_021fc2f8(&card, other);
                    if (valid && !func_ov002_02296f40((struct Card97050 *)&card) && req->test(&card, other)) {
                        data_ov002_022cf08c.selectionPlayer = side;
                        func_ov002_0225968c(player, i, 0, 3);
                        return 1;
                    }
                }
            }
        }
    }
    index = func_ov002_021c3a80(side, req->id);
    if (index >= 0 && func_ov002_022818c4(side)) {
        Ov002CardWord *row = &data_ov002_022cf08c.players[side & 1].hand[index];
        Card card = {0};
        card.id = id;
        card.side = (u16)side;
        card.zone = 11;
        card.code = (u16)(row->player + (row->index << 1));
        if (func_ov002_021fc2f8(&card, other) && !func_ov002_02296f40((struct Card97050 *)&card) && req->test(&card, other)) {
            data_ov002_022cf08c.selectionPlayer = side;
            func_ov002_0225968c(side, 11, index, 3);
            return 1;
        }
    }
    return 0;
}
