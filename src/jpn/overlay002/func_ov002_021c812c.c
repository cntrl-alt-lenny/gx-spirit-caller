#include "game/ov002_core.h"

typedef struct { u32 id:13; u32 rest:19; int words[4]; } Card;
typedef struct { char pad[0x30]; Card cards[11]; } Player;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0cc[];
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
    int off, slot;
    Card *row;
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 10; j++) out[i][j] = 0;
    }
    if (b > 10) return;
    off = (a & 1) * 0x868;
    slot = b * 20;
    if (((Player *)(data_ov002_022cf08c + off))->cards[b].id == 0) return;
    if (b < 5 && func_ov002_021bd630(a,b) != 0) {
        out[a][b] = 7;
    } else if (*(u16 *)(data_ov002_022cf0c4 + off + slot) != 0) {
        if ((*(u32 *)(data_ov002_022cf0cc + off + slot) >> 6) & 1) out[a][b] = 7;
    } else if (a == data_ov002_022cd65c[1] && b >= 5 && func_ov002_021c2770(a,b,0) != 0) {
        out[a][b] = 7;
    }
    func_ov002_021c4bbc(a,b,&first);
    for (i = 0; i < 2; i++, out++) {
        row = (Card *)(data_ov002_022cf08c + (i & 1)*0x868 + 0x30);
        for (j = 0; j <= 10; j++, row++) {
            if (row->id != 0) {
                func_ov002_021c4bbc(i,j,&other);
                if (out[0][j] == 0) out[0][j] = func_ov002_021c7e68(&other,i,j,a,b);
                if (out[0][j] == 0) out[0][j] = func_ov002_021c7e68(&first,a,b,i,j);
                if (func_ov002_021c26b8(i,j,a,b) != 0) out[0][j] |= 0x100;
            }
        }
    }
}





