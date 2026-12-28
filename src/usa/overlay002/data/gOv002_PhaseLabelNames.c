#include "../../game/ov002_status.h"


extern char data_ov002_022cc800[];
extern char data_ov002_022cc80c[];
extern char data_ov002_022cc810[];
extern char data_ov002_022cc808[];
extern char data_ov002_022cc804[];
extern char data_ov002_022cc7fc[];

const PhaseNames gOv002_PhaseLabelNames = {{
    data_ov002_022cc800,
    data_ov002_022cc80c,
    data_ov002_022cc810,
    data_ov002_022cc808,
    data_ov002_022cc804,
    data_ov002_022cc7fc,
}};

extern char data_ov002_022cc820[];
extern char data_ov002_022cc828[];
extern char data_ov002_022cc818[];
extern char data_ov002_022cc830[];
extern char data_ov002_022cc814[];

const PhaseNames gOv002_StatusPhaseNames = {{
    data_ov002_022cc820,
    data_ov002_022cc828,
    data_ov002_022cc818,
    data_ov002_022cc830,
    data_ov002_022cc818,
    data_ov002_022cc814,
}};
