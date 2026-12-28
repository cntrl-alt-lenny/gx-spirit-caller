extern struct {
    char pad[0xa64];
    unsigned int settings;
} gSave;

extern unsigned short gOv002_SpiritCardIds[];

int Ov002_IsCurrentSpiritCard(unsigned short cardId) {
    int spiritNumber = (gSave.settings & 0x1f00000) >> 20;

    if (spiritNumber > 0 && gOv002_SpiritCardIds[spiritNumber - 1] == cardId) {
        return 1;
    }
    return 0;
}
