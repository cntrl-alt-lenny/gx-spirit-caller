typedef struct { int active; char pad[0x168]; } Entry;
typedef struct { Entry *entries; int count; } State;
extern State data_0219a8ec;
extern int func_020245e8(void *p);
extern void Task_InvokeLocked(void *p);
int func_020244e8(void)
{
    /* The pool contains both the literal address and the symbol for this state. */
    State *initial = (State *)0x0219a8ec;
    State *state = &data_0219a8ec;
    int count = initial->count;
    int i = 0;

    if (count > 0) {
        do {
            Entry *entries = state->entries;
            if (entries[i].active != 0)
                func_020245e8(&entries[i]);
            i++;
        } while (i < state->count);
    }
    if (state->entries != 0) {
        Task_InvokeLocked(state->entries);
        state->entries = 0;
    }
    return 1;
}
