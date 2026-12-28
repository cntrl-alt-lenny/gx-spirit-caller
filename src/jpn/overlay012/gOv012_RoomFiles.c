#include "../game/ov012_core.h"

/* The sprites of the room, and those of the person and the button of the map; behind them a 3D
 * model with its animations and an empty path, which nothing uses. */
extern char gOv012_PathRoomNcer[], gOv012_PathRoomNanr[];
extern char gOv012_PathRoomNcgr[], gOv012_PathRoomNclr[];
extern char gOv012_PathPersonNcer[], gOv012_PathPersonNanr[];
extern char gOv012_PathPersonNcgr[], gOv012_PathPersonNclr[];
extern char gOv012_PathMapButtonNcer[], gOv012_PathMapButtonNanr[];
extern char gOv012_PathMapButtonNcgr[], gOv012_PathMapButtonNclr[];
extern char gOv012_PathSatelliteNsbmd[], gOv012_PathSatelliteNsbca[], gOv012_PathSatelliteNsbma[];
extern char gOv012_PathEmpty[];

const RoomFiles gOv012_RoomFiles = {
    .sprites = { {
        { gOv012_PathRoomNcer, gOv012_PathRoomNanr, gOv012_PathRoomNcgr, gOv012_PathRoomNclr },
        { gOv012_PathPersonNcer, gOv012_PathPersonNanr, gOv012_PathPersonNcgr,
            gOv012_PathPersonNclr },
        { gOv012_PathMapButtonNcer, gOv012_PathMapButtonNanr, gOv012_PathMapButtonNcgr,
            gOv012_PathMapButtonNclr },
    } },
    .unused = {
        gOv012_PathSatelliteNsbmd, gOv012_PathSatelliteNsbca, gOv012_PathSatelliteNsbma,
        gOv012_PathEmpty,
    },
};
