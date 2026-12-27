#include "../game/ov002_duel.h"

struct Arg { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int mode; unsigned int flags; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int Ov002_AskForDieFaces(int text, int count);
extern int Ov002_DrawCards(int player, int count);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov002_RequestDieRoll(int player, int slot);
int Ov002_ResolveSixthSense(struct Arg *self) {
    switch (data_ov002_022ce1a8.mode) {
    case 0x80:
        if (data_ov002_022cd664[self->side] == 1) {
            data_ov002_022cf08c.dialogResult = 0x60;
        } else {
            Ov002_AskForDieFaces(0x128, 2);
        }
        return 0x7f;
    case 0x7f:
        data_ov002_022ce1a8.flags = data_ov002_022cf08c.dialogResult;
        Ov002_RequestCardPromptWithValue(1-self->side, self->id, data_ov002_022cf08c.dialogResult);
        return 0x7e;
    case 0x7e:
        Ov002_RequestDieRoll(1-self->side, -1);
        return 0x7d;
    case 0x7d: {
        int index = data_ov002_022cf08c.replyValues[0];
        unsigned int flags = data_ov002_022ce1a8.flags;
        if (flags & (1 << index)) {
            Ov002_DrawCards(self->side, index);
        } else {
            Ov002_SendDeckTopToGrave(self->side, index, 0);
        }
        return 0;
    }
    default: return 0;
    }
}
