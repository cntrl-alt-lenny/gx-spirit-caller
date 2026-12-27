extern int Ov002_FindCard(int copy);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern int func_ov002_02226268(void *effect, int a1);
extern unsigned char data_ov002_022cf1a4[];

int Ov002_ResolveUnionOrMarkRecordedCopy(unsigned short *self, int unused) {
    int result;
    unsigned int b1;
    int b0;

    switch (self[6]) {
    case 2:
        result = Ov002_FindCard(self[7]);
        b1 = (((unsigned short)result) >> 8) & 0xff;

        if (b1 <= 4) {
            b0 = result & 0xff;

            if (*(unsigned short *)(data_ov002_022cf1a4 + (b0 & 1) * 0x868 + b1 * 20) != 0) {
                Ov002_QueueAddSlotEffect(b0, b1, self[0], 2, 0);
            }
        }
        return 0;
    default:
        return func_ov002_02226268(self, unused);
    }
}
