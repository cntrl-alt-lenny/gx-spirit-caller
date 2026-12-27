#include "game/ov002_choice_ids.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 id; u16 bit0:1; u16 rest:15; u16 pad[4]; u16 count; } Self;
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce288;
extern struct { char pad[0xd44]; u32 count; } data_ov002_022d016c;
extern int Ov002_StartOptionalActivation(Self *effect, int previous);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern u32 *Ov002_GetListCardByOrder(int order);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_CountFittingSlots(void *effect);
int Ov002_StartOptionalRemoveGraveSelection(Self *self, int arg) {
    u32 i;
    int result, value;
    switch (data_ov002_022ce288.state) {
    case 0: case 1: case 2:
        result = Ov002_StartOptionalActivation(self, arg);
        if (result != 1) return result;
        data_ov002_022ce288.state = 5;
        return 0;
    case 5:
        Ov002_ShowPrompt(self->bit0, MSG_REMOVE_FROM_GRAVE);
        data_ov002_022ce288.state++;
        return 0;
    case 6:
        value = Ov002_CountFittingSlots(self);
        Ov002_OpenCardList(self->bit0, ((value < 5 ? value : 5) < 0x20 ? (value < 5 ? value : 5) :
                0x20) + LIST_ADJUSTED_BASE, self->id, 0);
        data_ov002_022ce288.state++;
        return 0;
    case 7:
        func_ov002_021e2b3c();
        for (i = 0; i < data_ov002_022d016c.count; i++) {
            Ov002_QueueRemoveFromPlayByGraveCopy(self->bit0, Ov002_GetListCardByOrder(i + 1), 0);
        }
        func_ov002_021e2c5c();
        self->count = data_ov002_022d016c.count;
        return 1;
    default: return 1;
    }
}


