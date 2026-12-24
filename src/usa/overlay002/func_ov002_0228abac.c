typedef struct {
    unsigned short bit0 : 1;
    unsigned short unused : 15;
} halfword_bit0_t;

struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *b, int zero);
extern int Ov002_EffectFitsSlot(void *a, int lo, int hi);

int func_ov002_0228abac(void *a, void *b) {
    if (b == 0) {
        return 0;
    }
    {
        halfword_bit0_t *hb = (halfword_bit0_t *)((char *)b + 2);
        halfword_bit0_t *ha = (halfword_bit0_t *)((char *)a + 2);
        if (hb->bit0 == ha->bit0) {
            return 0;
        }
    }
    {
        int result = Ov002_GetTargetSlot(b, 0);
        unsigned short val16 = (unsigned short)result;
        int lo = result & 0xff;
        int hi = (val16 >> 8) & 0xff;
        return Ov002_EffectFitsSlot(a, lo, hi);
    }
}
