#include "game/ov011_core.h"

extern char gOv011_PathTyuouObj1Ncer[], gOv011_PathTyuouObj1Nanr[];
extern char gOv011_PathTyuouObj1Ncgr[], gOv011_PathTyuouObj1Nclr[];
extern char gOv011_PathNisiObjNcer[], gOv011_PathNisiObjNanr[];
extern char gOv011_PathNisiObjNcgr[], gOv011_PathNisiObjNclr[];
extern char gOv011_PathMinamiObjNcer[], gOv011_PathMinamiObjNanr[];
extern char gOv011_PathMinamiObjNcgr[], gOv011_PathMinamiObjNclr[];
extern char gOv011_PathHigasiObjNcer[], gOv011_PathHigasiObjNanr[];
extern char gOv011_PathHigasiObjNcgr[], gOv011_PathHigasiObjNclr[];

/* The sprites of the buildings of the areas from AREA_CENTRE to AREA_EAST. Those of AREA_NORTH
 * follow in memory in gOv011_NorthFiles, which has its own name because the code uses that
 * address, too. */
const SpriteFiles gOv011_PlaceFiles[AREAS - 1] = {
    { gOv011_PathTyuouObj1Ncer, gOv011_PathTyuouObj1Nanr, gOv011_PathTyuouObj1Ncgr,
        gOv011_PathTyuouObj1Nclr },
    { gOv011_PathNisiObjNcer, gOv011_PathNisiObjNanr, gOv011_PathNisiObjNcgr,
        gOv011_PathNisiObjNclr },
    { gOv011_PathMinamiObjNcer, gOv011_PathMinamiObjNanr, gOv011_PathMinamiObjNcgr,
        gOv011_PathMinamiObjNclr },
    { gOv011_PathHigasiObjNcer, gOv011_PathHigasiObjNanr, gOv011_PathHigasiObjNcgr,
        gOv011_PathHigasiObjNclr },
};
