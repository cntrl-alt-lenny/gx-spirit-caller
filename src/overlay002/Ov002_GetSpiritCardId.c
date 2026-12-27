extern unsigned short data_ov002_022ca370[];

unsigned short Ov002_GetSpiritCardId(int spiritIndex) {
    return data_ov002_022ca370[spiritIndex];
}
