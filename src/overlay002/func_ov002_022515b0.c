typedef unsigned int u32;
typedef struct { u32 id:13; u32 rest:19; } Ent;
typedef struct { u32 count; char pad[0x864]; } Count;
extern char data_ov002_022cf16c[];
extern Count data_ov002_022cf17c[];
extern void func_ov002_02253458(int a, int b, int c);
void func_ov002_022515b0(int a) {
    int player = a & 1;
    u32 i = 0;
    Ent *p;
    char *base;
    if (i < data_ov002_022cf17c[player].count) {
        base = data_ov002_022cf16c + (u32)player * 0x868;
        p = (Ent *)(base + 0x260);
        do {
            if (p->id == 0xfe0 || p->id == 0x18aa)
                func_ov002_02253458(a, 13, i);
            i++;
            p++;
        } while (i < *(u32 *)(base + 0x10));
    }
}
