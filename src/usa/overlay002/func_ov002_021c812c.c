#include "../game/ov002_duel.h"
#include "game/ov002_core.h"

extern int data_ov002_022cd65c[];
extern int func_ov002_021bd630(int, int);
extern int func_ov002_021c26b8(int, int, unsigned int, unsigned int);
/* The original caller supplies a third argument, although the C definition uses two. */
extern int func_ov002_021c2770(int, int, int);
extern void func_ov002_021c4bbc(int, int, Ov002CardStats *);
extern int func_ov002_021c7e68(Ov002CardStats *, int, int, int, int);
void func_ov002_021c812c(int a, int b, u16 out[2][11]) {
    Ov002CardStats first;
    Ov002CardStats other;
    int i, j;
    Ov002Slot *row;
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 10; j++) out[i][j] = 0;
    }
    if (b > 10) return;
    if (data_ov002_022cf08c.players[a & 1].slots[b].card.id == 0) return;
    if (b < 5 && func_ov002_021bd630(a,b) != 0) {
        out[a][b] = 7;
    } else if (data_ov002_022cf08c.players[a & 1].slots[b].active != 0) {
        if ((data_ov002_022cf08c.players[a & 1].slots[b].flags >> 6) & 1) out[a][b] = 7;
    } else if (a == data_ov002_022cd65c[1] && b >= 5 && func_ov002_021c2770(a,b,0) != 0) {
        out[a][b] = 7;
    }
    func_ov002_021c4bbc(a,b,&first);
    for (i = 0; i < 2; i++, out++) {
        row = data_ov002_022cf08c.players[i & 1].slots;
        for (j = 0; j <= 10; j++, row++) {
            if (row->card.id != 0) {
                func_ov002_021c4bbc(i,j,&other);
                if (out[0][j] == 0) out[0][j] = func_ov002_021c7e68(&other,i,j,a,b);
                if (out[0][j] == 0) out[0][j] = func_ov002_021c7e68(&first,a,b,i,j);
                if (func_ov002_021c26b8(i,j,a,b) != 0) out[0][j] |= 0x100;
            }
        }
    }
}
