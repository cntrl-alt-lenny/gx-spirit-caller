#ifndef GAME_WM_PARENT_INFO_H
#define GAME_WM_PARENT_INFO_H

#include "wireless_parent.h"

/* The scan buffer reserves 0x2c0 bytes for a 0xc0-byte record. */
typedef union {
    unsigned short words[0x160];
    ParentInfo parent;
} WmParentBuffer;

#endif
