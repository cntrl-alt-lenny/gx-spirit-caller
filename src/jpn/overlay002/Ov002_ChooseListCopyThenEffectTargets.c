#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct SelfDE04 {
    u16 id;
    u16 side : 1;
    u16 pad : 13;
    u16 flip : 1;
    u16 rest : 1;
};
struct Key { u32 id : 13; u32 b : 1; u32 pad : 8; u32 a : 8; u32 rest : 2; };
struct Node0223def4;
struct State { char pad[0x5b4]; int state; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_GetChosenListArea(void);
extern void Ov002_AddListTarget(struct SelfDE04 *self, int arg1, int arg2, int arg3);
extern int Ov002_GetTargetCopy(struct Node0223def4 *effect, int index);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int Ov002_RunEffectChoice(void *effect, int previous);
int Ov002_ChooseListCopyThenEffectTargets(struct SelfDE04 *self, int arg1) {
    int side = self->side ^ self->flip;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (Ov002_CountListableCards(side, self->id, 0) == 0) return 1;
        Ov002_ShowPrompt(side, MSG_LIST_TARGET);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        Ov002_OpenCardList(side, LIST_CHOOSE_ONE, self->id, 0);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2: {
        struct Key *a = (struct Key *)Ov002_GetChosenListCard();
        int b = Ov002_GetChosenListArea();
        struct Key *c = (struct Key *)Ov002_GetChosenListCard();
        struct Key *d = (struct Key *)Ov002_GetChosenListCard();
        Ov002_AddListTarget(self, a->b, b, d->a * 2 + c->b);
        data_ov002_022ce1a8.state++;
        return 0;
    }
    case 3:
        self->id = data_ov002_022cf08c.records[Ov002_GetTargetCopy((struct Node0223def4 *)self, 0)].id;
        side = Ov002_RunEffectChoice(self, arg1);
        self->id = 0x1935;
        if (side == 0) return 0;
        data_ov002_022ce1a8.state = 0;
        return 1;
    default:
        return 1;
    }
}
