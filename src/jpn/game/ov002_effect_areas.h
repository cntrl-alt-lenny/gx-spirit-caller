#ifndef GAME_OV002_EFFECT_AREAS_H_
#define GAME_OV002_EFFECT_AREAS_H_

enum { OV002_EFFECT_AREA_COUNT = 16 };

typedef struct {
    short x, y, z;
} Ov002AreaPosition;

typedef struct {
    short neighbour[2];
    short pictureIndex;
} Ov002AreaNeighbours;

extern Ov002AreaPosition gOv002_DuelEffectAreaPositions[OV002_EFFECT_AREA_COUNT];
extern Ov002AreaNeighbours gOv002_AreaNeighbours[17];

#endif
