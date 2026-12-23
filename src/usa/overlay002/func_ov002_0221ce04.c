typedef unsigned short u16;
struct node;
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_0223de48(struct node *, int, int *);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void func_ov002_0226b114(unsigned int arg);
extern void func_ov002_021d46ac(u16 a0, u16 a1, u16 a2, u16 a3);
extern char data_ov002_022ce1a8[];
extern char data_ov002_022d008c[];
extern int data_ov002_022cd314[];
extern char data_ov002_022cf08c[];
struct bits { unsigned int id:13; unsigned int rest:19; };
int func_ov002_0221ce04(struct node *self) {
    int lo, hi;
    unsigned int packed;
    int player, slot;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (*(unsigned int *)(data_ov002_022d008c + 0xd0) & 1) return 0;
        if (!((*(unsigned int *)(data_ov002_022d008c + 0xd0) >> 1) & 1)) return 0;
        if (func_ov002_0223de48(self, 0, 0)) {
            packed = func_ov002_0223dda4(self, 0);
            lo = packed & 0xff;
            hi = ((u16)packed >> 8) & 0xff;
            if (func_ov002_02257564((int)self, lo, hi)) {
                player = data_ov002_022cd314[0];
                slot = data_ov002_022cd314[7];
                if (((struct bits *)(data_ov002_022cf08c + (player & 1) * 0x868 + slot * 20 + 0x30))->id) {
                    func_ov002_021d46ac((u16)((player ? 0x8000 : 0) | 0x19), (u16)slot, (u16)hi, (u16)lo);
                    return 0x7f;
                }
            }
        }
        return 0;
    case 0x7f:
        func_ov002_0226b114(1);
        return 0;
    default:
        return 0;
    }
}
