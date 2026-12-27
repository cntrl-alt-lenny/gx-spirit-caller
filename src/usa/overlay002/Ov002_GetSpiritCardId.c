extern unsigned short data_ov002_022ca260[];

unsigned short Ov002_GetSpiritCardId(int spiritIndex) {
    return data_ov002_022ca260[spiritIndex];
}
