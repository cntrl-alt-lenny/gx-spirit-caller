#include "../game/script_state.h"
#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    Vec v;
    short id;
    signed char mode;
    unsigned char flag : 1, flags : 7;
} State;

typedef struct {
    int a, b, x, y, e, f, g, h;
} Record;

/* As in game/script_objects.h. */
typedef struct ScriptLoadCancel {
    int match;
    void *owner;
    int parts;
} ScriptLoadCancel;

typedef struct Obj {
    ScriptObjectState command;
    void *resource;
    char pad6c[4];
    int x, y;
    char pad78[0x10];
    Record *record;
    char pad8c[0x28];
    Vec pos;
    State state;
    char padd0[4];
    short d4, d6;
    char padd8[6];
    u16 active : 1, visible : 1, b2 : 1, b3 : 1, busy : 1;
} Obj;

/* game/script_objects.h: the same background, its head, its motion and its position. */
struct ScriptBackground;
struct ScriptObjectState;
struct ScriptMotion;
struct ScriptVec;
extern int ScriptObject_RunCommand(struct ScriptObjectState *object);
extern void *Script_GetSharedHandle(int index);
extern int ScriptObject_ReadOperand(struct ScriptObjectState *object, int mode, int operand);
extern int Script_RunMotionCommand(struct ScriptObjectState *object, struct ScriptMotion *motion,
    struct ScriptVec *value);
extern int Script_UpdateMotion(struct ScriptObjectState *object, struct ScriptMotion *motion,
    struct ScriptVec *value);
extern int LoadQueue_CancelParts(ScriptLoadCancel *cancel);
extern int Script_ResetBackground(Obj *object, Record *);
extern int Script_UnloadBackground(struct ScriptBackground *background);
extern int Script_QueueBackgroundLoad(Obj *object);
extern int Script_UpdateBackgroundPlanes(Obj *);
extern int Script_SetBackgroundPriority(Obj *);
extern int Script_UploadBackgroundPalette(Obj *object, void *colours, int offset, int size);
extern int Script_SetBackgroundPaletteTransition(Obj *o, int value, int duration);
extern void *Task_PostLocked(int size, int alignment, int group);
extern void Task_InvokeLocked(void *block);

