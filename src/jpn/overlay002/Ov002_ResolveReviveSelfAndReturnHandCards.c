#include "../game/ov002_effect.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_ResolveReviveSelf(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int onTop);
extern struct { char pad[0x5a8]; int state; } gOv002_Chain;
extern struct { unsigned count; char pad[0x864]; } gOv002_HandCounts[];
extern struct { char pad[0xb0]; unsigned short id; } gOv002_DuelRequestAndReply;
int Ov002_ResolveReviveSelfAndReturnHandCards(Ov002Effect *self, Ov002Effect *arg) {
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg) == 0) return 0;
        Ov002_ResolveReviveSelf(self, arg);
        if (self->player != self->valueBit11 && self->player == self->eventPlayer) {
            if (gOv002_HandCounts[(1 - self->player) & 1].count >= 2) return 0x7f;
        }
        return 0;
    case 0x7f:
        Ov002_BeginEventGroup();
        Ov002_RequestCardPrompt(1 - self->player, self->id);
        return 0x7e;
    case 0x7c:
    case 0x7e:
        if (gOv002_HandCounts[(1 - self->player) & 1].count != 0)
            Ov002_RequestChooseHandCard(1 - self->player, self->id);
        return gOv002_Chain.state - 1;
    case 0x7b:
    case 0x7d:
        if (gOv002_HandCounts[(1 - self->player) & 1].count != 0)
            Ov002_QueueMoveCopyHandToDeck(1 - self->player, gOv002_DuelRequestAndReply.id, 0);
        return gOv002_Chain.state - 1;
    case 0x7a:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
