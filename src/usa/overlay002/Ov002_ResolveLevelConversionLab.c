#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 index:5; u16 rest:10; };
struct State { char pad[0x5a8]; int state; int selected; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int Ov002_RunCanActivateTest(void *effect, int context);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int,int,int));
extern void Ov002_ShowPrompt(int player, int text);
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_RequestDieRoll(int player, int slot);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void Ov002_QueueRemoveSlotEffectForCopy(int copy, int effect, int all);
extern void Ov002_QueueAddSlotEffectForCopy(int copy, int effect, int kind, unsigned short value);
int Ov002_ResolveLevelConversionLab(struct Self *self, int arg1) {
    int selected, mode, value;
    Ov002CardWord *slot;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_RunCanActivateTest(self, arg1) == 0) return 0;
        if (data_ov002_022cd664[self->side] == 1) {
            Ov002_AiPickTarget(self->side, self->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_ShowPrompt(self->side, 0x49);
            func_ov002_02259204((int)Ov002_GetOwnListableHandAction);
        }
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked() == 0) return 0x80;
        selected = data_ov002_022cf08c.selectedIndex;
        data_ov002_022ce1a8.selected = selected;
        slot = &data_ov002_022cf08c.players[self->side & 1].hand[selected];
        Ov002_QueueShowHandCard(self->side, slot->index * 2 + slot->player);
        return 0x7e;
    case 0x7e:
        Ov002_RequestDieRoll(self->side, self->index);
        return 0x7d;
    case 0x7d:
        mode = data_ov002_022cf08c.replyValues[0];
        if (mode == 1) {
            Ov002_SendHandCardToGrave(self->side, &data_ov002_022cf08c.players[self->side & 1].hand[data_ov002_022ce1a8.selected], 0);
        } else {
            slot = &data_ov002_022cf08c.players[self->side & 1].hand[data_ov002_022ce1a8.selected];
            value = slot->index * 2 + slot->player;
            Ov002_QueueRemoveSlotEffectForCopy(value, self->id, 1);
            Ov002_QueueAddSlotEffectForCopy(value, self->id, 1, (u16)mode);
        }
        return 0;
    }
    return 0;
}
