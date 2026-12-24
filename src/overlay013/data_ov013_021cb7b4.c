/* The menus of the objects in the player's room (RoomMenus in ov013_core.h). Behind them stand
 * 336 bytes that nothing in this overlay reads: paths of the map and of a test, and numbers. */
typedef struct {
    signed char size;               /* for Ov000_OpenMenu; -1: no menu */
    signed char heading;            /* text 0x51d + this */
    signed char choices;            /* text 0x521 + this */
    signed char unused;
} RoomMenu;

typedef struct {
    RoomMenu menus[6];
    const char *walkFiles[6];
    int unk30[24];
    const char *testFiles[4];
    int unka0[10];
    const char *mapFiles[5][8];
} RoomMenus;

extern char data_ov013_021cb920[];    /* "" */
extern char data_ov013_021cb924[];    /* "map/N_Gake.LZ5bg" */
extern char data_ov013_021cb938[];    /* "map/N_Michi.LZ5bg" */
extern char data_ov013_021cb94c[];    /* "map/N_Mori1.LZ5bg" */
extern char data_ov013_021cb960[];    /* "map/N_Mori2.LZ5bg" */
extern char data_ov013_021cb974[];    /* "map/N_Minato.LZ5bg" */
extern char data_ov013_021cb988[];    /* "map/N_Kaigan1.LZ5bg" */
extern char data_ov013_021cb99c[];    /* "map/N_Kaigan2.LZ5bg" */
extern char data_ov013_021cba6c[];    /* "TEST/Satellite.LZnsbmd" */
extern char data_ov013_021cba84[];    /* "TEST/Satellite.LZnsbca" */
extern char data_ov013_021cba9c[];    /* "TEST/Satellite.LZnsbma" */
extern char data_ov013_021cbae4[];    /* "map/Nisi_ArukiAtari.LZ5bg" */

const RoomMenus data_ov013_021cb7b4 = {
    .menus = {
        { -1, 0, 0, 0 },
        { 2, 1, 1, 0 },
        { -1, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 2, 2, 0 },
        { 1, 3, 3, 0 },
    },
    .walkFiles = {
        data_ov013_021cbae4,
        data_ov013_021cbae4,
        data_ov013_021cbae4,
        data_ov013_021cbae4,
        data_ov013_021cbae4,
        data_ov013_021cbae4,
    },
    .unk30 = {
        0x100, 0x100, 0x200, 0x200, 0x200, 0x200, 0x200, 0x200,
        0x200, 0x200, 0x200, 0x200, 0, 0, 0xa000, -0x5000,
        0x400, 0, 0, 0x800, -0xf000, 0xa000, 0xc00, 0,
    },
    .testFiles = {
        data_ov013_021cba6c,
        data_ov013_021cba84,
        data_ov013_021cba9c,
        data_ov013_021cb920,
    },
    .mapFiles = {
        {
            data_ov013_021cb938,
            data_ov013_021cb960,
            data_ov013_021cb988,
            data_ov013_021cb99c,
            data_ov013_021cb94c,
            data_ov013_021cb974,
            data_ov013_021cb924,
            0,
        },
        {
            data_ov013_021cb938,
            data_ov013_021cb960,
            data_ov013_021cb988,
            data_ov013_021cb99c,
            data_ov013_021cb94c,
            data_ov013_021cb974,
            data_ov013_021cb924,
            0,
        },
        {
            data_ov013_021cb938,
            data_ov013_021cb960,
            data_ov013_021cb988,
            data_ov013_021cb99c,
            data_ov013_021cb94c,
            data_ov013_021cb974,
            data_ov013_021cb924,
            0,
        },
        {
            data_ov013_021cb938,
            data_ov013_021cb960,
            data_ov013_021cb988,
            data_ov013_021cb99c,
            data_ov013_021cb94c,
            data_ov013_021cb974,
            data_ov013_021cb924,
            0,
        },
        {
            data_ov013_021cb938,
            data_ov013_021cb960,
            data_ov013_021cb988,
            data_ov013_021cb99c,
            data_ov013_021cb94c,
            data_ov013_021cb974,
            data_ov013_021cb924,
            0,
        },
    },
};
