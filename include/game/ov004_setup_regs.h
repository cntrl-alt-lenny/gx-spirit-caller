#ifndef OV004_SETUP_REGS_H
#define OV004_SETUP_REGS_H

/* What the Wi-Fi settings program writes to the hardware registers itself. REG_DB_ is the sub
 * engine, which has the top screen here. */

#include "game/types.h"
#include "game/hw_registers.h"

/* X, Y and the lid, from the other processor. */
#define SHARED_KEYS (*(u16 *)0x027fffa8)
#define SHARED_KEYS_LID 0x8000

#define PALETTES 0x05000000                 /* the main engine's, for layers */
#define PALETTE_SIZE 32

#define IRQ_VBLANK 1                        /* of the interrupt masks */
#define LCD_SWAP 0x8000                     /* of POWCNT1: the main engine has the top screen */

#define TILE_SIZE 32

#define PLANES_MASK 0x1f00                  /* of DISPCNT */
#define PLANES(planes) ((planes) << 8)
#define WINDOWS_MASK 0xe000                 /* of DISPCNT */
#define DISPLAY_ON 0x10000                  /* of DISPCNT */

/* BGCNT: where the tiles (steps of 0x4000) and the map (steps of 0x800) of a layer are. */
#define BGCNT_PRIORITY 3
#define BGCNT_MOSAIC 0x40
#define BGCNT_KEEP (BGCNT_PRIORITY | BGCNT_MOSAIC)
#define BG_TILES(n) ((n) << 2)
#define BG_MAP(n) ((n) << 8)
#define SET_BG_PRIORITY(reg, priority) ((reg) = ((reg) & ~BGCNT_PRIORITY) | (priority))

/* The scroll register of a layer, from a number of pixels. */
#define SCROLL_X(x) ((x) & 0x1ff)
#define SCROLL_Y(y) (((y) << 16) & 0x01ff0000)

/* Bits 8 to 12 select the visible layers on each display. */
static inline int GetBottomLayers(void) {
    return (int)((REG_DISPCNT & PLANES_MASK) >> 8);
}

static inline void SetBottomLayers(int planes) {
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes);
}

static inline int GetTopLayers(void) {
    return (int)((REG_DB_DISPCNT & PLANES_MASK) >> 8);
}

static inline void SetTopLayers(int planes) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes);
}

#endif
