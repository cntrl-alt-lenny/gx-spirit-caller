#include "../game/ov002_tables.h"

extern int Ov002_EndPhaseCrushCardVirus(int, int, int, int);
extern int Ov002_EndPhaseDeckDevastationVirus(int, int, int, int);
extern int Ov002_EndPhasePikerusSecondSight(int, int, int, int);
extern int Ov002_EndPhaseFinalCountdown(int);
extern int Ov002_EndPhaseCard5181(int);

/* RunEndPhase passes the player alone. The first three ignore their other parameters. */
const Ov002PlayerStep gOv002_EndPhaseStep20Handlers[5] = {
    (Ov002PlayerStep)Ov002_EndPhaseCrushCardVirus,
    (Ov002PlayerStep)Ov002_EndPhaseDeckDevastationVirus,
    (Ov002PlayerStep)Ov002_EndPhasePikerusSecondSight,
    Ov002_EndPhaseFinalCountdown,
    Ov002_EndPhaseCard5181,
};
