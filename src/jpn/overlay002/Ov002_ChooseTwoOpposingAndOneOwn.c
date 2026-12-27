#include "../game/ov002_duel.h"

struct Self {
    u16 f0;
    u16 b0 : 1;
    u16 rest : 15;
};
struct Self02243508;
struct State { char pad[0x5b8]; int phase; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_CountFittingSlotsOf(int effect, int player);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(struct Self *effect, int player, int slot);
extern int Ov002_FitsTwoOpposingThenOwn(struct Self02243508 *self, int arg1, int arg2);

int Ov002_ChooseTwoOpposingAndOneOwn(struct Self *self) {
    switch (data_ov002_022ce1a8.phase) {
    case 0:
        if (Ov002_CountFittingSlotsOf((int)self, 1 - self->b0) < 2) return 0;
        if (Ov002_CountFittingSlotsOf((int)self, self->b0) < 1) return 0;
        Ov002_ShowPrompt(self->b0, 0x64);
        Ov002_StartSlotSelection(self->b0, self->f0, (int)Ov002_FitsTwoOpposingThenOwn);
        data_ov002_022ce1a8.phase++;
        return 0;
    case 2:
        Ov002_StartSlotSelection(self->b0, self->f0, (int)Ov002_FitsTwoOpposingThenOwn);
        data_ov002_022ce1a8.phase++;
        return 0;
    case 4:
        Ov002_ShowPrompt(self->b0, 0x7c);
        Ov002_StartSlotSelection(self->b0, self->f0, (int)Ov002_FitsTwoOpposingThenOwn);
        data_ov002_022ce1a8.phase++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.phase++;
            return 0;
        }
        data_ov002_022ce1a8.phase--;
        return 0;
    }
    return 1;
}
