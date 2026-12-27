extern int data_021a823c;
extern void CARD_UnlockRom(unsigned short lockId);
extern void CARD_LockRom(unsigned short lockId);

int FSi_RomArchiveProc(int unused, int cmd) {
    switch (cmd) {
    case 9:
        CARD_LockRom(data_021a823c);
        return 0;
    case 10:
        CARD_UnlockRom(data_021a823c);
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}