int Script_UpdateBackground(Obj *o) {
    int offset, y;
    u32 *initial;
    Record *saved;
    State *state;
    int stop;

    initial = o->command.pc;
    stop = 0;
    while (!stop && !ScriptObject_RunCommand(&o->command)) {
        state = &o->state;
        Vec *pos = &o->pos;
        u32 cmd = *o->command.pc;
        int idx;

        switch (cmd >> 24) {
            case 0x70: {
                Record *r;

                idx = ScriptObject_ReadOperand(&o->command, (cmd >> 16) & 255, (u16)cmd);
                r = (Record *)o->command.pc[1] + idx;
                Script_ResetBackground(o, r);
                o->record = r;
                o->command.pc += 2;
                break;
            }
            case 0x71: {
                Record copy;
                int x, y;

                idx = ScriptObject_ReadOperand(&o->command, (cmd >> 16) & 255, (u16)cmd);
                x = o->command.pc[2];
                y = o->command.pc[3];
                saved = (Record *)o->command.pc[1] + idx;
                copy = *saved;
                if (x != (int)0x80000000) {
                    copy.x += x;
                }
                if (y != (int)0x80000000) {
                    copy.y += y;
                }
                Script_ResetBackground(o, &copy);
                o->record = saved;
                o->command.pc += 4;
                break;
            }
            case 0x72: {
                int x = o->command.pc[1], y = o->command.pc[2];

                if (x != (int)0x80000000) {
                    o->x = o->record->x + x;
                }
                if (y != (int)0x80000000) {
                    o->y = o->record->y + y;
                }
                o->command.pc += 3;
                break;
            }
        case 0x73:
            if (o->busy) {
                ScriptLoadCancel q;

                q.match = 0;
                q.owner = o;
                q.parts = 0;
                LoadQueue_CancelParts(&q);
            }
            Script_UnloadBackground((struct ScriptBackground *)o);
            o->command.pc++;
            break;
        case 0x74:
            o->d4 = ScriptObject_ReadOperand(&o->command, (cmd >> 16) & 255, (u16)cmd);
            o->command.pc++;
            break;
        case 0x75:
            o->visible = (u16)ScriptObject_ReadOperand(&o->command, (cmd >> 16) & 255, (u16)cmd);
            Script_UpdateBackgroundPlanes(o);
            o->command.pc++;
            break;
        case 0x76:
            pos->x = (short)ScriptObject_ReadOperand(&o->command, (cmd >> 16) & 255, (u16)o->command.pc[1]) << 4;
            pos->y = (short)ScriptObject_ReadOperand(&o->command, (o->command.pc[0] >> 16) & 255,
                (u16)(o->command.pc[1] >> 16)) << 4;
            state->v = *pos;
            o->command.pc += 3;
            break;
        case 0x77:
            if (Script_RunMotionCommand((struct ScriptObjectState *)o,
                (struct ScriptMotion *)state, (struct ScriptVec *)pos)) {
                stop = 1;
            }
            break;
        case 0x78:
            o->d6 = ScriptObject_ReadOperand(&o->command, (cmd >> 16) & 255, (u16)cmd);
            Script_SetBackgroundPriority(o);
            o->command.pc++;
            break;
        case 0x4e:
            switch ((cmd >> 16) & 15) {
            case 0:
                o->resource = (void *)o->command.pc[1];
                o->command.pc += 2;
                break;
            case 1:
                idx = ScriptObject_ReadOperand(&o->command, (cmd >> 20) & 15, (u16)cmd);
                o->resource = ((void **)o->command.pc[1])[idx];
                o->command.pc += 2;
                break;
            case 2:
                idx = ScriptObject_ReadOperand(&o->command, (cmd >> 20) & 15, (u16)cmd);
                o->resource = Script_GetSharedHandle(idx);
                o->command.pc++;
                break;
            }
            Script_QueueBackgroundLoad(o);
            break;
        case 0x6b:
            o->command.pc += 4;
            break;
        case 0x6c:
            if (o->busy) {
                stop = 1;
            } else {
                int a, b, c;
                void *buf;

                y = o->y;
                offset = o->command.pc[1];
                int size = *(int *)&o->command.pc[2];

                a = ScriptObject_ReadOperand(&o->command, (cmd >> 16) & 255, (u16)o->command.pc[3]);
                b = ScriptObject_ReadOperand(&o->command, (o->command.pc[0] >> 16) & 255, (u16)(o->command.pc[3] >>
                    16));
                c = ScriptObject_ReadOperand(&o->command, (o->command.pc[0] >> 16) & 255, (u16)o->command.pc[4]);
                buf = Task_PostLocked(size, 4, 0);
                MIi_CpuClear16((u16)(a | b << 5 | c << 10), buf, size);
                Script_UploadBackgroundPalette(o, buf, y + offset, size);
                Task_InvokeLocked(buf);
                o->command.pc += 5;
            }
            break;
            case 0x6d: {
                int a = ScriptObject_ReadOperand(&o->command, (cmd >> 20) & 15, (u16)o->command.pc[1]);

                idx = ScriptObject_ReadOperand(&o->command, (o->command.pc[0] >> 16) & 15, (u16)(o->command.pc[1] >>
                    16));
                Script_SetBackgroundPaletteTransition(o, a, (short)idx);
                o->command.pc += 2;
                break;
            }
        case 0x6e:
            if (o->busy) {
                stop = 1;
            } else {
                o->command.pc++;
            }
            break;
        }
        if (o->command.pc != initial) {
            o->command.timer = 0;
        }
    }
    if (o->active && o->state.flag) {
        Script_UpdateMotion((struct ScriptObjectState *)o, (struct ScriptMotion *)&o->state,
            (struct ScriptVec *)&o->pos);
    }
    o->command.timer++;
    return 1;
}
