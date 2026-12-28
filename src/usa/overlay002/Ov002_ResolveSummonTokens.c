#include "../game/ov002_summon.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_CountMonsters(int player);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

int Ov002_ResolveSummonTokens(Ov002Effect *effect) {
    int card = 0;
    int count = 0;
    int position = ASK_POSITION;

    switch (effect->id) {
    case MULTIPLICATION_OF_ANTS:
        card = ARMY_ANT_TOKEN;
        count = 2;
        break;
    case TRICKYS_MAGIC_4:
        card = TRICKY_TOKEN;
        count = Ov002_CountMonsters(1 - effect->player);
        position = SUMMON_DEFENCE;
        break;
    case 0x1810:
        card = 0x1813;
        count = effect->targets[0];
        position = SUMMON_DEFENCE;
        break;
    case PHANTASMAL_MARTYRS:
        card = PHANTASMAL_MARTYR_TOKEN;
        count = 3;
        position = SUMMON_ATTACK;
        break;
    case DANDYLION:
        card = FLUFFY_TOKEN;
        count = 2;
        position = SUMMON_DEFENCE;
        break;
    case 0x1a62:
        card = 0x189c;
        count = 2;
        break;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, card) == 0) {
            return 0;
        }
        if (Ov002_CountFreeMonsterZones(effect->player) < count) {
            return 0;
        }
        EFFECTS.targetIndex = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (EFFECTS.targetIndex < count) {
            Ov002CardWord rec = {0};
            rec.id = card;
            rec.player = effect->player;
            Ov002_StartSpecialSummon(effect->player, &rec, 1, position, 1);
            EFFECTS.targetIndex++;
            return 0x7f;
        }
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
