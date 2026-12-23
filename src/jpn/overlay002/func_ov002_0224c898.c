extern unsigned int func_0202b824(int id);
extern void func_ov002_02253370(int player, int kind, int idx);
extern char data_ov002_022cf08c[];
struct CountRow { unsigned int count; char pad[0x864]; };
extern struct CountRow data_ov002_022cf0a0[];
struct Slot { unsigned int id:13; unsigned int rest:19; };
void func_ov002_0224c898(int a0, int a1, int player)
{
    unsigned int i = 0;
    struct Slot *slot;
    char *row;
    if (data_ov002_022cf0a0[player & 1].count <= i) return;
    row = data_ov002_022cf08c + (player & 1) * 0x868;
    slot = (struct Slot *)(row + 0x418);
    do {
        if (func_0202b824(slot->id) == 0x16)
            func_ov002_02253370(player, 14, i);
        i++;
        slot++;
    } while (i < *(unsigned int *)(row + 0x14));
}
