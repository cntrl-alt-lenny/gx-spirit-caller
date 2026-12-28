#include "../game/ov002_effect_steps.h"

enum { MULTIPLY_TOKEN = 0x14f8 };

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_CountFreeMonsterZones(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

/* Fills the free monster zones with tokens, one at each call. */
int Ov002_ResolveMultiply(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, MULTIPLY_TOKEN) == 0) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f: {
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0x7e;
        }
        Ov002CardWord token = {0};
        token.id = MULTIPLY_TOKEN;
        token.player = effect->player;
        Ov002_StartSpecialSummon(effect->player, &token, 1, 1, 1);
        return 0x7f;
    }
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
