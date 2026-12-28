/* Paths of the backgrounds, and the steps of the scene. */
#include "../game/ov011_core.h"

SceneStep gOv011_MapSteps[] = {
    Ov011_InitMap,
    Ov011_StartMap,
    Ov011_UpdateMap,
    Ov011_FinishMap,
    0,
};

extern char gOv011_PathSimaTyuou[], gOv011_PathSimaNisi[], gOv011_PathSimaMinami[];
extern char gOv011_PathSimaHigasi[], gOv011_PathSimaKita[];

/* The island with one area lighter. */
char *gOv011_AreaPaths[AREAS] = {
    gOv011_PathSimaTyuou, gOv011_PathSimaNisi, gOv011_PathSimaMinami, gOv011_PathSimaHigasi,
    gOv011_PathSimaKita,
};

extern char gOv011_PathMapSita01[], gOv011_PathTyuouMap[], gOv011_PathNisiMap[];
extern char gOv011_PathMinamiMap[], gOv011_PathHigasiMap[], gOv011_PathKitaMap[];

/* The pictures of the island and of the areas. */
char *gOv011_BackgroundPaths[1 + AREAS] = {
    gOv011_PathMapSita01, gOv011_PathTyuouMap, gOv011_PathNisiMap, gOv011_PathMinamiMap,
    gOv011_PathHigasiMap, gOv011_PathKitaMap,
};
