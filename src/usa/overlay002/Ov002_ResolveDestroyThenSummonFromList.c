#include "../game/ov002_effect.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"

extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
int Ov002_ResolveDestroyThenSummonFromList(Ov002Effect *self, Ov002Effect *arg1) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_DestroySlots(self,Ov002_GetFittingSlots(self))) return 0x7f;
        return 0x64;
    case 0x7f:
        if (!Ov002_CanActivateSpecialSummonFromList(self, arg1)) return 0x64;
        Ov002_ShowPrompt(self->player, MSG_LIST_TARGET);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(self->player, LIST_CHOOSE_ONE, self->id, 0);
        return 0x7d;
    case 0x7d:
        Ov002_StartSpecialSummonAskPosition(self->player, Ov002_GetChosenListCard(), 1, 0);
        return 0x64;
    case 0x64:
        Ov002_AddPlayerEffect(self->player, self->id, 1, 0);
        return 0;
    }
    return 0;
}
