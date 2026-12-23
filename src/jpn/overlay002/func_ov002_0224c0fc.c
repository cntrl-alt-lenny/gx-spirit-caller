extern unsigned int func_0202b854(int id);
extern int func_020307b4(int id);
extern int func_02030b30(int a0);
extern int func_ov002_021ca310(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
extern char data_ov002_022cf08c[];
struct CountRow { unsigned int count; char pad[0x864]; };
extern struct CountRow data_ov002_022cf0a4[];
struct Slot { unsigned int id:13; unsigned int rest:19; };
void func_ov002_0224c0fc(int player, int unused, unsigned int type)
{
    unsigned int i = 0;
    struct Slot *slot;
    char *row;
    if (data_ov002_022cf0a4[player & 1].count <= i) return;
    row = data_ov002_022cf08c + (player & 1) * 0x868;
    slot = (struct Slot *)(row + 0x3a0);
    do {
        int id = slot->id;
        if (type == func_0202b854(id) && func_020307b4(id) != 0 && func_02030b30(id) != 0 && func_ov002_021ca310(player, id) != 0)
            func_ov002_02253370(player, 12, i);
        i++;
        slot++;
    } while (i < *(unsigned int *)(row + 0x18));
}
