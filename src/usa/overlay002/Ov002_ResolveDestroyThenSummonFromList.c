#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"

typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff400;
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_CanActivateSpecialSummonFromList(S021ff400 *effect, Ov002Effect *unused1);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
int Ov002_ResolveDestroyThenSummonFromList(S021ff400 *self, Ov002Effect *arg1) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_DestroySlots((Ov002Effect *)self,Ov002_GetFittingSlots(self))) return 0x7f;
        return 0x64;
    case 0x7f:
        if (!Ov002_CanActivateSpecialSummonFromList(self, arg1)) return 0x64;
        Ov002_ShowPrompt(self->bit0, MSG_LIST_TARGET);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(self->bit0, LIST_CHOOSE_ONE, self->w0, 0);
        return 0x7d;
    case 0x7d:
        func_ov002_0227acc8(self->bit0, Ov002_GetChosenListCard(), 1, 0);
        return 0x64;
    case 0x64:
        Ov002_AddPlayerEffect(self->bit0, self->w0, 1, 0);
        return 0;
    }
    return 0;
}
