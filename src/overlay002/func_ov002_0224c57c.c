extern int func_0202e234(int x);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void func_ov002_02253458(int player, int kind, int idx);
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf180[];
struct Slot { unsigned int id:13; unsigned int rest:19; };

void func_ov002_0224c57c(int player)
{
    unsigned int i;
    struct Slot *slot;
    char *row;
    int other = 1 - player;
    i = 0;
    if (*(unsigned int *)(data_ov002_022cf180 + (other & 1) * 0x868) <= i) return;
    row = data_ov002_022cf16c + (other & 1) * 0x868;
    slot = (struct Slot *)(row + 0x418);
    do {
        if (func_0202e234(slot->id) != 0 && func_ov002_021c33e4(player, other, i) != 0)
            func_ov002_02253458(other, 0xe, i);
        i++;
        slot++;
    } while (i < *(unsigned int *)(row + 0x14));
}
