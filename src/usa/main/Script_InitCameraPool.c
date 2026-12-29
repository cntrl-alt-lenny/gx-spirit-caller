/* Keep the pool header initialised here. The code needs two references to its address. */
#include <nitro/g3.h>
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nnsys/fnd.h>
#include <nnsys/gfd.h>

typedef struct {
    void *vtable;
    int a, b, state;
} Object;

#include "../game/script_objects.h"

typedef struct {
    ScriptCamera *entries;
    int count;
} Pool;

extern void *Memory_AllocForGroup(int size, int alignment, int group);
struct Object3dView;
extern struct Object3dView *Object3d_InitView(int mode, int index);
extern void NNS_G3dInit(void);
extern void G3X_SetOneDotDepth(int arg);
extern void G3X_SetFog(int a, int b, int c, short d);
extern void G3X_Init(void);
extern int Script_ResetCamera(ScriptCamera *o);
extern void Memory_FreeBlock(void *block);
Pool gScriptCameraPool = { 0 };

int Script_InitCameraPool(int count) {
    Pool *pool = &gScriptCameraPool;
    Object object;
    u32 flags;

    Fill32(0, pool, sizeof(Pool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(ScriptCamera);

        pool->entries = Memory_AllocForGroup(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    Object3d_InitView(0, 0);
    Object3d_InitView(1, 1);
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | 0x200010;
    NNS_G3dInit();
    NNS_FndInitAllocatorForExpHeap(&object, gMemoryState.heap, 4);
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x8000, 1);
    G3X_Init();
    G3X_InitMtxStack();
    *(volatile u32 *)0x04000540 = 2;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    flags = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((flags | 1) << 8);
    GXx_SetMasterBrightness_((u16 *)0x0400006c, 0);
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    *(volatile u16 *)0x04000060 &= 0xffffcffd;
    *(volatile u16 *)0x04000060 &= 0xcffb;
    *(volatile u16 *)0x04000060 = (*(volatile u16 *)0x04000060 & ~0x3000) | 8;
    *(volatile u16 *)0x04000060 = (*(volatile u16 *)0x04000060 & ~0x3000) | 0x10;
    *(volatile u16 *)0x04000060 &= 0xcfdf;
    G3X_SetFog(0, 0, 0, 0);
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
    G3X_SetOneDotDepth(0);
    *(volatile u32 *)0x04000580 = 0xbfff0000;
    return 1;
}

int Script_FreeCameraPool(void) {
    Pool *pool = &gScriptCameraPool;
    u32 mode;

    if (pool->entries != 0) {
        Memory_FreeBlock(pool->entries);
        pool->entries = 0;
    }
    mode = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((mode & ~1) << 8);
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
    return 1;
}

ScriptCamera *Script_CreateCamera(const void *value) {
    Pool *pool = &gScriptCameraPool;
    ScriptCamera *slot;
    int i;

    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].state.pc == 0) {
            break;
        }
    }
    if (i >= pool->count) {
        return 0;
    }
    slot = &pool->entries[i];
    Fill32(0, slot, sizeof(ScriptCamera));
    slot->state.commands = value;
    Script_ResetCamera(slot);
    return slot;
}
