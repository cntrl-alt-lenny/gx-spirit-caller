#include "../../game/ov002_tables.h"
/* Cast entries read the player as unsigned or ignore three trailing parameters. */
extern int Ov002_StandbyBottomlessShiftingSand(int);
extern int Ov002_StandbyCard6005(unsigned int);
extern int Ov002_StandbySinisterSerpent(int, int, int, int);
extern int Ov002_StandbyTreebornFrog(int, int, int, int);


const Ov002PlayerStep gOv002_StandbyPhaseRepeatedSteps[] = {
    Ov002_StandbyBottomlessShiftingSand,
    (Ov002PlayerStep)Ov002_StandbyCard6005,
    (Ov002PlayerStep)Ov002_StandbySinisterSerpent,
    (Ov002PlayerStep)Ov002_StandbyTreebornFrog,
};
