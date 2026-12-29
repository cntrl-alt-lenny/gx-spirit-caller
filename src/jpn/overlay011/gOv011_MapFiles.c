#include "../game/ov011_strings.h"
#include "../game/ov011_core.h"

/* The sprites that every area needs: figures, buttons, radar, and the sign of an event. */
const MapFiles gOv011_MapFiles = { {
    { gOv011_PathHitoObjNcer, gOv011_PathHitoObjNanr, gOv011_PathHitoObjNcgr,
        gOv011_PathHitoObjNclr },
    { gOv011_PathSitaMapButtonNcer, gOv011_PathSitaMapButtonNanr, gOv011_PathSitaMapButtonNcgr,
        gOv011_PathSitaMapButtonNclr },
    { gOv011_PathRadarObjNcer, gOv011_PathRadarObjNanr, gOv011_PathRadarObjNcgr,
        gOv011_PathRadarObjNclr },
    { gOv011_PathEventKunNcer, gOv011_PathEventKunNanr, gOv011_PathEventKunNcgr,
        gOv011_PathEventKunNclr },
} };
