#include "../game/ov002_duel.h"

typedef struct { unsigned short f0; unsigned short f2; } Self;
typedef struct { char pad[0x5b8]; int state; } State;
extern State data_ov002_022ce1a8;

extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, int filter);
extern int Ov002_FitsUnchosenSlot(void *arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(Self *effect, int player, int slot);
int Ov002_ChooseDistinctModeTenSlots(Self *self) {
    char buf[0x100];
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (Ov002_CountFittingSlots(self) < 2) return 1;
        Ov002_FormatDialogNumber(buf, (const char *)0xa1, 2);
        Ov002_ShowPrompt((unsigned)(self->f2 << 31) >> 31, (int)buf);
    case 2:
        Ov002_StartKind10SlotSelection((unsigned)(self->f2 << 31) >> 31, self->f0, (int)Ov002_FitsUnchosenSlot);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
            return 0;
        }
    default: return 1;
    }
}
