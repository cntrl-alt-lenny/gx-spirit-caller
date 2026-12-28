#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_FindFreeMonsterZone(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* Summons as many listed cards as there is room for and links each to this card. targets[0] counts
 * the summoned cards, targets[1] is their total, targetIndex the slot of the last one. */
int Ov002_ResolveHystericParty(Ov002Effect *effect, Ov002Effect *previous) {
    u32 player = effect->player ^ effect->swapPlayer;
    u32 sourcePlayer = effect->player;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int freeZones;

        if (Ov002_CanActivateSpecialSummonFromList(effect, previous) == 0) {
            return 0;
        }
        freeZones = Ov002_CountFreeMonsterZones(player);
        if (freeZones < Ov002_ListCards(player, effect->id, 0)) {
            effect->targets[1] = Ov002_CountFreeMonsterZones(player);
        } else {
            effect->targets[1] = Ov002_ListCards(player, effect->id, 0);
        }
        if (effect->targets[1] == 0) {
            return 0;
        }
        Ov002_ShowPrompt(player, MSG_SUMMON_MONSTERS);
        return 0x7e;
    }
    case 0x7e: {
        u32 total = effect->targets[1];

        if (total >= 32) {
            total = 32;
        }
        Ov002_OpenCardList(player, total + LIST_CHOOSE_ONE, effect->id, 0);
        effect->targets[0] = 0;
        Ov002_BeginEventGroup();
        return 0x7d;
    }
    case 0x7d:
        if (effect->targets[0] < effect->targets[1]) {
            EFFECTS.targetIndex = Ov002_FindFreeMonsterZone(player);
            Ov002_StartSpecialSummonAskPosition(player, Ov002_GetListCardByOrder(effect->targets[0] + 1), 1,
                    effect->id << 16);
            return 0x7c;
        }
        Ov002_EndEventGroup();
        return 0;
    case 0x7c:
        Ov002_QueueAddSlotEffect(player, EFFECTS.targetIndex,
                (u16)((u8)sourcePlayer | ((u8)effect->slot << 8)), FIRST_LINK_KIND, 0);
        effect->targets[0]++;
        return 0x7d;
    }
    return 0;
}
