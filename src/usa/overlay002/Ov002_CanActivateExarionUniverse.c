typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 f0;
    u16 bit0 : 1;
    u16 idx : 5;
    u16 kind : 6;
    u16 pad : 4;
} Obj;

typedef struct {
    int pad0;
    int a;
    int b;
    int pad1[4];
    int c;
    int d;
} St;

extern St gOv002_Battle;
extern int data_ov002_022d008c[];
extern char data_ov002_022cf0c2[];
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);

int Ov002_CanActivateExarionUniverse(Obj *self) {
    if ((u16)(self->kind + 0xffee) <= 1) {
        if (*(int *)((char *)data_ov002_022d008c + 0xcec) != self->bit0) {
            return 0;
        }
        if (*(int *)((char *)&gOv002_Battle + 0x1c) != self->idx) {
            return 0;
        }
        if (Ov002_SlotHasEffect(self->bit0, self->idx, self->f0) != 0) {
            return 0;
        }
        if (gOv002_Battle.b != 0) {
            return 0;
        }
        return *(u16 *)(data_ov002_022cf0c2 + (gOv002_Battle.a & 1) * 0x868 + gOv002_Battle.d * 0x14) != 0;
    }
    return 0;
}
