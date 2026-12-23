typedef unsigned int u32;
struct Card { u32 id:13; u32 rest:19; };
extern unsigned int func_0202b854(int id);
extern int func_020307b4(int id);
extern int func_02030b30(int a0);
extern int func_ov002_021ca310(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
extern char data_ov002_022cf08c[];
struct CountRow { u32 count; char pad[0x864]; };
extern struct CountRow data_ov002_022cf0a4[];
void func_ov002_0224c920(int player) {
    u32 i;
    int side = player & 1;
    int off = side * 0x868;
    i = 0;
    if (data_ov002_022cf0a4[side].count <= i) return;
    {
        struct Card *p;
        char *base = off + data_ov002_022cf08c;
        p = (struct Card *)(base + 0x3a0);
        do {
            int id = p->id;
            if ((int)func_0202b854(id) <= 6 && func_020307b4(id) && func_02030b30(id) && func_ov002_021ca310(player, id))
                func_ov002_02253370(player, 12, i);
            i++;
            p++;
        } while (i < *(u32 *)(base + 0x18));
    }
}


