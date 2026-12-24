#include "../game/ov002_duel.h"

struct Card {
    unsigned short w0;
    unsigned short side : 1;
    unsigned short pad1 : 15;
    unsigned short pad2;
    unsigned short cnt : 8;
    unsigned short pad3 : 8;
};

struct G {
    unsigned char pad[0x5a8];
    int mode;
};
extern struct G data_ov002_022ce1a8;

extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_GetTargetCopy(struct Card *c, int n);
extern int Ov002_FindInGrave(int side, int v);
extern int func_ov002_021d7c1c(struct Card *c, int side, int *p);

int func_ov002_02211618(struct Card *c)
{
    int r;
    switch (data_ov002_022ce1a8.mode) {
    case 0x80:
        func_ov002_021e2a4c();
    case 0x7f:
        if (c->cnt != 0) {
            r = Ov002_GetTargetCopy(c, c->cnt - 1);
            r = Ov002_FindInGrave(c->side, r);
            if (r >= 0)
                func_ov002_021d7c1c(c, c->side, (int *)&data_ov002_022cf08c.players[c->side & 1].grave[r]);
            c->cnt = (unsigned short)(c->cnt + 0xffff);
            return 0x7f;
        }
        func_ov002_021e2b6c();
    }
    return 0;
}
