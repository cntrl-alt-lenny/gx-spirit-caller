#include "../../game/ov002_status.h"


extern char gOv002_PhaseLabelDp[];
extern char gOv002_PhaseLabelSp[];
extern char gOv002_PhaseLabelM1[];
extern char gOv002_PhaseLabelBp[];
extern char gOv002_PhaseLabelM2[];
extern char gOv002_PhaseLabelEp[];

const PhaseNames gOv002_PhaseLabelNames = {{
    gOv002_PhaseLabelDp,
    gOv002_PhaseLabelSp,
    gOv002_PhaseLabelM1,
    gOv002_PhaseLabelBp,
    gOv002_PhaseLabelM2,
    gOv002_PhaseLabelEp,
}};

extern char gOv002_StatusPhaseNameDraw[];
extern char gOv002_StatusPhaseNameStand[];
extern char gOv002_StatusPhaseNameMain[];
extern char gOv002_StatusPhaseNameBattle[];
extern char gOv002_StatusPhaseNameEnd[];

const PhaseNames gOv002_StatusPhaseNames = {{
    gOv002_StatusPhaseNameDraw,
    gOv002_StatusPhaseNameStand,
    gOv002_StatusPhaseNameMain,
    gOv002_StatusPhaseNameBattle,
    gOv002_StatusPhaseNameMain,
    gOv002_StatusPhaseNameEnd,
}};
