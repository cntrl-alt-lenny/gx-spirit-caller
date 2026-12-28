typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 f0;
    u16 side : 1;
    u16 pad2 : 5;
    u16 kind : 6;
    u16 pad3 : 4;
    u32 pad[4];
    u32 idx : 9;
    u32 pad4 : 1;
    u32 lim : 4;
    u32 pad5 : 5;
    u32 mode : 4;
    u32 flag : 1;
    u32 pad6 : 8;
} S;

typedef struct {
    u32 id : 13;
    u32 side : 1;
    u32 rest : 18;
} E;

extern unsigned int Ov002_FindCard(unsigned int copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Card_IsMonster(int id);

int Ov002_CanActivateMichizure(S *p) {
    if (p->kind == 0x16 || p->kind == 0x1b) {
        if (p->lim <= 4) {
            if (p->flag == 0 && p->mode == 0xe) {
                int v = Ov002_FindCard(p->idx);
                u16 lo = (u16)v;
                int b1 = ((int)lo >> 8) & 0xff;
                u16 hi = (u16)((u32)v >> 16);
                E *e = Ov002_GetCardWord(v & 0xff, b1, (int)hi);
                if (e->side == p->side) {
                    if (Card_IsMonster(e->id) != 0)
                        return 1;
                }
            }
        }
    }
    return 0;
}
