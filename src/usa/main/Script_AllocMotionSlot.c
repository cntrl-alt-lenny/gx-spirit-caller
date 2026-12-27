typedef struct {
    int f0;
    char pad[0xc];
} Slot;

typedef struct {
    char pad0[0x48];
    Slot slots[256];
} Pool;

extern Pool gScriptShared;

int Script_AllocMotionSlot(int val) {
    Pool *pool = &gScriptShared;
    int i = 1;
    while (i < 0x100) {
        if (pool->slots[i].f0 < 0) {
            break;
        }
        i++;
    }
    if (i >= 0x100) {
        return -1;
    }
    pool->slots[i].f0 = val;
    return i;
}
