#include "../game/ov002_duel.h"

struct S0223dad0 { u16 id; u16 side:1; u16 rest:15; char pad[2]; u16 lo:8; u16 hi:8; u16 arr[1]; };
struct GState { char pad[0x5b8]; int state; };
extern struct GState data_ov002_022ce1a8;

extern void Ov002_AppendEffectChoice(struct S0223dad0 *self, unsigned short val);
extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov002_RequestAttribute(int player, int effectId, int low, int high);
extern void Ov002_RequestMonsterType(int player, int effectId);
int Ov002_ChooseAbyssalDesignator(struct S0223dad0 *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0:
        Ov002_RequestAttribute(self->side, self->id, 1, 0xff);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        Ov002_AppendEffectChoice(self, data_ov002_022cf08c.replyValues[1]);
        Ov002_RequestCardPromptWithValue(1 - self->side, 0x171f, data_ov002_022cf08c.replyValues[1]);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        Ov002_RequestMonsterType(self->side, self->id);
        data_ov002_022ce1a8.state++;
        return 0;
    case 3:
        Ov002_AppendEffectChoice(self, data_ov002_022cf08c.replyValues[0]);
        Ov002_RequestCardPromptWithValue(1 - self->side, 0x1357, data_ov002_022cf08c.replyValues[0]);
        data_ov002_022ce1a8.state++;
        return 0;
    }
    return 1;
}
