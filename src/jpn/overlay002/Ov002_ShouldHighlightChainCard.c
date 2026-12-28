#include "../game/ov002_chain.h"
#include "game/card_ids.h"

struct Ov002Self;
struct F021f8760_Self;
typedef struct S021ff3bc S021ff3bc;
extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_StartOptionalLifePointCost(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_StartOptionalSpecialSummon(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_StartOfferEffectModesAndActivate(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_StartOptionalExtraAttack(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_StartOptionalSummonFromHand(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_StartOptionalAfterCardChecks(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_StartOptionalLevelUp(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ShouldHighlightChainCard(Ov002Effect *effect) {
    Ov002EffectRecord *record;

    switch (effect->category) {
    case 0:
    case 3:
        return 0;
    }
    record = Ov002_FindEffectRecord(effect);
    if (record != 0) {
        if (record->start == (Ov002EffectHandler)Ov002_StartOptionalActivation) {
            return 1;
        }
        if (record->start == (Ov002EffectHandler)Ov002_StartOptionalLifePointCost) {
            return 1;
        }
        if (record->start == (Ov002EffectHandler)Ov002_StartOptionalSpecialSummon) {
            return 1;
        }
        if (record->start == (Ov002EffectHandler)Ov002_StartOfferEffectModesAndActivate) {
            return 1;
        }
        if (record->start == (Ov002EffectHandler)Ov002_StartOptionalExtraAttack) {
            return 1;
        }
        if (record->start == (Ov002EffectHandler)Ov002_StartOptionalSummonFromHand) {
            return 1;
        }
        if (record->start == (Ov002EffectHandler)Ov002_StartOptionalAfterCardChecks) {
            return 1;
        }
        if (record->start == (Ov002EffectHandler)Ov002_StartOptionalLevelUp) {
            return 1;
        }
        switch (effect->id) {
        case 0x1147:
        case SINISTER_SERPENT:
        case 0x16c1:
        case DARK_MAGICIAN_OF_CHAOS:
        case MANTICORE_OF_DARKNESS:
        case 0x17c5:
        case 0x18e0:
        case FOREST_GUARD_GREEN_BABOON:
        case TREEBORN_FROG:
        case 0x1a28:
        case 0x1a58:
            return 1;
        case AXE_OF_DESPAIR:
        case HEART_OF_THE_UNDERDOG:
        case DESTINY_HERO_DASHER:
            return 1;
        case REVIVAL_JAM:
        case 0x188f:
            if (effect->event == 0x16) {
                return 1;
            }
            break;
        case 0x1503:
            if (effect->event != 5) {
                return 1;
            }
            break;
        case 0x15d0:
            if (effect->event != 0xf) {
                return 1;
            }
            break;
        case 0x17d5:
        case SILENT_MAGICIAN_LV4:
            if (effect->event == 2) {
                return 1;
            }
            break;
        case 0x11cf:
        case MYSTIC_SWORDSMAN_LV2:
        case MYSTIC_SWORDSMAN_LV4:
            if (effect->event == 5) {
                return 1;
            }
            break;
        case 0x19d3:
            if (effect->event == 0xf) {
                return 1;
            }
            break;
        case 0x1a6d:
        case ELEMENTAL_HERO_AQUA_NEOS:
        case 0x1a6f:
        case 0x1b4c:
        case 0x1b4d:
        case 0x1b4e:
            if (effect->value == 0) {
                return 1;
            }
            break;
        }
    }
    return 0;
}
