#include "../game/ov002_summon.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummonExceptSource(int player, int sourceId);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

int Ov002_ResolveSummonSingleToken(Ov002Effect *effect) {
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummonExceptSource(effect->player, effect->id) == 0) {
        return 0;
    }
    Ov002CardWord record = {0};
    int position = ASK_POSITION;

    switch (effect->id) {
    case INSECT_QUEEN:
        record.id = INSECT_MONSTER_TOKEN;
        position = SUMMON_ATTACK;
        break;
    case JAM_BREEDING_MACHINE:
        record.id = SLIME_TOKEN;
        position = SUMMON_ATTACK;
        break;
    case STATUE_OF_THE_WICKED:
        record.id = WICKED_TOKEN;
        break;
    case 0x1595:
        record.id = 0x15bd;
        break;
    case 0x15bc:
        record.id = 0x15be;
        position = SUMMON_ATTACK;
        break;
    case 0x15d5:
        record.id = 0x1603;
        break;
    case FIENDS_SANCTUARY:
        record.id = METAL_FIEND_TOKEN;
        break;
    case RAVIEL_LORD_OF_PHANTASMS:
        record.id = PHANTASM_TOKEN;
        break;
    case 0x1a37:
        record.id = 0x189b;
        break;
    }
    record.player = effect->player;
    if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, record.id) == 0) {
        return 0;
    }
    Ov002_StartSpecialSummon(effect->player, &record, 1, position, (effect->id << 16) | 1);
    return 0;
}
