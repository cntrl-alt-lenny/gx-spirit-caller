#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct State { char pad[0x5a8]; int state; int selected; };
extern struct State gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern int Ov002_RunCanActivateTest(Ov002Effect *effect, Ov002Effect *context);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_RequestDieRoll(int player, int slot);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void Ov002_QueueRemoveSlotEffectForCopy(int copy, int effect, int all);
extern void Ov002_QueueAddSlotEffectForCopy(int copy, int effect, int kind, unsigned short value);
int Ov002_ResolveLevelConversionLab(Ov002Effect *self, Ov002Effect *arg1) {
    int selected, mode, value;
    Ov002CardWord *slot;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_RunCanActivateTest(self, arg1) == 0) return 0;
        if (gOv002_PlayerTypes[self->player] == 1) {
            Ov002_AiPickTarget(self->player, self->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_ShowPrompt(self->player, 0x49);
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked() == 0) return 0x80;
        selected = gOv002_Duel.selectedIndex;
        gOv002_Chain.selected = selected;
        slot = &gOv002_Duel.players[self->player & 1].hand[selected];
        Ov002_QueueShowHandCard(self->player, slot->index * 2 + slot->player);
        return 0x7e;
    case 0x7e:
        Ov002_RequestDieRoll(self->player, self->slot);
        return 0x7d;
    case 0x7d:
        mode = gOv002_Duel.replyValues[0];
        if (mode == 1) {
            Ov002_SendHandCardToGrave(self->player, &gOv002_Duel.players[self->player & 1].hand[gOv002_Chain.selected], 0);
        } else {
            slot = &gOv002_Duel.players[self->player & 1].hand[gOv002_Chain.selected];
            value = slot->index * 2 + slot->player;
            Ov002_QueueRemoveSlotEffectForCopy(value, self->id, 1);
            Ov002_QueueAddSlotEffectForCopy(value, self->id, 1, (u16)mode);
        }
        return 0;
    }
    return 0;
}
