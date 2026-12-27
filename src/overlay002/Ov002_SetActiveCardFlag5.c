extern int Card_IsMonster(int id);
extern int Ov002_IsCardActiveAt(int player, int slot, int id);
extern char data_ov002_022cf16c[];

void Ov002_SetActiveCardFlag5(int player, int arg)
{
    int i;
    int end;
    char *p;

    if (Card_IsMonster(arg) != 0) {
        i = 0;
        end = 4;
    } else {
        i = 5;
        end = 9;
    }
    if (i > end) {
        return;
    }
    p = data_ov002_022cf16c + (player & 1) * 0x868 + i * 0x14;
    do {
        if (Ov002_IsCardActiveAt(player, i, arg) != 0) {
            *(unsigned int *)(p + 0x40) |= 0x20;
        }
        i++;
        p += 0x14;
    } while (i <= end);
}
