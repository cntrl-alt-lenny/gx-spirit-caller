#include "../game/ov002_effect_steps.h"

extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

int Ov002_StartRemoveChosenGraveCards(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    u32 i;
    int n = 2;
    int op = effect->id;

    if (op == 0x18f8) {
        n = SLOT(effect->player, effect->slot).counter;
    }
    switch (EFFECTS.startState) {
    case 0:
        Ov002_ShowPrompt(effect->player, MSG_REMOVE_FROM_GRAVE);
        EFFECTS.startState++;
        return 0;
    case 1:
        if (n >= 32) {
            n = 32;
        }
        Ov002_OpenCardList(effect->player, n + 6, op, 0);
        EFFECTS.startState++;
        return 0;
    case 2:
        Ov002_BeginEventGroup();
        for (i = 0; i < DUEL.dialogResult; i++) {
            Ov002CardWord *entry = Ov002_GetListCardByOrder(i + 1);
            Ov002_QueueRemoveFromPlayByGraveCopy(effect->player, entry, 0);
        }
        Ov002_EndEventGroup();
        return 1;
    default:
        return 1;
    }
}
