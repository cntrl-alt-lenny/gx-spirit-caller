#ifndef GAME_WM_SCAN_H
#define GAME_WM_SCAN_H

#include "game/types.h"

typedef struct ScannedNetwork {
    u16 unk00;
    u16 unk02;
    u8 address[6];
    u16 unk0a;
    u8 networkName[0x20];
    u16 flags;
    u16 unk_2e[7];
    u16 gameBytes;          /* WM_GetOtherElements returns no elements when game info is present. */
    u16 unk3e;
    u8 unk40[0x80];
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
