/* Finds the tangents when all points are there. */
#include "../game/ov000_story.h"

void Ov000_FinishPath(CurvePath *path, int mode) {
    switch (mode) {
    case PATH_PLAIN:
        Ov000_FindPathTangents(path);
        break;
    case PATH_SMOOTH:
        Ov000_FindPathTangents(path);
        Ov000_SmoothPathTangents(path);
        Ov000_SmoothPathTangents(path);
        Ov000_SmoothPathTangents(path);
        break;
    case PATH_SMOOTH_SCALED:
        Ov000_FindPathTangents(path);
        Ov000_SmoothPathTangents(path);
        Ov000_ScalePathTangents(path);
        Ov000_SmoothPathTangents(path);
        Ov000_ScalePathTangents(path);
        Ov000_SmoothPathTangents(path);
        Ov000_ScalePathTangents(path);
        break;
    }
}
