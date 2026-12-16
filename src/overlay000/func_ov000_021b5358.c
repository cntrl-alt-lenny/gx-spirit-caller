extern void Task_InvokeLocked(void *p);

typedef struct {
    void *task0;
    char pad04[8];
    void *taskC;
    char pad10[0x1c];
    unsigned int flags;
} TaskState;

void func_ov000_021b5358(TaskState *state) {
    if (state->task0 != 0) {
        Task_InvokeLocked(state->task0);
        state->task0 = 0;
    }
    if (state->taskC != 0) {
        Task_InvokeLocked(state->taskC);
        state->taskC = 0;
    }
    state->flags &= ~1u;
}
