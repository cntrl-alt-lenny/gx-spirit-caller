/* The files of the academy (AcademyFiles in ov013_core.h): the backgrounds of the two screens,
 * which Ov013_LoadBackgrounds loads, and files of the player's room and of the map, which nothing
 * here uses. unk14 and outlines are the same bytes as unk16 and outlines of gOv012_ButtonSizes, in
 * the player's room. */
typedef struct {
    unsigned int unk00, unk04, unk08, unk0c, unk10;
    unsigned char unk14[6];
    unsigned char outlines[6];
    const char *backgrounds[2];
    unsigned int unk28[3];
    const char *roomFiles[12];
} AcademyFiles;

extern char gOv013_PathNisiAtari[];    /* "map/Nisi_Atari.LZ5bg" */
extern char gOv013_PathHighPc[];    /* "MyRoom/High_Pc.LZ5bg" */
extern char gOv013_PathMyRoomHighBed[];    /* "MyRoom/High_Bed.LZ5bg" */
extern char gOv013_PathHighPda[];    /* "MyRoom/High_Pda.LZ5bg" */
extern char gOv013_HighDoorPath[];    /* "MyRoom/High_Door.LZ5bg" */
extern char gOv013_HighDiskPath[];    /* "MyRoom/High_Disk.LZ5bg" */
extern char gOv013_AcademyUpperBackgroundPath[];    /* "BustupBG/b_bg101.LZ5bg" */
extern char gOv013_PathRoomAtari[];    /* "/MyRoom/RoomAtari.LZ5bg" */
extern char gOv013_PathHighChest[];    /* "MyRoom/High_Chest.LZ5bg" */
extern char gOv013_AcademySitaPath[];    /* "Academia/Academy_Sita.LZ5bg" */

const AcademyFiles gOv013_AcademyFiles = {
    .unk00 = 1, .unk04 = 0x1000, .unk08 = 8, .unk0c = 60, .unk10 = 1,
    .unk14 = { 0x20, 0x40, 0x40, 0x40, 0x40, 0x40 },
    .outlines = { 5, 1, 4, 0, 3, 2 },
    .backgrounds = { gOv013_AcademySitaPath, gOv013_AcademyUpperBackgroundPath },
    .unk28 = { 0x819336e3, 0x35002995, 0x81188e57 },
    .roomFiles = {
        gOv013_PathRoomAtari,
        gOv013_PathNisiAtari,
        gOv013_PathNisiAtari,
        gOv013_PathNisiAtari,
        gOv013_PathNisiAtari,
        gOv013_PathNisiAtari,
        gOv013_HighDoorPath,
        gOv013_HighDiskPath,
        gOv013_PathHighChest,
        gOv013_PathMyRoomHighBed,
        gOv013_PathHighPda,
        gOv013_PathHighPc,
    },
};
