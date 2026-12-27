extern char data_ov002_022cf1a4[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern void Ov002_QueueRemoveSlotEffectByPair(int a, int b, int c, int d);

void Ov002_UnlinkViserDesOnControlChange(int arg0, int arg1) {
    int a = arg0 & 0xff;
    int b = (arg0 >> 8) & 0xff;
    int c = arg1 & 0xff;
    int r;
    if (a == c)
        return;
    if (*(unsigned short *)(data_ov002_022cf1a4 + (a & 1) * 0x868 + b * 20) == 0)
        return;
    if (Ov002_GetSlotCardId(a, b) != 0x14ac)
        return;
    r = Ov002_GetEquippedSlot(a, b);
    if (r == 0xffff)
        return;
    Ov002_QueueRemoveSlotEffectByPair(r & 0xff, ((unsigned short)r >> 8) & 0xff,
                        (unsigned short)((unsigned char)a | ((unsigned char)b << 8)), 1);
}
