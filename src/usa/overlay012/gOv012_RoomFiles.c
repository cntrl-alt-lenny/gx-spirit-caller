#include "../game/ov012_strings.h"
#include "../game/ov012_core.h"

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
