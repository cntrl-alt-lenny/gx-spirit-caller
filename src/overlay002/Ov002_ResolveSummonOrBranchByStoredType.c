typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;
typedef struct { unsigned short f_0; unsigned short f_2; } Self02210104;
typedef struct {
    unsigned short id;
    unsigned short side : 1;
    unsigned short pad : 11;
    unsigned short kind : 2;
    unsigned short rest : 2;
    unsigned int unknown[4];
    int card;
} Self;
extern unsigned int Card_GetType(int id);
extern int Ov002_FindInHandById(int player, int arg1);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern int Ov002_ResolveLifePointChanges(Self02210104 *effect, int arg);
extern int Ov002_ResolveDestroyTarget(void *effect, int arg);
extern int Ov002_ResolveReviveGraveTarget(void *effect, int arg);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);
extern char data_ov002_022cf16c[];
int Ov002_ResolveSummonOrBranchByStoredType(Self *self, int arg) {
    int index;
    if (self->kind == 2) {
        index = Ov002_FindInHandById(self->side, self->id);
        if (index < 0) return 0;
        if (Ov002_CanActivateSpecialSummonWithFreeZone((S021ff3bc *)self, arg) == 0) return 0;
        if (func_ov002_021ca3f0(self->side, self->id) == 0) return 0;
        func_ov002_0227adb8(self->side, data_ov002_022cf16c + (self->side & 1) * 0x868 + 0x120 + index * 4, 1, self->id << 16);
        Ov002_AddPlayerEffect(self->side, self->id, 1, (unsigned short)self->card);
        return 0;
    }
    if (Card_GetType(self->card) == 0x16) return Ov002_ResolveLifePointChanges((Self02210104 *)self, arg);
    if (Card_GetType(self->card) == 0x17) return Ov002_ResolveDestroyTarget(self, arg);
    return Ov002_ResolveReviveGraveTarget(self, arg);
}

