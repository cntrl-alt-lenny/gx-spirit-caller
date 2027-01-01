#include "game/hw_registers.h"

void GX_VRAMCNT_SetLCDC_(int mask) {
    if (mask & 0x1) {
        REG_VRAMCNT_A = 0x80;
    }
    if (mask & 0x2) {
        REG_VRAMCNT_B = 0x80;
    }
    if (mask & 0x4) {
        REG_VRAMCNT_C = 0x80;
    }
    if (mask & 0x8) {
        REG_VRAMCNT_D = 0x80;
    }
    if (mask & 0x10) {
        REG_VRAMCNT_E = 0x80;
    }
    if (mask & 0x20) {
        REG_VRAMCNT_F = 0x80;
    }
    if (mask & 0x40) {
        REG_VRAMCNT_G = 0x80;
    }
    if (mask & 0x80) {
        REG_VRAMCNT_H = 0x80;
    }
    if (mask & 0x100) {
        REG_VRAMCNT_I = 0x80;
    }
}
