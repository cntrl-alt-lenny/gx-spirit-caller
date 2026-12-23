typedef unsigned int u32;
typedef struct { u32 id:13; u32 lo:1; u32 mid:8; u32 hi:8; u32 top:2; } Ent;
extern char data_ov002_022cf08c[];
typedef struct { u32 count; char pad[0x864]; } Count;
extern Count data_ov002_022cf09c[];
extern int func_0202b8fc(int unused0);
extern int func_0202e1e0(int x);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_022510d4(int a, int b, u32 limit) {
    int player = a & 1;
    u32 i = 0;
    int id;
    Ent *p;
    char *base;
    if (i < data_ov002_022cf09c[player].count) {
        base = data_ov002_022cf08c + (u32)player * 0x868;
        p = (Ent *)(base + 0x260);
        do {
            id = p->id;
            if (func_0202e1e0(id) != 0 && (u32)func_0202b8fc(id) <= limit && func_ov002_021ca360(a, id) != 0) {
                if (func_ov002_021b3ef8(a, 11, 0x12a1, p->hi * 2 + p->lo) == 0)
                    func_ov002_02253370(a, 13, i);
            }
            i++;
            p++;
        } while (i < *(u32 *)(base + 0x10));
    }
}
