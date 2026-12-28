#include "../game/ov002_effect.h"
#include "game/ov002_choice_ids.h"

typedef unsigned int u32;
typedef unsigned short u16;
extern struct { char pad[0x5b4]; int state; } gOv002_Chain;
extern struct { char pad[0xd44]; u32 count; } data_ov002_022d008c;
extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
struct Ov002CardWord;
extern struct Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
int Ov002_StartOptionalRemoveGraveSelection(Ov002Effect *self, Ov002Effect *arg) {
    u32 i;
    int result, value;
    switch (gOv002_Chain.state) {
    case 0: case 1: case 2:
        result = Ov002_StartOptionalActivation(self, arg);
        if (result != 1) return result;
        gOv002_Chain.state = 5;
        return 0;
    case 5:
        Ov002_ShowPrompt(self->player, MSG_REMOVE_FROM_GRAVE);
        gOv002_Chain.state++;
        return 0;
    case 6:
        value = Ov002_CountFittingSlots(self);
        Ov002_OpenCardList(self->player, ((value < 5 ? value : 5) < 0x20 ? (value < 5 ? value : 5) :
                0x20) + LIST_ADJUSTED_BASE, self->id, 0);
        gOv002_Chain.state++;
        return 0;
    case 7:
        Ov002_BeginEventGroup();
        for (i = 0; i < data_ov002_022d008c.count; i++) {
            Ov002_QueueRemoveFromPlayByGraveCopy(self->player, Ov002_GetListCardByOrder(i + 1), 0);
        }
        Ov002_EndEventGroup();
        self->removal.removedCount = data_ov002_022d008c.count;
        return 1;
    default: return 1;
    }
}


