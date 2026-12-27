typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;
struct Self {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short rest : 15;
    unsigned short w4;
    unsigned short low6 : 8;
    unsigned short count : 8;
    unsigned short copies[1];
};
struct State { char pad[0x5a8]; int state; int index; };
extern struct State data_ov002_022ce288;
extern char data_ov002_022cf16c[];
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindInGrave(int player, int copy);
extern int func_ov002_021c33e4(int player, int gravePlayer, int graveIndex);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveRopeOfLife(struct Self *self, int unused1) {
    int graveIndex;
    int result;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        result = Ov002_CanActivateSpecialSummonWithFreeZone((S021ff3bc *)self, unused1);
        if (result == 0) return 0;
        func_ov002_021e2b3c();
        data_ov002_022ce288.index = 0;
        return 0x7f;
    case 0x7f:
        if (data_ov002_022ce288.index < self->count && Ov002_CountFreeMonsterZones(self->bit0) != 0) {
            graveIndex = Ov002_FindInGrave(self->bit0, self->copies[data_ov002_022ce288.index]);
            if (graveIndex >= 0 && func_ov002_021c33e4(self->bit0, self->bit0, graveIndex) != 0) {
                func_ov002_0227adb8(self->bit0, data_ov002_022cf16c + (self->bit0 & 1) * 0x868 +
                        0x418 + graveIndex * 4, 1, self->w0 << 16);
            }
            data_ov002_022ce288.index++;
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        func_ov002_021e2c5c();
        return 0;
    default:
        return 0;
    }
}
