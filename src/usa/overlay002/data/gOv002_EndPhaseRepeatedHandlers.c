#include "../../game/ov002_tables.h"
/* Cast entries read the player as unsigned or ignore three trailing parameters. */
extern int Ov002_EndPhaseGreed(int, int, int, int);
extern int Ov002_EndPhasePowerBond(int);
extern int Ov002_EndPhaseCard6417(int, int, int, int);
extern int Ov002_EndPhaseGodCards(int);
extern int Ov002_EndPhaseSpiritMonsters(int);
extern int Ov002_TriggerEndPhaseNeosFusionsWithOne(int, int, int, int);
extern int Ov002_EndPhaseCard6076(int, int, int, int);
extern int Ov002_EndPhaseCard6687(int, int, int, int);
extern int Ov002_EndPhaseCard6688(int, int, int, int);
extern int Ov002_EndPhaseCard6689(int, int, int, int);
extern int Ov002_EndPhaseTheWickedWormBeast(int);
extern int Ov002_EndPhaseMagicalScientist(int, int, int, int);
extern int Ov002_EndPhaseCard6197(int, int, int, int);
extern int Ov002_EndPhaseLimiterRemoval(int, int, int, int);
extern int Ov002_EndPhaseSummonerOfIllusions(int);
extern int Ov002_EndPhaseArchfiendsRoar(int, int, int, int);
extern int Ov002_EndPhaseCard6262(int, int, int, int);
extern int Ov002_EndPhaseCelestialTransformation(int, int, int, int);
extern int Ov002_EndPhaseRitualForegone(int, int, int, int);
extern int Ov002_EndPhaseInstantFusion(int, int, int, int);
extern int Ov002_EndPhaseOverDestiny(int, int, int, int);
extern int Ov002_EndPhaseCard5640(unsigned int);
extern int Ov002_EndPhaseReturnFromTheDifferentDimension(unsigned int);
extern int Ov002_EndPhaseGraverobber(int);
extern int Ov002_EndPhaseSuperRejuvenation(int);
extern int Ov002_EndPhaseTwinHeadedBehemoth(int);
extern int Ov002_EndPhaseDarkNecrofear(int, int, int, int);
extern int Ov002_EndInterdimensionalMatterTransporter(int);
extern int Ov002_EndPhaseStrikeNinja(int);
extern int Ov002_EndPhaseCard5822(int);
extern int Ov002_EndPhaseCard6332(int);
extern int Ov002_EndPhaseManticoreOfDarkness(int, int, int, int);
extern int Ov002_EndPhaseCard6815(int, int, int, int);
extern int Ov002_EnforceEndPhaseHandLimit(int);
extern int Ov002_EndPhaseLastTurn(int);


const Ov002PlayerStep gOv002_EndPhaseRepeatedHandlers[] = {
    (Ov002PlayerStep)Ov002_EndPhaseGreed,
    Ov002_EndPhasePowerBond,
    (Ov002PlayerStep)Ov002_EndPhaseCard6417,
    Ov002_EndPhaseGodCards,
    Ov002_EndPhaseSpiritMonsters,
    (Ov002PlayerStep)Ov002_TriggerEndPhaseNeosFusionsWithOne,
    (Ov002PlayerStep)Ov002_EndPhaseCard6076,
    (Ov002PlayerStep)Ov002_EndPhaseCard6687,
    (Ov002PlayerStep)Ov002_EndPhaseCard6688,
    (Ov002PlayerStep)Ov002_EndPhaseCard6689,
    Ov002_EndPhaseTheWickedWormBeast,
    (Ov002PlayerStep)Ov002_EndPhaseMagicalScientist,
    (Ov002PlayerStep)Ov002_EndPhaseCard6197,
    (Ov002PlayerStep)Ov002_EndPhaseLimiterRemoval,
    Ov002_EndPhaseSummonerOfIllusions,
    (Ov002PlayerStep)Ov002_EndPhaseArchfiendsRoar,
    (Ov002PlayerStep)Ov002_EndPhaseCard6262,
    (Ov002PlayerStep)Ov002_EndPhaseCelestialTransformation,
    (Ov002PlayerStep)Ov002_EndPhaseRitualForegone,
    (Ov002PlayerStep)Ov002_EndPhaseInstantFusion,
    (Ov002PlayerStep)Ov002_EndPhaseOverDestiny,
    (Ov002PlayerStep)Ov002_EndPhaseCard5640,
    (Ov002PlayerStep)Ov002_EndPhaseReturnFromTheDifferentDimension,
    Ov002_EndPhaseGraverobber,
    Ov002_EndPhaseSuperRejuvenation,
    Ov002_EndPhaseTwinHeadedBehemoth,
    (Ov002PlayerStep)Ov002_EndPhaseDarkNecrofear,
    Ov002_EndInterdimensionalMatterTransporter,
    Ov002_EndPhaseStrikeNinja,
    Ov002_EndPhaseCard5822,
    Ov002_EndPhaseCard6332,
    (Ov002PlayerStep)Ov002_EndPhaseManticoreOfDarkness,
    (Ov002PlayerStep)Ov002_EndPhaseCard6815,
    Ov002_EnforceEndPhaseHandLimit,
    Ov002_EndPhaseLastTurn,
};
