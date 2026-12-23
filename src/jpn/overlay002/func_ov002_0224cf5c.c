extern int func_0202e1e0(int x);
extern int func_0202e3d8(int x);
extern int func_ov002_021c3304(int player, int side, int index);
extern void func_ov002_02253370(int player, int kind, int idx);
extern char data_ov002_022cf08c[];
struct CountRow { unsigned int count; char pad[0x864]; };
extern struct CountRow data_ov002_022cf0a0[];
struct Slot { unsigned int id:13; unsigned int rest:19; };
void func_ov002_0224cf5c(int player)
{
    unsigned int i = 0;
    struct Slot *slot;
    char *row;
    if (data_ov002_022cf0a0[player & 1].count <= i) return;
    row = data_ov002_022cf08c + (player & 1) * 0x868;
    slot = (struct Slot *)(row + 0x418);
    do {
        int id = slot->id;
        if (func_0202e1e0(id) != 0 && func_0202e3d8(id) != 0 && func_ov002_021c3304(player, player, i) != 0)
            func_ov002_02253370(player, 14, i);
        i++;
        slot++;
    } while (i < *(unsigned int *)(row + 0x14));
}

