#ifndef GAME_WM_SCAN_H
#define GAME_WM_SCAN_H

#include "game/types.h"

typedef struct ScannedNetwork {
    u16 lengthInHalfwords;
    u16 info;
    u8 address[6];
    u16 networkNameBytes;
    u8 networkName[0x20];
    u16 flags;
    u16 basicRates;         /* (guess) up to unk34 as in WcmBssDesc */
    u16 supportedRates;     /* (guess) */
    u16 beaconInterval;
    u16 unk34;
    u16 channel;
    u16 unk38[2];
    u16 gameBytes;          /* WM_GetOtherElements returns no elements when game info is present. */
    u16 elementCount;
    u8 elements[0x80];
} ScannedNetwork;

typedef struct {
    u8 type;
    u8 length;
    u8 *data;
} WmElement;

typedef struct {
    u8 count;
    WmElement entries[16];
} ElementList;

#endif
