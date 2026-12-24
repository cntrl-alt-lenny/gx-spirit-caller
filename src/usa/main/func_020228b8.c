typedef struct { int x, y, z; } Vec;
typedef struct { Vec v; short id; signed char mode; unsigned char flags; } State;
typedef struct { unsigned int a, b, c; } Entry;
extern void *Script_GetFrame(void);
extern int ScriptObject_ReadOperand(void *base, int mode, int val);
extern int func_0202252c(int arg0);
extern void *func_020225b4(int a0, int *a1);
extern int (*data_020c67b4[])(int, int, State *, Vec *, Vec *);
int func_020228b8(char *base, State *state, Vec *out) {
    int now;
    int start;
    Vec target;
    Vec result;
    Entry **slot;
    int duration;
    Entry *entry;
    now = (int)Script_GetFrame();
    slot = func_020225b4(state->id, &start);
    if (slot == 0) return 0;
    entry = *slot;
    duration = (short)entry->a;
    target.x = (short)ScriptObject_ReadOperand(base, ((entry->a >> 20) & 15), (unsigned short)entry->b) << 4;
    target.y = (short)ScriptObject_ReadOperand(base, ((entry->a >> 20) & 15), (unsigned short)(entry->b >> 16)) << 4;
    target.z = (short)ScriptObject_ReadOperand(base, ((entry->a >> 20) & 15), (unsigned short)entry->c) << 4;
    if (duration >= 0) {
        if (now - start >= duration) {
            if (state->mode == 1) {
                target.x = 0;
                target.y = 0;
                target.z = 0;
            }
            state->v = target;
            *out = target;
            func_0202252c(state->id);
            state->id = -1;
            state->flags &= ~1;
        } else {
            data_020c67b4[state->mode](now - start, duration, state, &target, &result);
            *out = result;
        }
    }
    return 1;
}


