typedef unsigned short u16;
extern int Ov002_CountActiveCardsOf(int, int, int);
extern void Ov002_QueueShowActiveCardEffects(int, int);
extern int Ov002_QueueLoseLifePointsByEffect(int, int, int, int);
extern void Ov002_QueueCommand(u16, u16, u16, u16);
extern void func_ov002_02244fe4(int, unsigned int);
extern void func_ov002_022538bc(int, int, int);
typedef union {
    unsigned int packed;
    struct { unsigned int amount:16; unsigned int side:1; unsigned int unused:15; } bits;
} Event;
void Ov002_QueueGainLifePoints(int side, int amount) {
    int other;
    int v;
    Event event;
    if (amount == 0) return;
    other = 1 - side;
    if (Ov002_CountActiveCardsOf(other, 0x1256, -1) != 0) {
        Ov002_QueueShowActiveCardEffects(other, 0x1256);
        Ov002_QueueLoseLifePointsByEffect(side, amount, 1, 0x1256);
        return;
    }
    if (amount > 0xffff) amount = 0xffff;
    v = side != 0 ? 0x8000 : 0;
    Ov002_QueueCommand((u16)(v | 0x24), (u16)amount, 4, 0);
    event.bits.side = side;
    event.bits.amount = amount;
    func_ov002_02244fe4(0x11, event.packed);
    func_ov002_022538bc(side, 0x144d, 1);
}
