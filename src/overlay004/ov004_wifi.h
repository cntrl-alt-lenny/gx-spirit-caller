#ifndef OV004_WIFI_H
#define OV004_WIFI_H

/* Types shared by the Wi-Fi settings screen, the ARM code of overlay 004 from
 * 0x021e2efc to 0x02200dbc. */

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

/* A screen area in pixels. */
typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} Rect;

#endif
