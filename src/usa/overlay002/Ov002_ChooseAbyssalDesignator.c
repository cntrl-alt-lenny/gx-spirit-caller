#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct GState { char pad[0x5b8]; int state; };
extern struct GState gOv002_Chain;

extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov002_RequestAttribute(int player, int effectId, int count, int allowedAttributes);
extern void Ov002_RequestMonsterType(int player, int effectId);
int Ov002_ChooseAbyssalDesignator(Ov002Effect *self) {
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_RequestAttribute(self->player, self->id, 1, 0xff);
        gOv002_Chain.state++;
        return 0;
    case 1:
        Ov002_AppendEffectChoice(self, gOv002_Duel.replyValues[1]);
        Ov002_RequestCardPromptWithValue(1 - self->player, 0x171f, gOv002_Duel.replyValues[1]);
        gOv002_Chain.state++;
        return 0;
    case 2:
        Ov002_RequestMonsterType(self->player, self->id);
        gOv002_Chain.state++;
        return 0;
    case 3:
        Ov002_AppendEffectChoice(self, gOv002_Duel.replyValues[0]);
        Ov002_RequestCardPromptWithValue(1 - self->player, 0x1357, gOv002_Duel.replyValues[0]);
        gOv002_Chain.state++;
        return 0;
    }
    return 1;
}
