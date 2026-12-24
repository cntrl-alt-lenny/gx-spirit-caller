/* The files of the academy (AcademyFiles in ov013_core.h): the backgrounds of the two screens,
 * which Ov013_LoadBackgrounds loads, and files of the player's room and of the map, which nothing
 * here uses. */
typedef struct {
    unsigned int f00, f04, f08, f0c, f10;
    unsigned char params[12];
    const char *backgrounds[2];
    unsigned int unk28[3];
    const char *roomFiles[12];
} AcademyFiles;

extern char data_ov013_021cb9c4[];    /* "map/Nisi_Atari.LZ5bg" */
extern char data_ov013_021cb9dc[];    /* "MyRoom/High_Pc.LZ5bg" */
extern char data_ov013_021cb9f4[];    /* "MyRoom/High_Bed.LZ5bg" */
extern char data_ov013_021cba0c[];    /* "MyRoom/High_Pda.LZ5bg" */
extern char data_ov013_021cba24[];    /* "MyRoom/High_Door.LZ5bg" */
extern char data_ov013_021cba3c[];    /* "MyRoom/High_Disk.LZ5bg" */
extern char data_ov013_021cba54[];    /* "BustupBG/b_bg101.LZ5bg" */
extern char data_ov013_021cbab4[];    /* "/MyRoom/RoomAtari.LZ5bg" */
extern char data_ov013_021cbacc[];    /* "MyRoom/High_Chest.LZ5bg" */
extern char data_ov013_021cbb00[];    /* "Academia/Academy_Sita.LZ5bg" */

const AcademyFiles data_ov013_021cb750 = {
    .f00 = 1, .f04 = 0x1000, .f08 = 8, .f0c = 0x3c, .f10 = 1,
    .params = { 0x20, 0x40, 0x40, 0x40, 0x40, 0x40, 0x05, 0x01, 0x04, 0x00, 0x03, 0x02 },
    .backgrounds = { data_ov013_021cbb00, data_ov013_021cba54 },
    .unk28 = { 0x819336e3, 0x35002995, 0x81188e57 },
    .roomFiles = {
        data_ov013_021cbab4,
        data_ov013_021cb9c4,
        data_ov013_021cb9c4,
        data_ov013_021cb9c4,
        data_ov013_021cb9c4,
        data_ov013_021cb9c4,
        data_ov013_021cba24,
        data_ov013_021cba3c,
        data_ov013_021cbacc,
        data_ov013_021cb9f4,
        data_ov013_021cba0c,
        data_ov013_021cb9dc,
    },
};
