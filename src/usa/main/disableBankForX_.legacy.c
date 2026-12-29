#include "../game/gx_banks.h"
#include "../game/system_start.h"
#include "../game/vram_banks.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The control registers of the VRAM banks. 0x04000247 is not one of them. */
#define REG_VRAMCNT_A (*(u8 *)0x04000240)
#define REG_VRAMCNT_B (*(u8 *)0x04000241)
#define REG_VRAMCNT_C (*(u8 *)0x04000242)
#define REG_VRAMCNT_D (*(u8 *)0x04000243)
#define REG_VRAMCNT_E (*(u8 *)0x04000244)
#define REG_VRAMCNT_F (*(u8 *)0x04000245)
#define REG_VRAMCNT_G (*(u8 *)0x04000246)
#define REG_VRAMCNT_H (*(u8 *)0x04000248)
#define REG_VRAMCNT_I (*(u8 *)0x04000249)

/* Turns off the banks of one use (`held`, bit 0 for bank A up to bit 8 for bank I), unlocks them
 * and returns which they were. */
u32 disableBankForX_(u16 *held) {
    u32 banks = *held;

    *held = 0;
    if (banks & 0x1) {
        REG_VRAMCNT_A = 0;
    }
    if (banks & 0x2) {
        REG_VRAMCNT_B = 0;
    }
    if (banks & 0x4) {
        REG_VRAMCNT_C = 0;
    }
    if (banks & 0x8) {
        REG_VRAMCNT_D = 0;
    }
    if (banks & 0x10) {
        REG_VRAMCNT_E = 0;
    }
    if (banks & 0x20) {
        REG_VRAMCNT_F = 0;
    }
    if (banks & 0x40) {
        REG_VRAMCNT_G = 0;
    }
    if (banks & 0x80) {
        REG_VRAMCNT_H = 0;
    }
    if (banks & 0x100) {
        REG_VRAMCNT_I = 0;
    }
    OSi_UnlockVram((u16)banks, gGxVramLockId);
    return banks;
}
