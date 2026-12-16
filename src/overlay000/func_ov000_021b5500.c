extern void Fill32(unsigned value, void *dest, unsigned size);
extern void Task_InvokeLocked(void *p);
extern int Task_PostLocked(void *arg0, int arg1, int arg2);

typedef struct {
    union { int handle; void *ptr; } buffer;
    int used;
    int capacity;
} Entry;

typedef struct {
    char pad[0x38];
    union { int handle; Entry *ptr; } entries;
    unsigned count : 16;
    unsigned capacity : 16;
    int unk40;
} State;

void func_ov000_021b5500(State *state) {
    Entry *entry;
    int i;

    Fill32(0, state, sizeof(*state));
    state->entries.handle = Task_PostLocked((void *)0x1800, 4, 0);
    Fill32(0, state->entries.ptr, 0x1800);
    for (i = 0; i < 0x200; i++) {
        entry = &state->entries.ptr[i];
        if (entry->buffer.ptr) {
            Task_InvokeLocked(entry->buffer.ptr);
            entry->buffer.ptr = 0;
        }
        entry->buffer.handle = Task_PostLocked((void *)0x10, 4, 0);
        entry->capacity = 8;
        entry->used = 0;
        if (entry->buffer.ptr) {
            Fill32(0, entry->buffer.ptr, entry->capacity * 2);
            entry->used = 0;
        }
    }
    state->capacity = 32;
    state->count = 0x200;
}
