#ifndef GAME_MULTIBYTE_FUNCTIONS_H_
#define GAME_MULTIBYTE_FUNCTIONS_H_

#include "../game/time_formats.h"

/* mbtowc and wctomb call the first and second entries respectively. */
typedef struct {
    int (*toWide)(unsigned short *out, const char *src, unsigned int length);
    int (*fromWide)(char *out, int value);
} MultibyteFunctions;

typedef struct {
    TimeFormats *timeFormats;
    CharacterOrder *characterOrder;
    MultibyteFunctions *functions;
} MultibyteState;

extern MultibyteFunctions gNoconvMultibyteFuncs;
extern MultibyteState gMultibyteState;
extern int __mbtowc_noconv(unsigned short *out, const char *src, unsigned int length);
extern int __wctomb_noconv(char *out, int value);
extern int wctomb(char *out, int value);

#endif
