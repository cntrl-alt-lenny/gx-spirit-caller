extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1ac[];

int Ov002_IsSlotFaceUpWithoutFlags1Or2(int player, int idx) {
    unsigned off = (player & 1) * 0x868U;
    int slot = idx * 20;
    int result = 0;
    if (*(unsigned short *)(data_ov002_022cf1a4 + off + slot)) {
        unsigned int flags = *(unsigned int *)(data_ov002_022cf1ac + (player & 1) * 0x868 + slot);
        if (!(((flags >> 1) | (flags >> 2)) & 1))
            result = 1;
    }
    return result;
}
