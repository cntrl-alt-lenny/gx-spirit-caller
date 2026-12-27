extern int Card_IsMonster(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);
extern unsigned char data_ov002_022cf16c[];
int Ov002_CountFaceUpCardsOfExcept(int player, int want, int exclude)
{
    int i;
    int count = 0;
    if (Card_IsMonster(want)) {
        unsigned char *row = data_ov002_022cf16c + (player & 1) * 0x868;
        for (i = 0; i < 5; i++, row += 0x14) {
            if (Ov002_GetSlotCardId(player, i) > 0 && i != exclude && Ov002_SlotMatchesCardId(player, i, want) && *(unsigned short *)(row + 0x38)) {
                unsigned int v = *(unsigned int *)(row + 0x40);
                if ((((v >> 1) | (v >> 2)) & 1) == 0)
                    count++;
            }
        }
    } else {
        unsigned char *row = data_ov002_022cf16c + (player & 1) * 0x868 + 0x64;
        for (i = 5; i <= 10; i++, row += 0x14) {
            int check = Ov002_GetSlotCardId(player, i);
            if (check > 0 && i != exclude && check == want && *(unsigned short *)(row + 0x38)) {
                unsigned int v = *(unsigned int *)(row + 0x40);
                if ((((v >> 1) | (v >> 2)) & 1) == 0)
                    count++;
            }
        }
    }
    return count;
}

