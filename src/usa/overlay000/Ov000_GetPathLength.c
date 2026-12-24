#include "../game/ov000_story.h"

int Ov000_GetPathLength(CurvePath *path, short start, short end, short step) {
    return Ov000_MeasurePath(path, start, end, step);
}
