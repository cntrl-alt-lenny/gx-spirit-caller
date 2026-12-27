typedef unsigned short u16;
typedef struct {
    u16 f0;
    u16 side : 1;
    u16 pad2 : 5;
    u16 kind : 6;
    u16 pad2b : 4;
    u16 pad4 : 6;
    u16 id : 9;
    u16 pad4b : 1;
} Obj;
typedef struct {
    u16 w0;
    u16 bit0 : 1;
    u16 pad1 : 13;
    u16 bit14 : 1;
    u16 pad15 : 1;
} S021ff3bc;
extern char data_ov002_022cf08c[];
extern int data_ov002_022d008c[];
extern int Ov002_FindInGrave(int player, int copy);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern void func_ov002_0227ab74(int player, void *card, int faceUp, int position,
        unsigned int sourceAndFlags);
int Ov002_ResolveRevivalJam(Obj *self, int arg1) {
    int idx;
    if (self->kind != 2) {
        unsigned char flag = (data_ov002_022d008c[0x33b] == self->side) + 1;
        Ov002_AddPlayerEffect(self->side, self->f0, (u16)((flag << 4) | 1), self->id);
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone((S021ff3bc *)self, arg1) == 0) return 0;
    idx = Ov002_FindInGrave(self->side, self->id);
    if (idx >= 0) {
        if (func_ov002_021c3304(self->side, self->side, idx) != 0) {
            func_ov002_0227ab74(self->side, data_ov002_022cf08c + (self->side & 1) * 0x868 + 0x418 + idx * 4, 1, 1, self->f0 << 16);
        }
    }
    return 0;
}
