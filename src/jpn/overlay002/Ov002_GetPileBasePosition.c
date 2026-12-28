#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

typedef struct { int x, y; } Point;
typedef struct {
    int pad;
    unsigned int unused : 3;
    unsigned int flags : 2;
    unsigned int rest : 27;
} State;
extern State gSave;
extern int gOv002_DuelInfo[];
extern int gOv002_PileColumnX[];
extern int gOv002_PileBaseY[];
extern int gOv002_PileFieldAndGraveOffsetY[];
extern Point gOv002_RemovedPilePositions[];

void Ov002_GetPileBasePosition(Point *out, int player, int area) {
    Point p;
    unsigned int flags;

    switch (area) {
    case FIELD_SLOT:
        p.x = gOv002_PileColumnX[(player == (gOv002_DuelInfo[1] ^ 1)) ^ 1];
        p.y = gOv002_PileBaseY[player == (gOv002_DuelInfo[1] ^ 1)] +
                gOv002_PileFieldAndGraveOffsetY[player == (gOv002_DuelInfo[1] ^ 1)];
        break;
    case EXTRA_DECK:
        p.x = gOv002_PileColumnX[(player == (gOv002_DuelInfo[1] ^ 1)) ^ 1];
        p.y = gOv002_PileBaseY[player == (gOv002_DuelInfo[1] ^ 1)];
        break;
    case DECK:
        p.x = gOv002_PileColumnX[player == (gOv002_DuelInfo[1] ^ 1)];
        p.y = gOv002_PileBaseY[player == (gOv002_DuelInfo[1] ^ 1)];
        break;
    case GRAVE:
        p.x = gOv002_PileColumnX[player == (gOv002_DuelInfo[1] ^ 1)];
        p.y = gOv002_PileBaseY[player == (gOv002_DuelInfo[1] ^ 1)] +
                gOv002_PileFieldAndGraveOffsetY[player == (gOv002_DuelInfo[1] ^ 1)];
        break;
    case REMOVED: {
        area = player == (gOv002_DuelInfo[1] ^ 1);
        Point *entry = &gOv002_RemovedPilePositions[area];
        p.x = entry->x;
        p.y = entry->y;
        break;
    }
    }
    flags = gSave.flags;
    if (flags & 1) {
        p.x -= 24;
    }
    if (flags & 2) {
        p.y -= 16;
    }
    *out = p;
}
