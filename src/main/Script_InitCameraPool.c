/* Keep the pool header initialised here. The code needs two references to its address. */
#include "game/hw_registers.h"
#include "game/scene2d.h"
#include "game/display_load.h"
#include "game/model_resources.h"
#include "game/object_model.h"
#include "game/script_views.h"
#include <nitro/g3.h>
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nnsys/fnd.h>
#include <nnsys/gfd.h>

#include "game/script_objects.h"

typedef struct {
    ScriptCamera *entries;
    int count;
} ScriptCameraPool;

struct Object3dView;
ScriptCameraPool gScriptCameraPool = { 0 };

int Script_InitCameraPool(int count) {
    ScriptCameraPool *pool = &gScriptCameraPool;
    Allocator object;
    u32 flags;

    Fill32(0, pool, sizeof(ScriptCameraPool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(ScriptCamera);

        pool->entries = Memory_AllocForGroup(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    Object3d_InitView(0, 0);
    Object3d_InitView(1, 1);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xffcfffef) | 0x200010;
    NNS_G3dInit();
    NNS_FndInitAllocatorForExpHeap(&object, gMemoryState.heap, 4);
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x8000, 1);
    G3X_Init();
    G3X_InitMtxStack();
    REG_SWAP_BUFFERS = 2;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    flags = (REG_DISPCNT & PLANES_MASK) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(flags | PLANE_BG0);
    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, 0);
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    REG_DISP3DCNT &= 0xffffcffd;
    REG_DISP3DCNT &= 0xcffb;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 8;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 0x10;
    REG_DISP3DCNT &= 0xcfdf;
    G3X_SetFog(0, 0, 0, 0);
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
    G3X_SetOneDotDepth(0);
    REG_VIEWPORT = 0xbfff0000;
    return 1;
}

int Script_FreeCameraPool(void) {
    ScriptCameraPool *pool = &gScriptCameraPool;
    u32 mode;

    if (pool->entries != 0) {
        Memory_FreeBlock(pool->entries);
        pool->entries = 0;
    }
    mode = (REG_DISPCNT & PLANES_MASK) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(mode & ~PLANE_BG0);
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
    return 1;
}

ScriptCamera *Script_CreateCamera(const void *value) {
    ScriptCameraPool *pool = &gScriptCameraPool;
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
