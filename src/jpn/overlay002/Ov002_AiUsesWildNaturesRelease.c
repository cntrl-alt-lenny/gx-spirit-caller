struct Ov002Side {
    unsigned short pad0;
    unsigned short side : 1;
};

extern unsigned data_ov002_022cd444[];
extern int Ov002_EffectFitsSlot(void *a, int b, int c);
extern int Ov002_GetSlotDefense(int a, int b);

int Ov002_AiUsesWildNaturesRelease(struct Ov002Side *arg0) {
    int i;

    for (i = 0; i <= 4; i++) {
        if (Ov002_EffectFitsSlot(arg0, arg0->side, i) != 0 && data_ov002_022cd444[121 + i] > 1) {
            if (Ov002_GetSlotDefense(arg0->side, i) != 0)
                return 1;
        }
    }
    return 0;
}
