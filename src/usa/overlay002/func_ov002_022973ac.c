#include "../game/ov002_duel.h"

struct Other { char pad[0x1cc]; int value; };

extern struct Other data_ov002_022cd444;
extern int func_0202e1e0(int x);
extern void *func_ov002_021afab0(int i);
extern int func_ov002_021afae4(void);
extern int func_ov002_021afaf4(int idx);
extern int func_ov002_021bbc34(int self, int arg2);
extern int func_ov002_021bbe70(int arg0);
extern int func_ov002_021bc0f0(int side, int val);
extern int func_ov002_021bce38(int a, int b, int c, int d);
extern int func_ov002_021c317c(int self);
extern int func_ov002_021c3a04(int arg0, int arg1);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern int func_ov002_02253600(void *self, int arg1, int arg2);
extern void func_ov002_0225968c(int bit0, int val5, int val8, int flag);
extern void func_ov002_02259e00(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_0226f3ec(int a, int b);
extern int func_ov002_0227d918(int arg0, int arg1, int arg2);
extern int func_ov002_0228119c(int arg0, int arg1);
int func_ov002_022973ac(void *self, int flag) {
    int player = (int)self;
    unsigned int i;
    int id, ok;
    Ov002CardWord *p;
    int opponent;
    Ov002Player *row;
    i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].handCount) {
        opponent = 1-player;
        row = &data_ov002_022cf08c.players[player & 1];
        p = row->hand;
        do {
            id = p->id;
            if (func_0202e1e0(id)) {
                ok = 1;
                switch (id) {
                case 0x18b4:
                    ok = func_ov002_02253600(self, id, 0) >= 4;
                    break;
                case 0x1578:
                    if (data_ov002_022cf08c.players[opponent&1].lifePoints <= 1000 || func_ov002_021bce38(player,0,1,0) > 0 || (func_ov002_0228119c(player,opponent) >= 0xbb8 && func_ov002_021bbe70(player) == 0)) ok = 1; else ok = 0;
                    break;
                case 0x1488: ok = func_ov002_021c317c(opponent) == 0; break;
                case 0x127d: case 0x127e: case 0x127f: case 0x12a5: case 0x154a:
                    if (flag && func_ov002_0227d918(player, p->player + (p->index << 1), 1)) ok = 1;
                    else ok = 0;
                    break;
                case 0x1894: ok = func_ov002_021c3a04(player,0x17f6) == 0; break;
                case 0x19a5: ok = func_ov002_021bbc34(player,id) == 0; break;
                case 0x1a92: ok = func_ov002_021bbe70(player) > 0; break;
                }
                if (ok && func_ov002_0226f3ec(player, p->player + (p->index << 1))) {
                    data_ov002_022cf08c.selectionPlayer = player;
                    func_ov002_0225968c(player,11,i,2);
                    data_ov002_022cf08c.actionRunning = 1;
                    data_ov002_022cd444.value = 0;
                    return 1;
                }
            }
            p++; i++;
        } while(i < row->handCount);
    }
    if (func_ov002_022535a4(player,0xfffe,12)) {
        int id2;
        int opponent2;
        int j = 0;
        if (func_ov002_021afae4() > 0) {
        opponent2 = 1-player;
        do {
            id2 = func_ov002_021afaf4(j);
            ok = 1;
            switch(id2) {
            case 0x15b1: ok = func_ov002_021bce38(opponent2,1,0,1)>0; break;
            case 0x15f9: ok = func_ov002_021bce38(opponent2,0,1,1)>0; break;
            case 0x15fa: ok = func_ov002_021bc0f0(opponent2,0)>0; break;
            }
            if(ok) {
                Ov002CardWord *a = func_ov002_021afab0(j);
                Ov002CardWord *b = func_ov002_021afab0(j);
                func_ov002_02259e00(player,12,id2,a->player + (b->index<<1));
                return 1;
            }
            j++;
        } while (j < func_ov002_021afae4());
        }
    }
    return 0;
}
