#include "../game/ov002_effect_steps.h"

#define SUMMON_COUNT EFFECTS.targetIndex
#define SUMMON_INDEX EFFECTS.dieAttempt /* scratch index into the list */

extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card,
        int faceUp, int sourceAndFlags);

/* Summon a fixed number of list entries in order, capped by free zones. */
int Ov002_ResolveDestinyMirage(Ov002Effect *effect) {
    int limit;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        limit = Ov002_ListCards(effect->player, effect->id, 0);
        if (limit == 0) {
            return 0;
        }
        if (limit >= Ov002_CountFreeMonsterZones(effect->player))
            limit = Ov002_CountFreeMonsterZones(effect->player);
        Ov002_ShowPrompt(effect->player, MSG_SUMMON_MONSTERS);
        SUMMON_COUNT = limit;
        SUMMON_INDEX = 0;
        return 0x7f;
    case 0x7f:
        limit = SUMMON_COUNT;
        if (limit >= 0x20) {
            limit = 0x20;
        }
        Ov002_OpenCardList(effect->player, limit + LIST_CHOOSE_ONE, effect->id, 0);
        Ov002_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        if (SUMMON_INDEX < SUMMON_COUNT) {
            Ov002CardWord *entry = Ov002_GetListCardByOrder(SUMMON_INDEX + 1);
            Ov002_StartSpecialSummonAskPosition(effect->player, entry, 1, effect->id << 16);
            SUMMON_INDEX++;
            return 0x7e;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}

