#include "../../game/ov002_tables.h"
/* Cast entries read the player as unsigned or ignore three trailing parameters. */
extern int Ov002_StandbyDimensionhole(int);
extern int Ov002_StandbyCard6658(int);
extern int Ov002_StandbyCard4920(int);
extern int Ov002_StandbyCard5200(int, int, int, int);
extern int Ov002_StandbyDancingFairy(int, int, int, int);
extern int Ov002_StandbyCard5204(int, int, int, int);
extern int Ov002_StandbyMarieTheFallenOne(int);
extern int Ov002_StandbyLifeAbsorbingMachine(int, int, int, int);
extern int Ov002_StandbyWhiteMagicianPikeru(int, int, int, int);
extern int Ov002_StandbyCard6605(int, int, int, int);
extern int Ov002_StandbyBowganian(int, int, int, int);
extern int Ov002_StandbyGraverobbersRetribution(int);
extern int Ov002_StandbyMaskOfDispel(int, int, int, int);
extern int Ov002_StandbyMaskOfTheAccursed(int, int, int, int);
extern int Ov002_StandbyNightmareWheel(int, int, int, int);
extern int Ov002_StandbyOminousFortunetelling(int, int, int, int);
extern int Ov002_StandbyEbonMagicianCurran(int, int, int, int);
extern int Ov002_StandbyCard6606(int, int, int, int);
extern int Ov002_StandbyCard5886(int, int, int, int);
extern int Ov002_StandbyCard6392(int, int, int, int);
extern int Ov002_StandbyCard4586(int, int, int, int);
extern int Ov002_StandbyCard5518(int, int, int, int);
extern int Ov002_StandbyCard4423(int, int, int, int);
extern int Ov002_StandbyBlindDestruction(int, int, int, int);
extern int Ov002_StandbyNeedleWall(int, int, int, int);
extern int Ov002_StandbyDangerousMachineTYPE6(int, int, int, int);
extern int Ov002_StandbyMucusYolk(int);
extern int Ov002_StandbyCard5453(int, int, int, int);
extern int Ov002_StandbyExodiaNecross(int, int, int, int);
extern int Ov002_StandbyMirageOfNightmare(int);
extern int Ov002_StandbyCard5952(int, int, int, int);
extern int Ov002_StandbyCard5646(int, int, int, int);
extern int Ov002_TriggerStandbyLevelUpEffects(unsigned int);
extern int Ov002_StandbyJigenBakudan(int, int, int, int);
extern int Ov002_StandbyClockTowerPrison(int);
extern int Ov002_StandbyCard4559(int, int, int, int);
extern int Ov002_StandbyBurningLand(int);
extern int Ov002_StandbyLavaGolem(int, int, int, int);
extern int Ov002_StandbyCard4976(int);
extern int Ov002_StandbyCard6757(int);
extern int Ov002_StandbyBlastSphere(int);
extern int Ov002_StandbyAdhesiveExplosive(int);
extern int Ov002_StandbyMinorGoblinOfficial(int);
extern int Ov002_StandbyCard6608(int);
extern int Ov002_StandbySnatchSteal(int);
extern int Ov002_StandbyCard6263(int);
extern int Ov002_StandbyTheEyeOfTruth(int);
extern int Ov002_StandbyCard6755(int);
extern int Ov002_StandbyFallingDown(int);
extern int Ov002_StandbyFutureFusion(int);
extern int Ov002_StandbyCard5483(int, int, int, int);
extern int Ov002_StandbyVampireLord(int, int, int, int);
extern int Ov002_StandbySacredPhoenixOfNephthys(int, int, int, int);
extern int Ov002_StandbyDestinyHeroCaptainTenacious(int, int, int, int);
extern int Ov002_StandbyDestinyHeroFearMonger(int, int, int, int);
extern int Ov002_StandbyCard6754(int, int, int, int);
extern int Ov002_StandbyCard6110(int, int, int, int);
extern int Ov002_StandbyRevivalJam(int, int, int, int);
extern int Ov002_StandbyCard6287TurnPlayer(int, int, int, int);
extern int Ov002_StandbyCard6287Opponent(int);
extern int Ov002_StandbyJamBreedingMachine(int, int, int, int);
extern int Ov002_StandbyWeaponChange(int, int, int, int);
extern int Ov002_StandbyCard5776(int);
extern int Ov002_StandbyInspection(int);
extern int Ov002_StandbyRecycle(int, int, int, int);
extern int Ov002_StandbyCard5253(int);
extern int Ov002_StandbySenriEye(int, int, int, int);


