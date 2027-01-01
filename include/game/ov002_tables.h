#ifndef GAME_OV002_TABLES_H
#define GAME_OV002_TABLES_H

#include "types.h"

extern const int gOv002_FreeMonsterZoneOrder[5];
extern const int gOv002_SpellZoneSearchOrder[5];
extern const int gOv002_StrayLambsTokens[2];
extern const int gOv002_ScapegoatTokenIds[4];

extern char *const gOv002_MenuButtonNames[5];
extern char *const gOv002_ActAndOperatingPaths[2];
extern char *gOv002_BannerPictureNames[6];
extern char *gOv002_DialogBasePaths[6];
extern char *gOv002_FieldFileNames[49];
extern char *gOv002_PhaseBannerNames[6];

/* The lengths of the step tables of the phases. */
enum {
    STANDBY_REPEATED_STEPS = 4,
    STANDBY_STEPS = 67,
    END_PHASE_STEPS = 42,
    END_PHASE_REPEATED_HANDLERS = 35,
    END_PHASE_STEP20_HANDLERS = 5
};

/* One step of a phase; it returns 0 to be called again. The callers pass only the player. */
typedef int (*Ov002PlayerStep)(int player);
extern const Ov002PlayerStep gOv002_StandbyPhaseRepeatedSteps[STANDBY_REPEATED_STEPS];
extern const Ov002PlayerStep gOv002_StandbyPhaseSteps[STANDBY_STEPS];
extern Ov002PlayerStep gOv002_BattleSteps[];
extern const Ov002PlayerStep gOv002_EndPhaseSteps[END_PHASE_STEPS];
extern const Ov002PlayerStep gOv002_EndPhaseRepeatedHandlers[END_PHASE_REPEATED_HANDLERS];
extern const Ov002PlayerStep gOv002_EndPhaseStep20Handlers[END_PHASE_STEP20_HANDLERS];

/* Cards checked repeatedly during the Standby and End Phases. */
int Ov002_EndPhaseArchfiendsRoar(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard5640(u32 turnPlayer);
int Ov002_EndPhaseCard6076(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6197(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6262(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6417(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6687(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6688(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6689(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6815(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCelestialTransformation(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseDarkNecrofear(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseGodCards(int turnPlayer);
int Ov002_EndPhaseGraverobber(int turnPlayer);
int Ov002_EndPhaseGreed(int unused, int unused1, int unused2, int unused3);
int Ov002_EndPhaseInstantFusion(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseLastTurn(int player);
int Ov002_EndPhaseMagicalScientist(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseManticoreOfDarkness(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseOverDestiny(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhasePowerBond(int player);
int Ov002_EndPhaseReturnFromTheDifferentDimension(u32 turnPlayer);
int Ov002_EndPhaseRitualForegone(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseSummonerOfIllusions(int turnPlayer);
int Ov002_EndPhaseTheWickedWormBeast(int turnPlayer);
int Ov002_EndPhaseTwinHeadedBehemoth(int turnPlayer);
int Ov002_StandbyBottomlessShiftingSand(int player);
int Ov002_StandbyCard6005(u32 turnPlayer);
int Ov002_StandbySinisterSerpent(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyTreebornFrog(int turnPlayer, int unused1, int unused2, int unused3);

/* Standby Phase handlers in dispatch order. */
int Ov002_StandbyDimensionhole(int turnPlayer);
int Ov002_StandbyCard6658(int turnPlayer);
int Ov002_StandbyCard4920(int turnPlayer);
int Ov002_StandbyCard5200(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyDancingFairy(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard5204(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyMarieTheFallenOne(int player);
int Ov002_StandbyLifeAbsorbingMachine(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyWhiteMagicianPikeru(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard6605(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyBowganian(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyGraverobbersRetribution(int player);
int Ov002_StandbyMaskOfDispel(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyMaskOfTheAccursed(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyNightmareWheel(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyOminousFortunetelling(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyEbonMagicianCurran(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard6606(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard5886(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard6392(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard4586(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard5518(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard4423(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyBlindDestruction(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyNeedleWall(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyDangerousMachineTYPE6(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyMucusYolk(int turnPlayer);
int Ov002_StandbyCard5453(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyExodiaNecross(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyMirageOfNightmare(int player);
int Ov002_StandbyCard5952(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard5646(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyJigenBakudan(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyClockTowerPrison(int turnPlayer);
int Ov002_StandbyCard4559(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyBurningLand(int player);
int Ov002_StandbyLavaGolem(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard4976(int turnPlayer);
int Ov002_StandbyCard6757(int turnPlayer);
int Ov002_StandbyBlastSphere(int turnPlayer);
int Ov002_StandbyAdhesiveExplosive(int turnPlayer);
int Ov002_StandbyMinorGoblinOfficial(int turnPlayer);
int Ov002_StandbyCard6608(int turnPlayer);
int Ov002_StandbySnatchSteal(int turnPlayer);
int Ov002_StandbyCard6263(int turnPlayer);
int Ov002_StandbyTheEyeOfTruth(int turnPlayer);
int Ov002_StandbyCard6755(int turnPlayer);
int Ov002_StandbyFallingDown(int turnPlayer);
int Ov002_StandbyFutureFusion(int player);
int Ov002_StandbyCard5483(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyVampireLord(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbySacredPhoenixOfNephthys(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyDestinyHeroCaptainTenacious(
        int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyDestinyHeroFearMonger(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard6754(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard6110(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyRevivalJam(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard6287TurnPlayer(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard6287Opponent(int turnPlayer);
int Ov002_StandbyJamBreedingMachine(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyWeaponChange(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard5776(int player);
int Ov002_StandbyInspection(int turnPlayer);
int Ov002_StandbyRecycle(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_StandbyCard5253(int turnPlayer);
int Ov002_StandbySenriEye(int turnPlayer, int unused1, int unused2, int unused3);

#endif
