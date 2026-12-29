#include "../../game/ov002_tables.h"
/* Cast entries read the player as unsigned or ignore three trailing parameters. */

const Ov002PlayerStep gOv002_StandbyPhaseRepeatedSteps[] = {
    Ov002_StandbyBottomlessShiftingSand,
    (Ov002PlayerStep)Ov002_StandbyCard6005,
    (Ov002PlayerStep)Ov002_StandbySinisterSerpent,
    (Ov002PlayerStep)Ov002_StandbyTreebornFrog,
};
