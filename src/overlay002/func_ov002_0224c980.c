extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int kind, int idx);
extern char data_ov002_022cf16c[];
struct CountRow { unsigned int count; char pad[0x864]; };
extern struct CountRow data_ov002_022cf180[];
struct Slot { unsigned int id:13; unsigned int rest:19; };
void func_ov002_0224c980(int a0, int a1, int player)
{
    unsigned int i = 0;
    struct Slot *slot;
    char *row;
    if (data_ov002_022cf180[player & 1].count <= i) return;
    row = data_ov002_022cf16c + (player & 1) * 0x868;
    slot = (struct Slot *)(row + 0x418);
    do {
        if (func_0202b878(slot->id) == 0x16)
            func_ov002_02253458(player, 14, i);
        i++;
        slot++;
    } while (i < *(unsigned int *)(row + 0x14));
}
