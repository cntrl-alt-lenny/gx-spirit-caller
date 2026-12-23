/* The files of the academy (AcademyFiles in ov013_core.h): the backgrounds of the two screens,
 * which Ov013_LoadBackgrounds loads, and files of the player's room and of the map, which nothing
 * here uses. The paths are addresses, not symbols: with symbols the table would not be
 * read-only. */
typedef struct {
    unsigned int f00, f04, f08, f0c, f10;
    unsigned char params[12];
    void *backgrounds[2];
    unsigned int unk28[3];
    void *roomFiles[12];
} AcademyFiles;

const AcademyFiles data_ov013_021cb750 = {
    .f00 = 1, .f04 = 0x1000, .f08 = 8, .f0c = 0x3c, .f10 = 1,
    .params = { 0x20, 0x40, 0x40, 0x40, 0x40, 0x40, 0x05, 0x01, 0x04, 0x00, 0x03, 0x02 },
    .backgrounds = { (void *)0x021cbb00, (void *)0x021cba54 },
    .unk28 = { 0x819336e3, 0x35002995, 0x81188e57 },
    .roomFiles = {
        (void *)0x021cbab4, (void *)0x021cb9c4, (void *)0x021cb9c4, (void *)0x021cb9c4,
        (void *)0x021cb9c4, (void *)0x021cb9c4, (void *)0x021cba24, (void *)0x021cba3c,
        (void *)0x021cbacc, (void *)0x021cb9f4, (void *)0x021cba0c, (void *)0x021cb9dc,
    },
};
