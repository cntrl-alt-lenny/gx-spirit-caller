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
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);
extern int Ov002_ResolveReviveSelf(struct Ov002287Self *effect, struct Ov002Effect *arg);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int onTop);
extern struct { char pad[0x5a8]; int state; } gOv002_Chain;
extern struct { unsigned count; char pad[0x864]; } gOv002_HandCounts[];
extern struct { char pad[0xb0]; unsigned short id; } gOv002_DuelRequestAndReply;
int Ov002_ResolveReviveSelfAndReturnHandCards(S021ff3bc *self, struct Ov002Effect *arg) {
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, arg) == 0) return 0;
        Ov002_ResolveReviveSelf((struct Ov002287Self *)self, arg);
        if (self->bit0 != self->bit11 && self->bit0 == self->bit9) {
            if (gOv002_HandCounts[(1 - self->bit0) & 1].count >= 2) return 0x7f;
        }
        return 0;
    case 0x7f:
        Ov002_BeginEventGroup();
        Ov002_RequestCardPrompt(1 - self->bit0, self->w0);
        return 0x7e;
    case 0x7c:
    case 0x7e:
        if (gOv002_HandCounts[(1 - self->bit0) & 1].count != 0)
            Ov002_RequestChooseHandCard(1 - self->bit0, self->w0);
        return gOv002_Chain.state - 1;
    case 0x7b:
    case 0x7d:
        if (gOv002_HandCounts[(1 - self->bit0) & 1].count != 0)
            Ov002_QueueMoveCopyHandToDeck(1 - self->bit0, gOv002_DuelRequestAndReply.id, 0);
        return gOv002_Chain.state - 1;
    case 0x7a:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
