#include "../game/ov002_tables.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_PlayerFlags[];
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummonExceptSource(int player, int sourceId);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

int Ov002_ResolveSummonSheepOrLambTokens(Ov002Effect *effect) {
    int count = 0;
    const int *cards = 0;

    if (effect->id != SCAPEGOAT) {
        if (effect->id == STRAY_LAMBS) {
            cards = gOv002_StrayLambsTokens;
            count = 2;
        }
    } else {
        cards = gOv002_ScapegoatTokenIds;
        count = 4;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CountFreeMonsterZones(effect->player) < count) {
            return 0;
        }
        if (Ov002_CanSpecialSummonExceptSource(effect->player, effect->id) == 0) {
            return 0;
        }
        if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, cards[0]) == 0) {
            return 0;
        }
        if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
            if ((*(u32 *)(gOv002_Duel_PlayerFlags + (effect->player &
                    1) * (int)sizeof(Ov002Player)) >>
                    16) & 1) {
                return 0;
            }
        }
        Ov002_BeginEventGroup();
        EFFECTS.targetIndex = 0;
        return 0x7f;
    case 0x7f:
        if (EFFECTS.targetIndex >= count) {
            return 0x7e;
        }
        {
            Ov002CardWord record = {0};
            record.id = cards[EFFECTS.targetIndex];
            record.player = effect->player;
            Ov002_StartSpecialSummon(effect->player, &record, 1, SUMMON_DEFENCE, 1);
        }
        EFFECTS.targetIndex++;
        return 0x7f;
    case 0x7e:
        Ov002_EndEventGroup();
    }
    return 0;
}
