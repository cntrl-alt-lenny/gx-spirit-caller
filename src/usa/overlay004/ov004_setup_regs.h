#ifndef OV004_SETUP_REGS_H
#define OV004_SETUP_REGS_H

/* Hardware registers that the Wi-Fi settings program writes itself. REG_DB_ is the sub engine,
 * which has the top screen here. */

#include "game/types.h"

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_BG0OFS (*(volatile u32 *)0x04000010)
#define REG_BG1OFS (*(volatile u32 *)0x04000014)
#define REG_BG2OFS (*(volatile u32 *)0x04000018)
#define REG_BG3OFS (*(volatile u32 *)0x0400001c)
#define REG_WIN0H (*(volatile u16 *)0x04000040)
#define REG_WIN1H (*(volatile u16 *)0x04000042)
#define REG_WIN0V (*(volatile u16 *)0x04000044)
#define REG_WIN1V (*(volatile u16 *)0x04000046)
#define REG_WININ (*(volatile u16 *)0x04000048)
#define REG_WINOUT (*(volatile u16 *)0x0400004a)
#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_MASTER_BRIGHT (*(volatile u16 *)0x0400006c)
#define REG_KEYINPUT (*(volatile u16 *)0x04000130)
#define REG_IME (*(volatile u16 *)0x04000208)
#define REG_IE (*(volatile u32 *)0x04000210)
#define REG_POWCNT1 (*(volatile u16 *)0x04000304)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG0CNT (*(volatile u16 *)0x04001008)
#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100a)
#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)
#define REG_DB_BG3CNT (*(volatile u16 *)0x0400100e)
#define REG_DB_BG0OFS (*(volatile u32 *)0x04001010)
#define REG_DB_BG1OFS (*(volatile u32 *)0x04001014)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)
#define REG_DB_WIN0H (*(volatile u16 *)0x04001040)
#define REG_DB_WIN1H (*(volatile u16 *)0x04001042)
#define REG_DB_WIN0V (*(volatile u16 *)0x04001044)
#define REG_DB_WIN1V (*(volatile u16 *)0x04001046)
#define REG_DB_WININ (*(volatile u16 *)0x04001048)
#define REG_DB_WINOUT (*(volatile u16 *)0x0400104a)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)
#define REG_DB_MASTER_BRIGHT (*(volatile u16 *)0x0400106c)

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
