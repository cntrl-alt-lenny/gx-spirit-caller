#include "game/ov002_choice_ids.h"

typedef struct { unsigned short id; unsigned short bit0:1; unsigned short rest:15; } Self;
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce1a8;
extern struct { char pad[0xd70]; int a; int b; int c; } data_ov002_022d008c;
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_SendSlotWithoutSourceId(void *arg0, int arg1, int arg2);
extern int Ov002_GetHandSendCostCount(unsigned short *p);
extern int Ov002_EffectFitsSlot(int effect, int player, int slot);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly);
int Ov002_StartTranscendentWings(Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0:
        Ov002_ShowPrompt(self->bit0, MSG_SEND_TO_GRAVE);
        Ov002_StartSlotSelection(self->bit0, self->id, (int)Ov002_EffectFitsSlot);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_SendSlotWithoutSourceId(self, data_ov002_022d008c.a, data_ov002_022d008c.b + data_ov002_022d008c.c);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
            return 0;
        }
    case 2:
        Ov002_RequestSendHandAsCost(self->bit0, Ov002_GetHandSendCostCount(&self->id), 0, 0);
        return 1;
    default:
        return 1;
    }
}
