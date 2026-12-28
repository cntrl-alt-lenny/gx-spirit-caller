#include "../game/ov012_core.h"

/* The highlights of the places on the map, the same for each part of it. The view of the map is
 * not used. */
extern char gOv012_PathMapMichi[], gOv012_PathMapMori2[], gOv012_PathMapKaigan1[];
extern char gOv012_PathMapKaigan2[], gOv012_PathMapMori1[], gOv012_PathMapMinato[];
extern char gOv012_PathMapGake[];

#define PLACES \
    { gOv012_PathMapMichi, gOv012_PathMapMori2, gOv012_PathMapKaigan1, gOv012_PathMapKaigan2, \
        gOv012_PathMapMori1, gOv012_PathMapMinato, gOv012_PathMapGake }

const MapPicturePaths gOv012_MapPicturePaths = { { PLACES, PLACES, PLACES, PLACES, PLACES } };
