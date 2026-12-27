typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
    unsigned char pad4[16];
    unsigned pad20 : 9;
    unsigned bit9 : 1;
    unsigned pad22 : 1;
    unsigned bit11 : 1;
    unsigned rest : 20;
} S021ff3bc;
struct Ov002287Self;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern int Ov002_ResolveReviveSelf(struct Ov002287Self *effect, int arg);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, int flag);
extern struct { char pad[0x5a8]; int state; } data_ov002_022ce288;
extern struct { unsigned count; char pad[0x864]; } data_ov002_022cf178[];
extern struct { char pad[0xb0]; unsigned short id; } data_ov002_022d0e6c;
int Ov002_ResolveReviveSelfAndReturnHandCards(S021ff3bc *self, int arg) {
    switch (data_ov002_022ce288.state) {
    case 0x80:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg) == 0) return 0;
        Ov002_ResolveReviveSelf((struct Ov002287Self *)self, arg);
        if (self->bit0 != self->bit11 && self->bit0 == self->bit9) {
            if (data_ov002_022cf178[(1 - self->bit0) & 1].count >= 2) return 0x7f;
        }
        return 0;
    case 0x7f:
        func_ov002_021e2b3c();
        Ov002_RequestCardPrompt(1 - self->bit0, self->w0);
        return 0x7e;
    case 0x7c:
    case 0x7e:
        if (data_ov002_022cf178[(1 - self->bit0) & 1].count != 0)
            Ov002_RequestChooseHandCard(1 - self->bit0, self->w0);
        return data_ov002_022ce288.state - 1;
    case 0x7b:
    case 0x7d:
        if (data_ov002_022cf178[(1 - self->bit0) & 1].count != 0)
            Ov002_QueueMoveCopyHandToDeck(1 - self->bit0, data_ov002_022d0e6c.id, 0);
        return data_ov002_022ce288.state - 1;
    case 0x7a:
        func_ov002_021e2c5c();
        return 0;
    default:
        return 0;
    }
}
