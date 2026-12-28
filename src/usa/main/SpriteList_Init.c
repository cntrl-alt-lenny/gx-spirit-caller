#include "../game/sprite_list.h"

extern void GXS_LoadOAM(const void *src, unsigned int offset, u32 size);
extern void GX_LoadOAM(const void *src, unsigned int offset, u32 size);

void SpriteList_Init(int engine) {
    SpriteQueue *queue;

    switch (engine) {
    case ENGINE_MAIN:
        queue = gSpriteQueues[0];
        break;
    case ENGINE_SUB:
        queue = gSpriteQueues[1];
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
