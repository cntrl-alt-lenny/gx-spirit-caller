#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int state; };
struct Self02240a10;
extern int data_ov002_022cd664[];
extern struct State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_AddTarget(struct Self *effect, int player, int slot);
extern int Ov002_FitsTwoOwnThenOpponent(struct Self02240a10 *self, int arg1, int arg2);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiPickFittingMonsterExcept(int effect, int player, int attackOrder,
        int defenceOrder, int skipSlot);
int Ov002_ChooseTwoProngedAttack(struct Self *self) {
    int first, second;
    if (data_ov002_022cd664[self->side] == 1) {
        first = Ov002_AiPickFittingMonsterExcept((int)self, self->side, -1, -1, -1);
        if (first < 0) return 1;
        Ov002_AddTarget(self, self->side, first);
        second = Ov002_AiPickFittingMonsterExcept((int)self, self->side, -1, -1, first);
        if (second < 0) return 1;
        Ov002_AddTarget(self, self->side, second);
        second = Ov002_AiPickFittingMonsterExcept((int)self, 1-self->side, 1, 0, -1);
        if (second < 0) return 1;
        Ov002_AddTarget(self, 1-self->side, second);
        return 1;
    }
    switch (data_ov002_022ce1a8.state) {
    case 0:
        Ov002_ShowPrompt(self->side, 0x82);
        Ov002_StartSlotSelection(self->side, self->id, (int)Ov002_FitsTwoOwnThenOpponent);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        Ov002_ShowPrompt(self->side, 0x83);
        Ov002_StartSlotSelection(self->side, self->id, (int)Ov002_FitsTwoOwnThenOpponent);
        data_ov002_022ce1a8.state++;
        return 0;
    case 4:
        Ov002_ShowPrompt(self->side, 0x84);
        Ov002_StartSlotSelection(self->side, self->id, (int)Ov002_FitsTwoOwnThenOpponent);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1: case 3: case 5:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
        }
        return 0;
    }
    return 1;
}
