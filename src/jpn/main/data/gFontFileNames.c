#include "../../game/text.h"

extern char data_020c3c20[];
extern char data_020c3c44[];
extern char data_020c3c2c[];
extern char data_020c3c80[];
extern char data_020c3c14[];
extern char data_020c3c38[];
extern char data_020c3c50[];
extern char data_020c3c74[];
extern char data_020c3c68[];
extern char data_020c3c5c[];
extern char data_020c3c8c[];
extern char gFontFileNameLC08[];
extern char data_020c3c98[];
extern char data_020c3bd0[];
extern char data_020c3ca4[];
extern char data_020c3bd8[];
extern char data_020c3cb0[];
extern char data_020c3be0[];

char *const gFontFileNames[FONT_COUNT][2] = {
    { data_020c3c20, data_020c3c44 },
    { data_020c3c2c, data_020c3c80 },
    { data_020c3c14, data_020c3c38 },
    { data_020c3c50, data_020c3c74 },
    { data_020c3c68, data_020c3c5c },
    { data_020c3c8c, gFontFileNameLC08 },
    { data_020c3c98, data_020c3bd0 },
    { data_020c3ca4, data_020c3bd8 },
    { data_020c3cb0, data_020c3be0 },
};
