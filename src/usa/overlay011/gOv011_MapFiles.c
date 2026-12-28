#include "../game/ov011_core.h"

extern char gOv011_PathHitoObjNcer[], gOv011_PathHitoObjNanr[];
extern char gOv011_PathHitoObjNcgr[], gOv011_PathHitoObjNclr[];
extern char gOv011_PathSitaMapButtonNcer[], gOv011_PathSitaMapButtonNanr[];
extern char gOv011_PathSitaMapButtonNcgr[], gOv011_PathSitaMapButtonNclr[];
extern char gOv011_PathRadarObjNcer[], gOv011_PathRadarObjNanr[];
extern char gOv011_PathRadarObjNcgr[], gOv011_PathRadarObjNclr[];
extern char gOv011_PathEventKunNcer[], gOv011_PathEventKunNanr[];
extern char gOv011_PathEventKunNcgr[], gOv011_PathEventKunNclr[];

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
