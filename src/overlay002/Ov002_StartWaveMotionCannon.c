typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short field1_5 : 5;
    unsigned short pad6 : 10;
    char pad2[6];
    unsigned short fielda;
} S021f81cc;

extern unsigned short Ov002_GetSlotCounterBelowLimit(int player, int idx);
extern int Ov002_SendSlotWithoutSourceId(S021f81cc *, int, int);

int Ov002_StartWaveMotionCannon(S021f81cc *p) {
    p->fielda = Ov002_GetSlotCounterBelowLimit(p->bit0, p->field1_5);
    Ov002_SendSlotWithoutSourceId(p, p->bit0, p->field1_5);
    return 1;
}
