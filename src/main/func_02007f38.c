typedef struct {
    char pad[0xa74];
    unsigned int flags;
} State;
extern State gSaveState;
void func_02007f38(void) {
    gSaveState.flags = 0;
    gSaveState.flags |= 0x21;
    gSaveState.flags |= 0x8400;
    gSaveState.flags |= 0x52000000;
}

