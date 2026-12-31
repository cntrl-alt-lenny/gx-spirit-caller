#ifndef GAME_SAVED_USER_H_
#define GAME_SAVED_USER_H_

#include "game/dwc_record.h"

/* This player's own record, kept with the saved game. */
typedef struct DwcUserData {
    int size;                       /* 0x40 */
    DwcRecord tempLoginId;          /* 0x04: used until the server has accepted a login ID */
    DwcRecord loginId;              /* 0x10 */
    int profileId;                  /* 0x1c */
    unsigned int flags;             /* 0x20: bit 0: changed, is to be saved */
    unsigned int gameCode;          /* 0x24: four letters */
    int unk28[5];
    int crc;                        /* 0x3c */
} DwcUserData;                      /* 0x40 bytes */

extern DwcUserData gSave_DwcUserData;

#endif
