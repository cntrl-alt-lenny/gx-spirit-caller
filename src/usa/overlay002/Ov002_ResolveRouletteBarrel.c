#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 bit:1; u16 value:5; u16 rest:10; u16 pad[4]; u16 choice; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int Ov002_FitsSlotFaceUpGroupEffect(void *effect, int player, int slot);
extern void Ov002_RequestMultipleDiceRolls(int player, int slot, int count);
extern int Ov002_CountPlayerSlotsWhere(void *effect, int player, int (*test)(void *, int, int));
extern void Ov002_AskBetweenDieRolls(int text, unsigned int count, unsigned int rollMask);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_DestroySlot(int arg0, int arg1, int arg2);
int Ov002_ResolveRouletteBarrel(struct Self *self) {
    unsigned a, b;
    int i;
    switch (data_ov002_022ce1a8.state) {
    case 128:
        Ov002_RequestMultipleDiceRolls(self->bit, self->value, 2);
        return 127;
    case 127:
        b = data_ov002_022cf08c.replyValues[1];
        a = data_ov002_022cf08c.replyValues[0];
        if (a != b) {
            if (data_ov002_022cd664[self->bit] == 1) {
                if (a <= b) a = b;
                self->choice = a;
                if (Ov002_CountPlayerSlotsWhere(self, 1-self->bit, Ov002_FitsSlotFaceUpGroupEffect)) {
                    data_ov002_022cf08c.dialogResult = 1 << a;
                } else {
                    b = data_ov002_022cf08c.replyValues[1];
                    a = data_ov002_022cf08c.replyValues[0];
                    if (a >= b) a = b;
                    data_ov002_022cf08c.dialogResult = 1 << a;
                }
            } else {
                Ov002_AskBetweenDieRolls(0x140, 1, (1 << a) + (1 << b));
            }
        } else {
            data_ov002_022cf08c.dialogResult = 1 << a;
        }
        return 126;
    case 126:
        for (i = 1; i <= 6; i++) {
            if (data_ov002_022cf08c.dialogResult & (1 << i)) self->choice = i;
        }
        if (Ov002_CountSlotsWhere(self, Ov002_FitsSlotFaceUpGroupEffect) == 0) return 0;
        Ov002_ShowPrompt(self->bit, MSG_DESTROY_MONSTER);
        Ov002_StartSlotSelection(self->bit, self->id, (int)Ov002_FitsSlotFaceUpGroupEffect);
        return 125;
    case 125:
        if (Ov002_IsTargetPicked() == 0) return 126;
        Ov002_DestroySlot((int)self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
        return 0;
    default:
        return 0;
    }
}
