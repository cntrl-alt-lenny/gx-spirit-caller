typedef unsigned short u16;
struct Ov002Self;
struct Self { u16 f0; u16 bit0:1; u16 bits1:5; u16 rest:10; };
extern char data_ov002_022ce1a8[];
extern char data_ov002_022d0d8c[];
extern char data_ov002_022d008c[];
extern void func_ov002_021ae320(int a, int b);
extern int Ov002_DestroySlots(int a, int b);
extern int Ov002_DestroySlot(int arg0, int arg1, int arg2);
extern int func_ov002_021e95b0(struct Ov002Self *self, int player, int idx);
extern int func_ov002_021ef9d8(struct Ov002Self *self, int player, int idx);
extern unsigned int func_ov002_02257668(void *ctx, int (*cb)(void *, int, int));
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0226b168(int player, int slot);
int func_ov002_02229a64(struct Self *self) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        func_ov002_0226b168(self->bit0, self->bits1);
        return 0x7f;
    case 0x7f:
        switch (*(u16 *)(data_ov002_022d0d8c + 0xb0)) {
        case 1: case 2:
            Ov002_DestroySlots((int)self, func_ov002_02257668(self, (int (*)(void *, int, int))func_ov002_021e95b0));
            break;
        case 3: case 4: case 5:
            if (Ov002_CountSlotsWhere(self, func_ov002_021e95b0)) return 0x7e;
            break;
        case 6:
            Ov002_DestroySlots((int)self, func_ov002_02257668(self, (int (*)(void *, int, int))func_ov002_021ef9d8));
            break;
        }
        return 0;
    case 0x7e:
        func_ov002_021ae320(self->bit0, 0x62);
        Ov002_StartSlotSelection(self->bit0, self->f0, (int)func_ov002_021e95b0);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() == 0) return 0x7e;
        Ov002_DestroySlot((int)self, *(int *)(data_ov002_022d008c + 0xd70), *(int *)(data_ov002_022d008c + 0xd74) + *(int *)(data_ov002_022d008c + 0xd78));
        return 0;
    }
    return 0;
}

