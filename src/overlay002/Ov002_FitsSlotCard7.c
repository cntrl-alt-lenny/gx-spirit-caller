extern char gOv002_Duel_SlotActive[];
extern int Ov002_GetSlotCardId(int player, int slot);

int Ov002_FitsSlotCard7(unsigned short *a, int b, int c) {
    unsigned short *entry = (unsigned short *)(gOv002_Duel_SlotActive + (b & 1) * 0x868 + c * 0x14);
    if (*entry != 0) {
        return *a == Ov002_GetSlotCardId(b, c);
    }
    return 0;
}
