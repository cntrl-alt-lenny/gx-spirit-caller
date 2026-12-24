/* If either player has card 0x16D4 active, that player needs a card of type 0x16
 * in the graveyard as well as passing the four slot checks. */

extern char data_ov002_022d016c[];
extern int Ov002_SlotHasEffect(int player, int kind, int code);
extern int Ov002_CountActiveCardsOf(int player, int code, int arg);
extern int Ov002_CountInGraveByType(int player, int code);

int func_ov002_02259f98(int player) {
    if (*(int *)(data_ov002_022d016c + 0xCF0) == 0)
        return 0;
    if (Ov002_SlotHasEffect(player, 0xB, 0x13EB) != 0)
        return 0;
    if (Ov002_SlotHasEffect(player, 0xB, 0x1475) != 0)
        return 0;
    if (Ov002_SlotHasEffect(player, 0xB, 0x15F0) != 0)
        return 0;
    if (Ov002_SlotHasEffect(player, 0xB, 0x173F) != 0)
        return 0;
    if (Ov002_CountActiveCardsOf(0, 0x16D4, -1) != 0 && Ov002_CountInGraveByType(0, 0x16) == 0)
        return 0;
    if (Ov002_CountActiveCardsOf(1, 0x16D4, -1) != 0 && Ov002_CountInGraveByType(1, 0x16) == 0)
        return 0;
    return 1;
}
