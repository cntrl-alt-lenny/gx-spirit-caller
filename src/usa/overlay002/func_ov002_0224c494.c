extern int Card_IsMonster(int x);
extern int func_ov002_021c3304(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0a0[];
struct Slot { unsigned int id:13; unsigned int rest:19; };

void func_ov002_0224c494(int player, int unused1, int unused2)
{
    unsigned int i;
    struct Slot *slot;
    char *row;
    int other = 1 - player;
    i = 0;
    if (*(unsigned int *)(data_ov002_022cf0a0 + (other & 1) * 0x868) <= i) return;
    row = data_ov002_022cf08c + (other & 1) * 0x868;
    slot = (struct Slot *)(row + 0x418);
    do {
        if (Card_IsMonster(slot->id) != 0 && func_ov002_021c3304(player, other, i) != 0)
            Ov002_AddToCardList(other, 0xe, i);
        i++;
        slot++;
    } while (i < *(unsigned int *)(row + 0x14));
}
