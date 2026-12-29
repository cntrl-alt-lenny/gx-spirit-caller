#include "../../game/ov002_tables.h"
#include "../../game/ov002_end_phase.h"
#include "../../game/ov002_events.h"
#include "../../game/ov002_turn.h"

/* Cast entries read the player as unsigned or ignore three trailing parameters. */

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
