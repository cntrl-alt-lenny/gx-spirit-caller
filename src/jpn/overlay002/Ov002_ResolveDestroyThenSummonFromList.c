#include "../game/ov002_effect.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"

extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveDestroyThenSummonFromList(Ov002Effect *effect, Ov002Effect *previous) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect))) {
            return 0x7f;
        }
        return 0x64;
    case 0x7f:
        if (!Ov002_CanActivateSpecialSummonFromList(effect, previous)) {
            return 0x64;
        }
        Ov002_ShowPrompt(effect->player, MSG_LIST_TARGET);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7d;
    case 0x7d:
        Ov002_StartSpecialSummonAskPosition(effect->player, Ov002_GetChosenListCard(), 1, 0);
        return 0x64;
    case 0x64:
        Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
        return 0;
    }
    return 0;
}
