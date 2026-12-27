#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf098[];
extern char data_ov002_022d0d8c[];
extern void Ov002_DiscardHandCard(int, int, int);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);
extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);

int Ov002_ResolveDiscardChosenOpponentCard(Ov002Effect *effect) {
    int v = effect->targets[0] & 1;
    int mode;

    if (effect->effectNegated) {
        return 0;
    }
    mode = EFFECTS.resolveResult;
    if (mode != 0x7f) {
        if (mode == 0x80) {
            if (v == effect->player) {
                Ov002_RequestDiscard(v, 1, 0, 0);
                return 0;
            }
            if (*(int *)(data_ov002_022cf098 + ((1 - effect->player) & 1) * 0x868) == 0) {
                return 0;
            }
            Ov002_RequestChooseOtherHandCard(effect->player, effect->id, 1);
            return 0x7f;
        }
    } else {
        Ov002_DiscardHandCard(1 - effect->player, *(u16 *)(data_ov002_022d0d8c + 0xb0), 1);
        return 0;
    }
    return 0;
}
