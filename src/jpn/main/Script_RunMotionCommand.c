typedef struct { int x, y, z; } Vec;
typedef struct { Vec v; short id; signed char mode; unsigned char flag : 1; unsigned char flags : 7; } State;
typedef struct { unsigned int a, b, c; } Entry;
extern unsigned int Script_GetFrame(void);
extern int ScriptObject_ReadOperand(void *object, int mode, int operand);
extern int Script_AllocMotionSlot(int val);
extern int Script_FreeMotionSlot(int index);
extern int Script_WriteMotionData(int idx, int *src, int n);
extern void *Script_GetMotionData(int index, int *id);
extern int (*data_020c67b4[])(int, int, State *, Vec *, Vec *);
int Script_RunMotionCommand(Entry **script, State *state, Vec *out) {
    int active = 0;
    int duration;
    int now;
    Vec target;
    Vec result;
    int start;
    now = (int)Script_GetFrame();
    target.x = (short)ScriptObject_ReadOperand(script, ((*script)->a >> 20) & 15, (unsigned short)(*script)->b) << 4;
    target.y = (short)ScriptObject_ReadOperand(script, ((*script)->a >> 20) & 15, (unsigned short)((*script)->b >> 16)) << 4;
    target.z = (short)ScriptObject_ReadOperand(script, ((*script)->a >> 20) & 15, (unsigned short)(*script)->c) << 4;
    duration = (short)(*script)->a;
    if (duration == 0) {
        if (state->flag) {
            Script_FreeMotionSlot(state->id);
            state->id = -1;
            state->flag = 0;
        }
        if (state->mode == 1) { target.x = 0; target.y = 0; target.z = 0; }
        state->v = target;
        *out = target;
        (*script)++;
        return 0;
    }
    switch (((*script)->a >> 16) & 15) {
    case 2:
        if (state->flag) {
            Script_FreeMotionSlot(state->id);
            state->id = -1;
            state->flag = 0;
        }
        (*script)++;
        break;
    case 0:
        if (state->flag) { active = 1; }
        else {
            if (state->id < 0) state->id = Script_AllocMotionSlot(now);
            Script_GetMotionData(state->id, &start);
            if (now - start >= duration) {
                if (state->mode == 1) { target.x = 0; target.y = 0; target.z = 0; }
                state->v = target;
                *out = target;
                Script_FreeMotionSlot(state->id);
                state->id = -1;
                state->flag = 0;
                (*script)++;
            } else {
                data_020c67b4[state->mode](now - start, duration, state, &target, &result);
                *out = result;
                active = 1;
            }
        }
        break;
    case 1:
        if (state->flag) { active = 1; }
        else {
            state->id = Script_AllocMotionSlot((int)Script_GetFrame());
            Script_WriteMotionData(state->id, (int *)script, 1);
            state->flag = 1;
            (*script)++;
        }
        break;
    }
    return active;
}
