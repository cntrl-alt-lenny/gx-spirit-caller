typedef unsigned int u32;

static inline int GX_GetVisiblePlane(void) {
    return (int)((*(volatile u32 *)0x04000000 & 0x1f00) >> 8);
}

static inline void GX_SetVisiblePlane(int plane) {
    *(volatile u32 *)0x04000000 = (u32)((*(volatile u32 *)0x04000000 & ~0x1f00) | (plane << 8));
}

static inline int GXS_GetVisiblePlane(void) {
    return (int)((*(volatile u32 *)0x04001000 & 0x1f00) >> 8);
}

static inline void GXS_SetVisiblePlane(int plane) {
    *(volatile u32 *)0x04001000 = (u32)((*(volatile u32 *)0x04001000 & ~0x1f00) | (plane << 8));
}

void func_ov004_021ff834(int screen, int planes) {
    if (screen == 1) {
        GXS_SetVisiblePlane(GXS_GetVisiblePlane() & ~planes);
    } else {
        GX_SetVisiblePlane(GX_GetVisiblePlane() & ~planes);
    }
}
