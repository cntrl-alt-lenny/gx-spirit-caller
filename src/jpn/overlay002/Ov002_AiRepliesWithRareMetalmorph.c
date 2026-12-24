typedef struct {
    unsigned short w0;
    unsigned short w2_0 : 1;
    unsigned short w2_1 : 15;
    unsigned short w4;
    unsigned short w6_0 : 8;
    unsigned short w6_1 : 8;
} S;

extern int Card_GetType(int id);
extern int Ov002_GetTargetSlot(void *, int);
extern int Ov002_EffectFitsSlot(void *, int, int);

int Ov002_AiRepliesWithRareMetalmorph(S *a, S *b)
{
    if (b == 0) {
        return 0;
    }
    if (b->w2_0 == a->w2_0) {
        return 0;
    }
    if (Card_GetType(b->w0) != 0x16) {
        return 0;
    }
    if (b->w6_0 == 1) {
        if ((unsigned char)((unsigned short)Ov002_GetTargetSlot(b, 0) >> 8) <= 10) {
            int v = Ov002_GetTargetSlot(b, 0);
            unsigned char hi = (unsigned short)v >> 8;
            unsigned char lo = v;
            if (lo == a->w2_0) {
                if (Ov002_EffectFitsSlot(a, lo, hi) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
