/* The pool header is defined here: the code needs two references to its address. */
#include <nitro/mi.h>

#include "../game/script_objects.h"

extern void *Task_PostLocked(int size, int alignment, int group);
extern void Task_InvokeLocked(void *block);

typedef struct {
    int count[3];
} RangeCounts;

extern RangeCounts gScriptModelRangeCounts;       /* polygon IDs in each range, to start with */
extern ModelTexture gScriptModelTexture;      /* the texture of ScriptModelState */
ScriptModelPool gScriptModelPool = { 0 };

int Script_InitModelPool(int count) {
    RangeCounts counts;
    ScriptModelPool *pool = &gScriptModelPool;
    ModelTexture *texture;

    counts = gScriptModelRangeCounts;
    texture = &gScriptModelTexture;
    /* Beyond the pool itself this clears the texture at gScriptModelTexture and the ranges and the counter
     * at gScriptModelRanges, which lie behind it in memory. */
    Fill32(0, pool, sizeof(ScriptModelState));
    pool->count = count;
    if (pool->models == 0) {
        int size = pool->count * sizeof(ScriptModel);

        pool->models = Task_PostLocked(size, 4, 0);
        Fill32(0, pool->models, size);
    }
    texture->format = 5;
    texture->width = 128;
    texture->height = 128;
    texture->opaque = 0;
    Script_SetModelRanges(counts.count);
    return 1;
}

int Script_FreeModelPool(void) {
    ScriptModelPool *pool = &gScriptModelPool;
    int i;

    for (i = 0; i < pool->count; i++) {
        if (pool->models[i].state.pc != 0) {
            Script_ReleaseModel(&pool->models[i]);
        }
    }
    if (pool->models != 0) {
        Task_InvokeLocked(pool->models);
        pool->models = 0;
    }
    return 1;
}

int Script_ResetModelDrawCounter(void) {
    ((ScriptModelState *)&gScriptModelPool)->drawCounter = 0;
    return 1;
}

/* A free model of the pool, for a script that starts at commands; null if all are taken. */
ScriptModel *Script_CreateModel(const void *commands) {
    ScriptModelPool *pool = &gScriptModelPool;
    ScriptModel *model;
    int i;

    for (i = 0; i < pool->count; i++) {
        if (pool->models[i].state.pc == 0) {
            break;
        }
    }
    if (i >= pool->count) {
        return 0;
    }
    model = &pool->models[i];
    Fill32(0, model, sizeof(ScriptModel));
    model->state.pc = (u32 *)commands;
    return model;
}
