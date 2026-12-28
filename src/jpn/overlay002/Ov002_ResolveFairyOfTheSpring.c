#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_ReturnGraveCardToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveFairyOfTheSpring(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int index = Ov002_FindInGrave(effect->player, Ov002_GetTargetCopy(effect, 0));
        if (index < 0) {
            return 0;
        }
        Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player,
                &DUEL.players[effect->player & 1].grave[index]);
        return 0x7f;
    }
    case 0x7f: {
        u32 copy = Ov002_GetTargetCopy(effect, 0);
        Ov002_AddPlayerEffect(effect->player, effect->id, 1, (u16)copy);
        return 0;
    }
    }
    return 0;
}
