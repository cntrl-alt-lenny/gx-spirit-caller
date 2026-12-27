#include "game/ov002_choice_ids.h"
#include "ov002_core.h"
struct CardD9 { unsigned id:13; unsigned flag:1; unsigned rest:8; unsigned number:8; unsigned end:2; };
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CanActivateFusionFromList(struct Ov002Self *effect);
extern int Ov002_ResolveFusionSummon(struct Ov002Self *effect, int previous);
int Ov002_ResolveInstantFusion(struct Ov002Self *self, int arg1) {
    unsigned short flags = *(unsigned short *)((char *)self + 2);
    unsigned player = self->b0 ^ ((unsigned)(flags << 17) >> 31);
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 0x80:
        if (Ov002_CanActivateFusionFromList(self) == 0) return 0;
        Ov002_ShowPrompt(self->b0, MSG_CHOOSE_FUSION);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, self->f0, 0);
        return 0x7e;
    case 0x7e:
        *(int *)(data_ov002_022ce288 + 0x69c) = ((struct CardD9 *)Ov002_GetChosenListCard())->id;
        {
            struct CardD9 *card = (struct CardD9 *)Ov002_GetChosenListCard();
            *(int *)(data_ov002_022ce288 + 0x6a0) = ((struct CardD9 *)Ov002_GetChosenListCard())->number * 2 + card->flag;
        }
        *(int *)(data_ov002_022ce288 + 0x6a4) = 0;
        *(int *)(data_ov002_022ce288 + 0x6b0) = 0;
        *(int *)(data_ov002_022ce288 + 0x6ac) = 0;
        *(int *)(data_ov002_022ce288 + 0x6b4) = 0;
        return 0x63;
    default:
        return Ov002_ResolveFusionSummon(self, arg1);
    }
}


