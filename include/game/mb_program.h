#ifndef GAME_MB_PROGRAM_H_
#define GAME_MB_PROGRAM_H_

typedef struct MbProgram {
    const char *path;           /* 0x00 */
    const unsigned short *title; /* 0x04 */
    const unsigned short *description; /* 0x08 */
    const char *pictureFile;    /* 0x0c */
    const char *colourFile;     /* 0x10 */
    unsigned int gameId;        /* 0x14 */
    unsigned char maxPlayers;   /* 0x18 */
    unsigned char pad19[3];
    unsigned char unk1c[0x20];  /* 0x1c: copied to the end of the layout */
} MbProgram;                    /* 0x3c bytes */

#endif
