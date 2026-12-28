/* The menus of the objects in the player's room (RoomMenus in ov013_core.h). Behind them stand
 * 336 bytes that nothing in this overlay reads: paths of the map and of a test, and numbers. */
typedef struct {
    signed char size;               /* for Ov000_OpenMenu; -1: no menu */
    signed char heading;            /* TEXT_ROOM_HEADINGS + this */
    signed char choices;            /* TEXT_ROOM_CHOICES + this */
    signed char unused;
} RoomMenu;

typedef struct {
    RoomMenu menus[6];              /* by AcademyWork.roomObject - 1 */
    const char *walkFiles[6];
    int unk30[24];
    const char *testFiles[4];
    int unka0[10];
    const char *mapFiles[5][8];
} RoomMenus;

extern char gOv013_EmptyTestFile[];    /* "" */
extern char gOv013_PathMapGake[];    /* "map/N_Gake.LZ5bg" */
extern char gOv013_PathMapMichi[];    /* "map/N_Michi.LZ5bg" */
extern char gOv013_RoomMapFile0_4[];    /* "map/N_Mori1.LZ5bg" */
extern char gOv013_MapPathNMori2[];    /* "map/N_Mori2.LZ5bg" */
extern char gOv013_MapPath_Minato[];    /* "map/N_Minato.LZ5bg" */
extern char gOv013_PathNKaigan1[];    /* "map/N_Kaigan1.LZ5bg" */
extern char gOv013_MapPath_Kaigan2[];    /* "map/N_Kaigan2.LZ5bg" */
extern char gOv013_PathSatelliteNsbmd[];    /* "TEST/Satellite.LZnsbmd" */
extern char gOv013_PathTestSatelliteNsbca[];    /* "TEST/Satellite.LZnsbca" */
extern char gOv013_PathSatelliteNsbma[];    /* "TEST/Satellite.LZnsbma" */
extern char gOv013_RoomWalkFilePath[];    /* "map/Nisi_ArukiAtari.LZ5bg" */

const RoomMenus gOv013_RoomMenus = {
    .menus = {
        { -1, 0, 0, 0 },
        { 2, 1, 1, 0 },
        { -1, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 2, 2, 0 },
        { 1, 3, 3, 0 },
    },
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
