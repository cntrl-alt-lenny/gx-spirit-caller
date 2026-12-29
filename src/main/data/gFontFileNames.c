#include "game/text.h"

extern char data_020c3d00[];
extern char data_020c3d24[];
extern char data_020c3d0c[];
extern char data_020c3d60[];
extern char data_020c3cf4[];
extern char data_020c3d18[];
extern char data_020c3d30[];
extern char data_020c3d54[];
extern char data_020c3d48[];
extern char data_020c3d3c[];
extern char data_020c3d6c[];
extern char gFontFileNameLC08[];
extern char data_020c3d78[];
extern char data_020c3cb0[];
extern char data_020c3d84[];
extern char data_020c3cb8[];
extern char data_020c3d90[];
extern char data_020c3cc0[];

char *const gFontFileNames[FONT_COUNT][2] = {
    { data_020c3d00, data_020c3d24 },
    { data_020c3d0c, data_020c3d60 },
    { data_020c3cf4, data_020c3d18 },
    { data_020c3d30, data_020c3d54 },
    { data_020c3d48, data_020c3d3c },
    { data_020c3d6c, gFontFileNameLC08 },
    { data_020c3d78, data_020c3cb0 },
    { data_020c3d84, data_020c3cb8 },
    { data_020c3d90, data_020c3cc0 },
};
