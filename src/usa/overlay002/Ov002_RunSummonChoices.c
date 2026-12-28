#include "../game/ov002_battle.h"
#include "game/ov002_screen.h"
#include "../game/ov002_summon.h"

extern u16 gOv002_Summon_List[];
extern unsigned int Card_GetType(int id);
extern int Card_IsElementalHero(int id);
extern int Card_IsAncientGear(int id);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_FindFreeMonsterZone(int player);
extern void Ov002_QueueEffectWithoutValue(int trigger, int copy);
extern void Ov002_StartNormalSummonOrSet(int player, int copy, int slot, int tributeCount,
        int summonFaceUp);
extern void Ov002_StartSpecialSummonInSlot(int player, int copy, int slot, int position,
        int tributeCount);
extern int Ov002_StartScreenCommand(int command, int first, int second, int third);
extern int Ov002_ChooseSummonTributes(void);
extern int Ov002_OfferElementalHeroNecroshade(void);
extern int Ov002_OfferAncientGearCastle(void);
extern int Ov002_OfferBigEvolutionPill(void);
extern int Ov002_ChoosePetitMothTribute(void);
extern int Ov002_ChooseSpecialSummonTribute(void);
extern int Ov002_ChooseMultiSpecialSummonTributes(void);
extern int Ov002_PayElementalHeroNeoBubblemanCost(void);
extern int Ov002_PayVampireGenesisCost(void);
extern int Ov002_ChooseGateGuardianTributes(void);
extern int Ov002_ChooseThreeSummonTributes(void);
extern int Ov002_TributeForValkyrionTheMagnaWarrior(void);
extern int Ov002_ChooseTributesForCard5097(void);
extern int Ov002_SkipTributesForSpecialSummon(void);
extern int Ov002_PrepareSummonCard6570(void);
extern int Ov002_PaySpecialSummonLifePointCost(void);
extern int Ov002_PayTheTrickyCost(void);
extern int Ov002_PaySummonCostCard6476(void);
extern int Ov002_RemoveSummonMaterials(void);
extern int Ov002_OfferSummonWithoutTributes(void);
extern int Ov002_OfferSingleTributeSummon(void);
extern int Ov002_ChooseLavaGolemTributes(void);
extern int Ov002_ChooseLowLevelOpposingTribute(void);
extern int Ov002_ChooseExtraDeckSummonMaterials(void);
extern int Ov002_OfferThreeTributeSummon(void);
extern int Ov002_SendPairedSummonMaterials(void);
extern int Ov002_SendSpellTrapSummonMaterials(void);

