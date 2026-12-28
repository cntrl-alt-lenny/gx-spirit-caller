extern char gOv002_Duel_SlotFlags[];

/* Bit 10 of the slot's flags. */
int Ov002_IsTrapMonster(int player, int slot) {
    unsigned int flags =
            *(unsigned int *)(gOv002_Duel_SlotFlags + (player & 1) * 0x868 + slot * 20);

    return (flags >> 10) & 1;
}
