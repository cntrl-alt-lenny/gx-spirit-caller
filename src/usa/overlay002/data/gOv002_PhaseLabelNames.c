#include "../../game/ov002_strings.h"
#include "../../game/ov002_status.h"

const PhaseNames gOv002_PhaseLabelNames = {{
    gOv002_PhaseLabelDp,
    gOv002_PhaseLabelSp,
    gOv002_PhaseLabelM1,
    gOv002_PhaseLabelBp,
    gOv002_PhaseLabelM2,
    gOv002_PhaseLabelEp,
}};

const PhaseNames gOv002_StatusPhaseNames = {{
    gOv002_StatusPhaseNameDraw,
    gOv002_StatusPhaseNameStand,
    gOv002_StatusPhaseNameMain,
    gOv002_StatusPhaseNameBattle,
    gOv002_StatusPhaseNameMain,
    gOv002_StatusPhaseNameEnd,
}};
