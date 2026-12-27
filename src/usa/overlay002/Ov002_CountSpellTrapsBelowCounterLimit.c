typedef unsigned short u16;

extern char data_ov002_022cf08c[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanIncreaseSlotCounter(int player, int i);

int Ov002_CountSpellTrapsBelowCounterLimit(int player, int target) {
    int i;
    int count = 0;
    char *row = data_ov002_022cf08c + (player & 1) * 0x868 + 0x64;
    for (i = 5; i <= 10; i++, row += 0x14) {
        int r = Ov002_GetSlotCardId(player, i);
        if (r > 0 && r == target) {
            unsigned int f40 = *(unsigned int *)(row + 0x40);
            u16 f38 = *(u16 *)(row + 0x38);
            if ((f38 & ~((f40 >> 6) & 1) & ~(((f40 >> 1) | (f40 >> 2)) & 1)) != 0) {
                if (Ov002_CanIncreaseSlotCounter(player, i) != 0) {
                    count++;
                }
            }
        }
    }
    return count;
}
