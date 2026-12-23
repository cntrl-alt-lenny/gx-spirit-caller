typedef unsigned int u32;
typedef struct { u32 id:13; u32 rest:19; } Ent;
extern char data_ov002_022cf08c[];
typedef struct { u32 count; char pad[0x864]; } Count;
extern Count data_ov002_022cf0a0[];
extern int func_0202df24(int a, int b);
extern int func_0202e1e0(int x);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02251298(int a) {
    int player = a & 1;
    u32 i = 0;
    u32 j;
    int id;
    u32 count;
    Ent *p;
    char *base;
    Ent *q;
    Ent *start;
    if (i < data_ov002_022cf0a0[player].count) {
        base = data_ov002_022cf08c + (u32)player * 0x868;
        p = (Ent *)(base + 0x418);
        start = p;
        do {
            id = p->id;
            if (func_0202e1e0(id) != 0) {
                count = 0;
                j = 0;

                if (j < *(u32 *)(base + 0x14)) {
                    q = start;
                    do {
                        if (func_0202e1e0(id) != 0) {
                            if (func_0202df24(id, q->id) != 0)
                                count++;
                        }
                        j++;
                        q++;
                    } while (j < *(u32 *)(base + 0x14));
                }
                if (count == 3) {
                    if (func_ov002_021c3304(a, a, i) != 0)
                        func_ov002_02253370(a, 14, i);
                }
            }
            i++;
            p++;
        } while (i < *(u32 *)(base + 0x14));
    }
}



