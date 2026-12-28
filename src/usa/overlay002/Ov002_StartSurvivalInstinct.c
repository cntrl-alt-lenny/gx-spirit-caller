#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"

extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

/* Cost: choose Grave cards and remove them from play. Their number is kept in targets[0]. */
int Ov002_StartSurvivalInstinct(Ov002Effect *effect) {
    unsigned int i;
    switch (EFFECTS.startState) {
    case 0:
        Ov002_ShowPrompt(effect->player, MSG_REMOVE_FROM_GRAVE);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_OpenCardList(effect->player, LIST_ADJUSTED_ALL, effect->id, 0);
        EFFECTS.startState++;
        return 0;
    case 2:
        Ov002_BeginEventGroup();
        for (i = 0; i < DUEL.dialogResult; i++) {
            Ov002_QueueRemoveFromPlayByGraveCopy(
                    effect->player, Ov002_GetListCardByOrder(i + 1), 0);
        }
        Ov002_EndEventGroup();
        effect->targets[0] = DUEL.dialogResult;
        return 1;
    }
    return 1;
}
