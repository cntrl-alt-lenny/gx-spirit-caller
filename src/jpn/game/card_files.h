#ifndef GAME_CARD_FILES_H_
#define GAME_CARD_FILES_H_

#include "game/types.h"

typedef struct CardRecord {
    u32 id : 13, attack : 9, defence : 9, : 1;
    u32 kind : 4, attribute : 4, level : 4, icon : 3;
    u32 type : 5, rarity : 3, pack : 5, : 4;
} CardRecord;                       /* 8 bytes */

typedef struct {
    int name, text;                 /* byte offsets in separate files */
} TextOffsets;
typedef struct {
    u16 first, second;              /* the second can also select a test in gCardLinkGroupTests */
} CardLink;
typedef struct CardFiles {
    int language;
    char *names;
    union {
        TextOffsets *offsets;
        int *words;
    };
    u16 *sortOrder;
    int *dialogOffsets;
    char *dialog;
    int *gameOffsets;
    char *gameText;
    char pad20[0xc];
    int *textureOffsets;            /* 0x2c: 128-pixel pictures */
    CardRecord *cards;
    u16 *indices;
    CardLink *links;
} CardFiles;                        /* 0x3c bytes */

extern CardFiles gDuelSelectCardDataWork;

#endif
