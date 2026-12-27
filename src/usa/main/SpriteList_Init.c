#include "../game/sprite_list.h"

extern void GXS_LoadOAM(void *dst, int off, u32 len);
extern void GX_LoadOAM(void *dst, int src, u32 size);

void SpriteList_Init(int engine) {
    SpriteQueue *queue;

    switch (engine) {
    case ENGINE_MAIN:
        queue = data_02103c8c[0];
        break;
    case ENGINE_SUB:
        queue = data_02103c8c[1];
        break;
    default:
        queue = 0;
        break;
    }
    MIi_CpuClear16(0, queue, sizeof(*queue));
    SpriteList_Clear(engine);
    queue->engine = engine;
    switch (engine) {
    case ENGINE_MAIN:
        queue->send = GX_LoadOAM;
        break;
    case ENGINE_SUB:
        queue->send = GXS_LoadOAM;
        break;
    }
}
