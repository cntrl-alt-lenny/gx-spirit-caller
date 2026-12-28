typedef unsigned short u16;

extern unsigned int Ov002_FindCard(unsigned int copy);
extern void *Ov002_GetCardWord(int player, int area, int index);

void *Ov002_GetCardWordByCopy(int copy) {
    int v = Ov002_FindCard(copy);
    if (v == 0x1000)
        return 0;
    {
        u16 lo = (u16)v;
        int b1 = ((int)lo >> 8) & 0xff;
        /* unsigned shift required here (mwcc emits lsr, not asr) */
        u16 hi = (u16)((unsigned int)v >> 16);
        int b0 = v & 0xff;
        return Ov002_GetCardWord(b0, b1, (int)hi);
    }
}