int Ov002_RunSummonChoices(void) {
    int result;
    int i;
    int player;
    int slot;

    switch (SUMMON.card) {
    case LARVAE_MOTH:
    case GREAT_MOTH:
    case PERFECTLY_ULTIMATE_GREAT_MOTH:
        result = Ov002_ChoosePetitMothTribute();
        break;
    case GATE_GUARDIAN:
        result = Ov002_ChooseGateGuardianTributes();
        break;
    case METALZOA:
    case RED_EYES_BLACK_METAL_DRAGON:
    case 0x1758:
    case 0x176c:
    case BLUE_EYES_SHINING_DRAGON:
    case RED_EYES_DARKNESS_DRAGON:
    case 0x18b9:
    case 0x18e8:
    case 0x1982:
    case ARMED_DRAGON_LV10:
    case 0x19f0:
    case HELIOS_DUO_MEGISTUS:
    case HELIOS_TRIS_MEGISTUS:
        result = Ov002_ChooseSpecialSummonTribute();
        break;
    case THE_FIEND_MEGACYBER:
    case 0x164c:
    case CYBER_DRAGON:
    case ELEMENTAL_HERO_BUBBLEMAN:
        result = Ov002_SkipTributesForSpecialSummon();
        break;
    case 0x19aa:
        result = Ov002_PrepareSummonCard6570();
        break;
    case VALKYRION_THE_MAGNA_WARRIOR:
        result = Ov002_TributeForValkyrionTheMagnaWarrior();
        break;
    case 0x13e9:
        result = Ov002_ChooseTributesForCard5097();
        break;
    case DARK_NECROFEAR:
    case 0x1483:
    case 0x1484:
    case 0x1485:
    case 0x1486:
    case 0x1487:
    case INFERNO:
    case 0x16c6:
    case GIGANTES:
    case 0x16c8:
    case CHAOS_SORCERER:
    case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
    case CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END:
    case 0x18b4:
    case 0x19ca:
        result = Ov002_RemoveSummonMaterials();
        break;
    case SWIFT_GAIA_THE_FIERCE_KNIGHT:
    case FUSILIER_DRAGON_THE_DUAL_MODE_BEAST:
    case 0x1a20:
        result = Ov002_OfferSummonWithoutTributes();
        break;
    case 0x1864:
    case 0x1a21:
    case 0x1a96:
    case 0x1b2d:
        result = Ov002_OfferSingleTributeSummon();
        break;
    case LAVA_GOLEM:
        result = Ov002_ChooseLavaGolemTributes();
        break;
    case 0x1a92:
        result = Ov002_ChooseLowLevelOpposingTribute();
        break;
    case XY_DRAGON_CANNON:
    case XYZ_DRAGON_CANNON:
    case XZ_TANK_CANNON:
    case YZ_TANK_DRAGON:
    case 0x1953:
    case 0x1954:
    case 0x1a6d:
    case ELEMENTAL_HERO_AQUA_NEOS:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        result = Ov002_ChooseExtraDeckSummonMaterials();
        break;
    case MOISTURE_CREATURE:
    case GILFORD_THE_LIGHTNING:
        result = Ov002_OfferThreeTributeSummon();
        break;
    case 0x17c6:
    case RAVIEL_LORD_OF_PHANTASMS:
    case 0x1a65:
        result = Ov002_ChooseMultiSpecialSummonTributes();
        break;
    case 0x17c7:
    case 0x17c8:
        result = Ov002_PaySpecialSummonLifePointCost();
        break;
    case ELEMENTAL_HERO_NEO_BUBBLEMAN:
        result = Ov002_PayElementalHeroNeoBubblemanCost();
        break;
    case VAMPIRE_GENESIS:
        result = Ov002_PayVampireGenesisCost();
        break;
    case THE_TRICKY:
        result = Ov002_PayTheTrickyCost();
        break;
    case 0x194c:
        result = Ov002_PaySummonCostCard6476();
        break;
    case 0x196b:
    case 0x196c:
    case 0x196d:
    case 0x196e:
        result = Ov002_SendPairedSummonMaterials();
        break;
    case URIA_LORD_OF_SEARING_FLAMES:
    case HAMON_LORD_OF_STRIKING_THUNDER:
    case 0x19c8:
        result = Ov002_SendSpellTrapSummonMaterials();
        break;
    case OBELISK_THE_TORMENTOR:
    case SLIFER_THE_SKY_DRAGON:
    case THE_WINGED_DRAGON_OF_RA:
    case VICTORY_DRAGON:
    case 0x1725:
    case 0x1729:
    case DARK_DREADROUTE:
    case 0x1985:
    case 0x1986:
    case 0x1b2e:
    case 0x1b2f:
        result = Ov002_ChooseThreeSummonTributes();
        break;
    default:
        if (Card_IsElementalHero(SUMMON.card)) {
            result = Ov002_OfferElementalHeroNecroshade();
        } else if (Card_IsAncientGear(SUMMON.card)) {
            result = Ov002_OfferAncientGearCastle();
        } else if (Card_GetType(SUMMON.card) == 9) {
            result = Ov002_OfferBigEvolutionPill();
        } else {
            result = Ov002_ChooseSummonTributes();
        }
        break;
    }
    if (result < 0) {
        SUMMON.choiceFailed = 1;
        Ov002_StartScreenCommand(SCREEN_CLEAR_TRIBUTES, 0, 0, 0);
        return 1;
    }
    if (result == 1) {
        int opposingSide = 1;
        if (SUMMON.savedCard != LAVA_GOLEM && SUMMON.savedCard != 0x1a92) {
            opposingSide = 0;
        }
        player = opposingSide ^ SUMMON.player;
        slot = Ov002_FindFreeMonsterZone(player);
        /* Prefer a usable zone that a tribute will free. */
        for (i = 0; i < SUMMON.count; i++) {
            if (player == (unsigned char)SUMMON.list[i] &&
                    Ov002_IsZoneUsable(player, (unsigned char)(SUMMON.list[i] >> 8))) {
                slot = (unsigned char)(gOv002_Summon_List[i] >> 8);
                break;
            }
        }
        if (slot < 0) {
            Ov002_StartScreenCommand(SCREEN_CLEAR_TRIBUTES, 0, 0, 0);
        } else if (SUMMON.specialSummon) {
            Ov002_StartSpecialSummonInSlot(
                    SUMMON.player, SUMMON.copy, slot, SUMMON.position, SUMMON.count);
        } else {
            Ov002_StartNormalSummonOrSet(SUMMON.player, SUMMON.copy, slot, SUMMON.count,
                    SUMMON.position == SUMMON_ATTACK);
        }
        if (SUMMON.card == GILASAURUS && SUMMON.specialSummon) {
            u32 packed;
            int freeSlot = Ov002_FindFreeMonsterZone(SUMMON.player);
            packed = SLOT_TRIGGER(SUMMON.player, freeSlot, SUMMON.card);
            Ov002_QueueEffectWithoutValue(packed, (u16)SUMMON.copy);
        }
        return 1;
    }
    return 0;
}
