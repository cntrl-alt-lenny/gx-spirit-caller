extern char data_ov002_022cf08c[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsFieldSpell(int a);

int Ov002_HasDirectAttackBlocker(int arg0) {
    int i;
    char *p = data_ov002_022cf08c + (arg0 & 1) * 0x868;
    for (i = 0; i < 5; i++, p += 0x14) {
        int r = Ov002_GetSlotCardId(arg0, i);
        if (r != 0) {
            unsigned int v = *(unsigned int *)(p + 0x40);
            unsigned int h = *(unsigned short *)(p + 0x38);
            if ((h & ~((v >> 6) & 1)) & ~(((v >> 1) | (v >> 2)) & 1)) {
                switch (r) {
                case 0x13cd:
                    if (Ov002_IsFieldSpell(0x10f4) != 0)
                        continue;
                    break;
                case 0x164e:
                    continue;
                }
            }
            return 1;
        }
    }
    return 0;
}
