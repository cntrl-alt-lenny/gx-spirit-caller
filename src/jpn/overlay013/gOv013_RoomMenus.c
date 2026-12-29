#include "../game/ov013_room_menus.h"
#include "../game/ov013_strings.h"
/* The menus of the objects in the player's room (RoomMenuData in ov013_room_menus.h). Behind them stand
 * 336 bytes that nothing in this overlay reads: paths of the map and of a test, and numbers. */

const RoomMenuData gOv013_RoomMenus = {
    .entries = { {
        { -1, 0, 0, 0 },
        { 2, 1, 1, 0 },
        { -1, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 2, 2, 0 },
        { 1, 3, 3, 0 },
    } },
    .walkFiles = {
        gOv013_RoomWalkFilePath,
        gOv013_RoomWalkFilePath,
        gOv013_RoomWalkFilePath,
        gOv013_RoomWalkFilePath,
        gOv013_RoomWalkFilePath,
        gOv013_RoomWalkFilePath,
    },
    .unk30 = {
        0x100, 0x100, 0x200, 0x200, 0x200, 0x200, 0x200, 0x200,
        0x200, 0x200, 0x200, 0x200, 0, 0, 0xa000, -0x5000,
        0x400, 0, 0, 0x800, -0xf000, 0xa000, 0xc00, 0,
    },
    .testFiles = {
        gOv013_PathSatelliteNsbmd,
        gOv013_PathTestSatelliteNsbca,
        gOv013_PathSatelliteNsbma,
        gOv013_EmptyTestFile,
    },
    .mapFiles = {
        {
            gOv013_PathMapMichi,
            gOv013_MapPathNMori2,
            gOv013_PathNKaigan1,
            gOv013_MapPath_Kaigan2,
            gOv013_RoomMapFile0_4,
            gOv013_MapPath_Minato,
            gOv013_PathMapGake,
            0,
        },
        {
            gOv013_PathMapMichi,
            gOv013_MapPathNMori2,
            gOv013_PathNKaigan1,
            gOv013_MapPath_Kaigan2,
            gOv013_RoomMapFile0_4,
            gOv013_MapPath_Minato,
            gOv013_PathMapGake,
            0,
        },
        {
            gOv013_PathMapMichi,
            gOv013_MapPathNMori2,
            gOv013_PathNKaigan1,
            gOv013_MapPath_Kaigan2,
            gOv013_RoomMapFile0_4,
            gOv013_MapPath_Minato,
            gOv013_PathMapGake,
            0,
        },
        {
            gOv013_PathMapMichi,
            gOv013_MapPathNMori2,
            gOv013_PathNKaigan1,
            gOv013_MapPath_Kaigan2,
            gOv013_RoomMapFile0_4,
            gOv013_MapPath_Minato,
            gOv013_PathMapGake,
            0,
        },
        {
            gOv013_PathMapMichi,
            gOv013_MapPathNMori2,
            gOv013_PathNKaigan1,
            gOv013_MapPath_Kaigan2,
            gOv013_RoomMapFile0_4,
            gOv013_MapPath_Minato,
            gOv013_PathMapGake,
            0,
        },
    },
};
