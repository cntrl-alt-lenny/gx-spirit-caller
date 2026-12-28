#ifndef GAME_SCRIPT_MODEL_POOL_H_
#define GAME_SCRIPT_MODEL_POOL_H_

struct ScriptModel;
typedef struct {
    struct ScriptModel *models;
    int count;
} ScriptModelPool;

/* Some readers index the linked ranges and counter beyond this header. */
extern ScriptModelPool gScriptModelPool[];

#endif