const Ov002PlayerStep gOv002_StandbyPhaseSteps[] = {
    Ov002_StandbyDimensionhole,
    Ov002_StandbyCard6658,
    Ov002_StandbyCard4920,
    (Ov002PlayerStep)Ov002_StandbyCard5200,
    (Ov002PlayerStep)Ov002_StandbyDancingFairy,
    (Ov002PlayerStep)Ov002_StandbyCard5204,
    Ov002_StandbyMarieTheFallenOne,
    (Ov002PlayerStep)Ov002_StandbyLifeAbsorbingMachine,
    (Ov002PlayerStep)Ov002_StandbyWhiteMagicianPikeru,
    (Ov002PlayerStep)Ov002_StandbyCard6605,
    (Ov002PlayerStep)Ov002_StandbyBowganian,
    Ov002_StandbyGraverobbersRetribution,
    (Ov002PlayerStep)Ov002_StandbyMaskOfDispel,
    (Ov002PlayerStep)Ov002_StandbyMaskOfTheAccursed,
    (Ov002PlayerStep)Ov002_StandbyNightmareWheel,
    (Ov002PlayerStep)Ov002_StandbyOminousFortunetelling,
    (Ov002PlayerStep)Ov002_StandbyEbonMagicianCurran,
    (Ov002PlayerStep)Ov002_StandbyCard6606,
    (Ov002PlayerStep)Ov002_StandbyCard5886,
    (Ov002PlayerStep)Ov002_StandbyCard6392,
    (Ov002PlayerStep)Ov002_StandbyCard4586,
    (Ov002PlayerStep)Ov002_StandbyCard5518,
    (Ov002PlayerStep)Ov002_StandbyCard4423,
    (Ov002PlayerStep)Ov002_StandbyBlindDestruction,
    (Ov002PlayerStep)Ov002_StandbyNeedleWall,
    (Ov002PlayerStep)Ov002_StandbyDangerousMachineTYPE6,
    Ov002_StandbyMucusYolk,
    (Ov002PlayerStep)Ov002_StandbyCard5453,
    (Ov002PlayerStep)Ov002_StandbyExodiaNecross,
    Ov002_StandbyMirageOfNightmare,
    (Ov002PlayerStep)Ov002_StandbyCard5952,
    (Ov002PlayerStep)Ov002_StandbyCard5646,
    (Ov002PlayerStep)Ov002_TriggerStandbyLevelUpEffects,
    (Ov002PlayerStep)Ov002_StandbyJigenBakudan,
    Ov002_StandbyClockTowerPrison,
    (Ov002PlayerStep)Ov002_StandbyCard4559,
    Ov002_StandbyBurningLand,
    (Ov002PlayerStep)Ov002_StandbyLavaGolem,
    Ov002_StandbyCard4976,
    Ov002_StandbyCard6757,
    Ov002_StandbyBlastSphere,
    Ov002_StandbyAdhesiveExplosive,
    Ov002_StandbyMinorGoblinOfficial,
    Ov002_StandbyCard6608,
    Ov002_StandbySnatchSteal,
    Ov002_StandbyCard6263,
    Ov002_StandbyTheEyeOfTruth,
    Ov002_StandbyCard6755,
    Ov002_StandbyFallingDown,
    Ov002_StandbyFutureFusion,
    (Ov002PlayerStep)Ov002_StandbyCard5483,
    (Ov002PlayerStep)Ov002_StandbyVampireLord,
    (Ov002PlayerStep)Ov002_StandbySacredPhoenixOfNephthys,
    (Ov002PlayerStep)Ov002_StandbyDestinyHeroCaptainTenacious,
    (Ov002PlayerStep)Ov002_StandbyDestinyHeroFearMonger,
    (Ov002PlayerStep)Ov002_StandbyCard6754,
    (Ov002PlayerStep)Ov002_StandbyCard6110,
    (Ov002PlayerStep)Ov002_StandbyRevivalJam,
    (Ov002PlayerStep)Ov002_StandbyCard6287TurnPlayer,
    Ov002_StandbyCard6287Opponent,
    (Ov002PlayerStep)Ov002_StandbyJamBreedingMachine,
    (Ov002PlayerStep)Ov002_StandbyWeaponChange,
    Ov002_StandbyCard5776,
    Ov002_StandbyInspection,
    (Ov002PlayerStep)Ov002_StandbyRecycle,
    Ov002_StandbyCard5253,
    (Ov002PlayerStep)Ov002_StandbySenriEye,
};
