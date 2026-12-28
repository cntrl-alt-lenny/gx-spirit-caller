#include "../../game/ov002_tables.h"
/* Ov002_EndPhaseLevelMonsters takes no arguments. Other casts use unsigned
 * or ignore trailing parameters. */
extern int Ov002_EndPhaseSpiritMonsters(int);
extern int Ov002_EndPhaseCard5699(int, int, int, int);
extern int Ov002_EndInterdimensionalMatterTransporter(int);
extern int Ov002_EndPhaseStrikeNinja(int);
extern int Ov002_EndPhaseCard5822(int);
extern int Ov002_EndPhaseCard6332(int);
extern int Ov002_EndPhaseLevelMonsters(void);
extern int Ov002_TriggerEndPhaseNeosFusionsWithZero(int, int, int, int);
extern int Ov002_EndPhaseFakeHero(int, int, int, int);
extern int Ov002_EndPhaseSuperRejuvenation(int);
extern int Ov002_EndPhaseTwoManCellBattle(unsigned int);
extern int Ov002_EndPhaseCard5974(int, int, int, int);
extern int Ov002_EndPhaseRoyalWritOfTaxation(int);
extern int Ov002_EndPhaseSatelliteCannon(int, int, int, int);
extern int Ov002_EndPhaseEctoplasmer(int, int, int, int);
extern int Ov002_EndPhaseCard5700(int, int, int, int);
extern int Ov002_EndPhaseCard4559(int, int, int, int);
extern int Ov002_EndPhaseReturnOfTheDoomed(int);
extern int Ov002_EndPhaseCheckPlayerEffects(unsigned int);
extern int Ov002_EndPhaseInsectQueen(int, int, int, int);
extern int Ov002_EndPhaseInfiniteDismissal(int);
extern int Ov002_EndPhaseDestroyMatchingSlots(int);
extern int Ov002_EndPhaseCard6592(int, int, int, int);
extern int Ov002_EndPhaseCard4919(int, int, int, int);
extern int Ov002_EndPhaseWildNaturesRelease(int, int, int, int);
extern int Ov002_EndPhaseLimiterRemoval(int, int, int, int);
extern int Ov002_EndPhaseCard6720(int, int, int, int);
extern int Ov002_EndPhaseCard5825(int, int, int, int);
extern int Ov002_EndPhaseCard6829(int, int, int, int);
extern int Ov002_EndPhaseClearPairedEffects(unsigned int);
extern int Ov002_EndPhaseBottomlessShiftingSand(int);
extern int Ov002_EndPhaseDestinyBoard(int);
extern int Ov002_EndPhaseTheFirstSarcophagus(int);
extern int Ov002_EndPhaseCard5255(int);
extern int Ov002_EndPhaseCard6198(int, int, int, int);
extern int Ov002_EndPhaseHumanWaveTactics(int, int, int, int);
extern int Ov002_EndPhaseCard6514(int, int, int, int);
extern int Ov002_EndPhaseCard6858(int);
extern int Ov002_EndPhaseHeliosDuoMegistus(int, int, int, int);
extern int Ov002_EndPhaseHeliosTrisMegistus(int, int, int, int);
extern int Ov002_EndPhaseLittleWinguard(int, int, int, int);
extern int Ov002_EndPhaseLabyrinthOfNightmare(int, int, int, int);


const Ov002PlayerStep gOv002_EndPhaseSteps[] = {
    Ov002_EndPhaseSpiritMonsters,
    (Ov002PlayerStep)Ov002_EndPhaseCard5699,
    Ov002_EndInterdimensionalMatterTransporter,
    Ov002_EndPhaseStrikeNinja,
    Ov002_EndPhaseCard5822,
    Ov002_EndPhaseCard6332,
    (Ov002PlayerStep)Ov002_EndPhaseLevelMonsters,
    (Ov002PlayerStep)Ov002_TriggerEndPhaseNeosFusionsWithZero,
    (Ov002PlayerStep)Ov002_EndPhaseFakeHero,
    Ov002_EndPhaseSuperRejuvenation,
    (Ov002PlayerStep)Ov002_EndPhaseTwoManCellBattle,
    (Ov002PlayerStep)Ov002_EndPhaseCard5974,
    Ov002_EndPhaseRoyalWritOfTaxation,
    (Ov002PlayerStep)Ov002_EndPhaseSatelliteCannon,
    (Ov002PlayerStep)Ov002_EndPhaseEctoplasmer,
    (Ov002PlayerStep)Ov002_EndPhaseCard5700,
    (Ov002PlayerStep)Ov002_EndPhaseCard4559,
    Ov002_EndPhaseReturnOfTheDoomed,
    (Ov002PlayerStep)Ov002_EndPhaseCheckPlayerEffects,
    (Ov002PlayerStep)Ov002_EndPhaseInsectQueen,
    Ov002_EndPhaseInfiniteDismissal,
    Ov002_EndPhaseDestroyMatchingSlots,
    (Ov002PlayerStep)Ov002_EndPhaseCard6592,
    (Ov002PlayerStep)Ov002_EndPhaseCard4919,
    (Ov002PlayerStep)Ov002_EndPhaseWildNaturesRelease,
    (Ov002PlayerStep)Ov002_EndPhaseLimiterRemoval,
    (Ov002PlayerStep)Ov002_EndPhaseCard6720,
    (Ov002PlayerStep)Ov002_EndPhaseCard5825,
    (Ov002PlayerStep)Ov002_EndPhaseCard6829,
    (Ov002PlayerStep)Ov002_EndPhaseClearPairedEffects,
    Ov002_EndPhaseBottomlessShiftingSand,
    Ov002_EndPhaseDestinyBoard,
    Ov002_EndPhaseTheFirstSarcophagus,
    Ov002_EndPhaseCard5255,
    (Ov002PlayerStep)Ov002_EndPhaseCard6198,
    (Ov002PlayerStep)Ov002_EndPhaseHumanWaveTactics,
    (Ov002PlayerStep)Ov002_EndPhaseCard6514,
    Ov002_EndPhaseCard6858,
    (Ov002PlayerStep)Ov002_EndPhaseHeliosDuoMegistus,
    (Ov002PlayerStep)Ov002_EndPhaseHeliosTrisMegistus,
    (Ov002PlayerStep)Ov002_EndPhaseLittleWinguard,
    (Ov002PlayerStep)Ov002_EndPhaseLabyrinthOfNightmare,
};
