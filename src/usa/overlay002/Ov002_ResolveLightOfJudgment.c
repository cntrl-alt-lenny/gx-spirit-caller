#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

typedef struct { unsigned short bit0:1; unsigned short rest:15; } Bits;
typedef struct { unsigned short id; Bits flags; } Self;
typedef struct { char pad[0x5a8]; int state; } State;
extern State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern int Ov002_SendSlotToGrave(int a, int b, int c);
extern int Ov002_GetOpponentHandOrSlotAction(int a, int b, int c);
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int,int,int));

int Ov002_ResolveLightOfJudgment(Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (data_ov002_022cf08c.players[(1 - self->flags.bit0) & 1].handCount == 0) {
            if (Ov002_CountFittingSlots(self) == 0) return 0;
        }
        Ov002_QueueSetHandOpen(1 - self->flags.bit0, 1);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cd664[self->flags.bit0] == 1) {
            Ov002_AiPickTarget(self->flags.bit0, self->id, Ov002_GetOpponentHandOrSlotAction);
        } else {
            Ov002_ShowPrompt(self->flags.bit0, MSG_SEND_TO_GRAVE);
            func_ov002_02259204((int)Ov002_GetOpponentHandOrSlotAction);
        }
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            if (data_ov002_022cf08c.selectedArea == 0xb) {
                Ov002_SendHandCardToGrave(1 - self->flags.bit0,
                    &data_ov002_022cf08c.players[(1 - self->flags.bit0) & 1].hand[data_ov002_022cf08c.selectedIndex], 1);
            } else {
                Ov002_SendSlotToGrave((int)self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            }
            Ov002_QueueSetHandOpen(1 - self->flags.bit0, 0);
            return 0;
        }
        return 0x7f;
    default:
        return 0;
    }
}
