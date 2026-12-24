extern unsigned int data_ov002_022cf0a0[];
extern char data_ov002_022cf08c[];
extern void Ov002_AddToCardList(int player, int kind, int index);

void func_ov002_0224b194(int player, int unused1, int unused2)
{
    unsigned int i = 0;
    unsigned int n = *(unsigned int *)((char *)data_ov002_022cf0a0 + (player & 1) * 0x868);
    if (n <= i)
        return;
    do {
        Ov002_AddToCardList(player, 14, i);
        i++;
    } while (i < *(unsigned int *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x14));
}
