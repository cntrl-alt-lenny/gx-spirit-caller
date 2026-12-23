typedef unsigned long u32;

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DISPCNT    (*(volatile u32 *)0x04000000)

static inline void GXS_SetVisiblePlane(int plane) {
    REG_DB_DISPCNT = (u32)((REG_DB_DISPCNT & ~0x1f00) | (plane << 8));
}

static inline int GXS_GetVisiblePlane(void) {
    return (int)((REG_DB_DISPCNT & 0x1f00) >> 8);
}

static inline void GX_SetVisiblePlane(int plane) {
    REG_DISPCNT = (u32)((REG_DISPCNT & ~0x1f00) | (plane << 8));
}

static inline int GX_GetVisiblePlane(void) {
    return (int)((REG_DISPCNT & 0x1f00) >> 8);
}

void func_ov004_021ff890(int screen, int plane) {
    if (screen == 1) {
        GXS_SetVisiblePlane(GXS_GetVisiblePlane() | plane);
    } else {
        GX_SetVisiblePlane(GX_GetVisiblePlane() | plane);
    }
}
