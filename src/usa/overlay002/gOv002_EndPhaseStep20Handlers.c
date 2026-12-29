#include "../game/ov002_tables.h"
#include "../game/ov002_end_phase.h"

/* RunEndPhase passes the player alone. The first three ignore their other parameters. */
const Ov002PlayerStep gOv002_EndPhaseStep20Handlers[5] = {
    (Ov002PlayerStep)Ov002_EndPhaseCrushCardVirus,
    (Ov002PlayerStep)Ov002_EndPhaseDeckDevastationVirus,
    (Ov002PlayerStep)Ov002_EndPhasePikerusSecondSight,
    Ov002_EndPhaseFinalCountdown,
    Ov002_EndPhaseCard5181,
};
