typedef unsigned short u16;

struct BitField2 {
    u16 bit0 : 1;
    u16 _rest : 15;
};

extern int Ov002_IsTargetStillThere(void *a, int b, int c);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *a, int b);
extern int func_ov002_021c1d64(void *a, int b, int c);
extern void Ov002_QueueCommand(u16 a, u16 b, u16 c, u16 d);

int Ov002_ResolveNegateAttack(void *arg0) {
    int packed;
    int byte1, byte2;
    struct BitField2 *bf;

    if (Ov002_IsTargetStillThere(arg0, 0, 0)) {
        packed = Ov002_GetTargetSlot(arg0, 0);
        byte1 = (unsigned char)packed;
        byte2 = (unsigned char)(((unsigned short)packed) >> 8);
        if (!func_ov002_021c1d64(arg0, byte1, byte2)) {
            Ov002_QueueCommand((u16)((byte1 != 0 ? 0x8000 : 0) | 0x1b), (u16)byte2, 1, 0);

            bf = (struct BitField2 *)((char *)arg0 + 2);
            Ov002_QueueCommand((u16)((bf->bit0 != 0 ? 0x8000 : 0) | 0x1c), 0, 0, 0);
        }
    }
    return 0;
}
