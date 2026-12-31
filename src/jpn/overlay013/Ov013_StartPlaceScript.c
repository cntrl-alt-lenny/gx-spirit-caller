#include "../game/ov013_core.h"

/* Starts the script of the place where the player is now, with its menu if it has one. Returns 0
 * if there is none: the store has no clerk. */
int Ov013_StartPlaceScript(void) {
    AcademyWork *work = &gOv013_Work;
    char *path = 0;

    switch (gOv013_Scene.work.place) {
    case PLACE_STORE:
        switch (Store_GetClerk()) {
        case CLERK_TOME:
            path = gOv013_PathShopTome;
            break;
        case CLERK_SEIKO:
        case CLERK_SEIKO_LATE:
            path = gOv013_PathShopSeiko;
            break;
        }
        break;
    case PLACE_REFERENCE_ROOM:
        if (ReferenceRoom_IsOpen()) {
            if (work->cameBack) {
                path = gOv013_PathReferenceRet;
            } else {
                path = gOv013_PathReference;
            }
        } else {
            path = gOv013_PathReferenceNo;
        }
        break;
    default:
        path = gOv013_PathNoEvent;
        break;
    }
    if (path) {
        Ov000_RunScriptFile(path);
    }
    return path != 0;
}
