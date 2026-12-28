typedef struct {
    int id;
    struct ScriptMotionCommand *command;
    int tail[2];
} Item;

typedef struct {
    char pad0[0x48];
    Item items[256];
} Block;

extern Block gScriptShared;

struct ScriptMotionCommand **Script_GetMotionData(int index, int *id) {
    Block *block = &gScriptShared;

    if (gScriptShared.items[index].id < 0) {
        return 0;
    }
    if (id != 0) {
        *id = block->items[index].id;
    }
    return &block->items[index].command;
}
