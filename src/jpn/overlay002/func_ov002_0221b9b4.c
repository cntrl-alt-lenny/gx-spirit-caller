typedef unsigned short u16;
typedef struct {
    u16 f0;
    u16 side : 1;
    u16 rest2 : 15;
    u16 pad4 : 6;
    u16 id : 9;
    u16 rest4 : 1;
} Obj;
extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_IsTargetStillThere(Obj *self, int index, int *out);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void Ov002_QueueMoveCopyToSlot(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6);
extern void func_ov002_021d5c58(int a, int b, int c);
int func_ov002_0221b9b4(Obj *self) {
    int packed;
    int a, b, index;
    if (Ov002_FindInGrave(self->side, self->id) < 0) return 0;
    if (Ov002_FindFreeSpellZone(self->side) == -1) return 0;
    if (Ov002_IsTargetStillThere(self, 0, &packed) != 0) {
        a = (unsigned char)packed;
        b = (unsigned char)((u16)packed >> 8);
        if (func_ov002_02257564((int)self, a, b) != 0) {
            index = Ov002_FindFreeSpellZone(self->side);
            Ov002_QueueMoveCopyToSlot(self->side, 14, self->id, self->side, index, 1, 0);
            func_ov002_021d5c58(self->side, (u16)((unsigned char)self->side | ((unsigned char)index << 8)), (u16)((unsigned char)a | ((unsigned char)b << 8)));
        }
    }
    return 0;
}
