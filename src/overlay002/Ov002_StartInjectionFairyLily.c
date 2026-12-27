typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short field1_5 : 5;
    unsigned short pad6 : 10;
} S021f639c;

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern int Ov002_StartPayLifePoints(S021f639c *effect, int);

int Ov002_StartInjectionFairyLily(S021f639c *p, int arg1) {
    Ov002_QueueAddSlotEffect(p->bit0, p->field1_5, p->w0, 4, 0);
    return Ov002_StartPayLifePoints(p, arg1);
}
