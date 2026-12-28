#include "../game/ov011_core.h"

extern char gOv011_PathKitaObjNcer[], gOv011_PathKitaObjNanr[];
extern char gOv011_PathKitaObjNcgr[], gOv011_PathKitaObjNclr[];

/* The last row of gOv011_PlaceFiles. */
const SpriteFiles gOv011_NorthFiles = {
    gOv011_PathKitaObjNcer, gOv011_PathKitaObjNanr, gOv011_PathKitaObjNcgr, gOv011_PathKitaObjNclr,
};
