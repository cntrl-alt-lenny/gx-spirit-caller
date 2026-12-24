#include "../game/ov002_duel.h"

extern char data_ov002_022cf09c[];

extern int func_0202df24(int a, int b);
extern void func_ov002_021d8324(int arg0,int arg1,int arg2,int arg3,int arg4,int arg5,int arg6);
int func_ov002_021e1a34(int arg0,int arg1,int arg2) {
    int i;
    Ov002CardWord *p;
    Ov002Player *s;
    int player = arg0 & 1;
    i = 0;
    if (i < *(u32 *)(data_ov002_022cf09c + player * 0x868)) {
        s = &data_ov002_022cf08c.players[player];
        p = s->deck;
        do {
            if (func_0202df24(p->id,arg1)) {
                func_ov002_021d8324(arg0,13,s->deck[i].player + (s->deck[i].index << 1),arg0,arg2,1,0);
                return 1;
            }
            i++;
            p++;
        } while (i < s->deckCount);
    }
    return 0;
}
