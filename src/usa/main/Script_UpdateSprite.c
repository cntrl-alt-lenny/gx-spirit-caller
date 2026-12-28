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
    unsigned char flag : 1, rest : 7;
} State;

typedef struct {
    void *name;
    unsigned char mode;
    char pad[3];
    int x, y;
    int pos[3];
    u32 flags;
} Arg;

typedef struct {
    int f0, f4, f8, fc;
    unsigned char kind;
    char pad[3];
    int x, y;
    int pos[3];
    u32 flags;
} Input;

typedef struct Obj {
    ScriptObjectState command;
    void *name;
    int f6c;
    int x, y, z, xx, yy, zz;
    Arg *arg;
    short h8c;
    char pad8e[2];
    int f90;
    Input *input;
    char pad98[0xd4];
    Vec pos;
    State state;
    void *p188;
    short screen, h18e, h190;
    char pad192[8];
    u16 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, rest : 9;
} Obj;

/* As in game/script_objects.h. */
typedef struct ScriptLoadCancel {
    int match;
    void *owner;
    int parts;
} ScriptLoadCancel;

extern void Task_InvokeLocked(void *block);
extern void *Task_PostLocked(int size, int alignment, int group);
struct ScriptObjectState;
extern int ScriptObject_RunCommand(struct ScriptObjectState *object);
extern void *Script_GetSharedHandle(int index);
extern int ScriptObject_ReadOperand(struct ScriptObjectState *object, int mode, int operand);
struct ScriptSprite;
struct ScriptObjectState;
struct ScriptMotion;
struct ScriptVec;
extern int Script_RunMotionCommand(struct ScriptObjectState *object, struct ScriptMotion *motion,
    struct ScriptVec *value);
extern int Script_UpdateMotion(struct ScriptObjectState *object, struct ScriptMotion *motion,
    struct ScriptVec *value);
extern int LoadQueue_CancelParts(ScriptLoadCancel *cancel);
/* game/script_objects.h: the same sprite, its head, its motion and its position. */
extern int Script_ResetSprite(Obj *, Arg *);
extern int Script_UnloadSprite(struct ScriptSprite *sprite);
extern int Script_QueueSpriteLoad(Obj *object);
extern int Script_LoadAnimatedSprite(Obj *, Input *in, int idx);
extern int Script_UnloadAnimatedSprite(struct ScriptSprite *sprite);
extern int Script_TickCellAnimations(Obj *);
extern int Script_SetCellPlayback(Obj *object, int, int, int index, int);
extern int Script_SetAnimationMask(Obj *object, int index, int on);
extern int Script_UploadSpritePalette(struct ScriptSprite *sprite, void *, int, int);
extern int Script_SetSpritePaletteTransition(Obj *, int start, int count);

int Script_UpdateSprite(Obj *o) {
    long long offset;
    int stop = 0;
    u32 *start = o->command.pc;
    while (!stop && !ScriptObject_RunCommand(&o->command)) {
        Vec *pos = &o->pos;
        u32 w;
        u32 *s = o->command.pc;

        w = *s;
        switch (w >> 24) {
            case 0x80: {
                Arg *a = (Arg *)o->command.pc[1] + ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)w);

                Script_ResetSprite(o, a);
                o->arg = a;
                o->command.pc += 2;
                break;
            }
            case 0x81: {
                int i = ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)w);
                int x = o->command.pc[2], y = o->command.pc[3];
                Arg *a = (Arg *)o->command.pc[1] + i;
                Arg copy = *a;

                if (x != 0x80000000) {
                    copy.x += x;
                }
                if (y != 0x80000000) {
                    copy.y += y;
                }
                Script_ResetSprite(o, &copy);
                o->arg = a;
                o->command.pc += 4;
                break;
            }
            case 0x82: {
                int i = ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)w);
                Input *a = (Input *)o->command.pc[1] + i;

                Script_LoadAnimatedSprite(o, a, -1);
                o->input = a;
                o->command.pc += 2;
                break;
            }
            case 0x83: {
                int i = ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)w);
                int x = o->command.pc[2], y = o->command.pc[3];
                Input *a = (Input *)o->command.pc[1] + i;
                Input copy = *a;

                if (x != 0x80000000) {
                    copy.x += x;
                }
                if (y != 0x80000000) {
                    copy.y += y;
                }
                Script_LoadAnimatedSprite(o, &copy, -1);
                o->input = a;
                o->command.pc += 4;
                break;
            }
            case 0x84: {
                int i = ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)w);
                Input *a = (Input *)o->command.pc[1] + i;

                Script_LoadAnimatedSprite(o, a, (short)o->command.pc[2]);
                o->input = a;
                o->command.pc += 3;
                break;
            }
            case 0x85: {
                int x = s[1], y = s[2];

                if (o->b2) {
                    if (x != 0x80000000) {
                        o->x = o->arg->x + x;
                    }
                    if (y != 0x80000000) {
                        o->y = o->arg->y + y;
                    }
                } else {
                    if (x != 0x80000000) {
                        o->xx = o->input->x + x;
                    }
                    if (y != 0x80000000) {
                        o->yy = o->input->y + y;
                    }
                }
                o->command.pc += 3;
                break;
            }
            case 0x86: {
                if (o->b6) {
                    ScriptLoadCancel q;

                    q.match = 0;
                    q.owner = o;
                    q.parts = 0;
                    LoadQueue_CancelParts(&q);
                }
                if (o->b2) {
                    Script_UnloadSprite((struct ScriptSprite *)o);
                } else {
                    Script_UnloadAnimatedSprite((struct ScriptSprite *)o);
                }
                o->command.pc++;
                break;
            }
        case 0x87:
            o->screen = ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)w);
            o->command.pc++;
            break;
        case 0x88:
            o->b1 = (u16)ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)w);
            o->command.pc++;
            break;
        case 0x89:
            pos->x = (short)ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)s[1]) << 4;
            pos->y = (short)ScriptObject_ReadOperand(&o->command, (o->command.pc[0] >> 16) & 255,
                (u16)(o->command.pc[1] >> 16)) << 4;
            o->state.v = *pos;
            o->command.pc += 3;
            break;
        case 0x8a:
            if (Script_RunMotionCommand((struct ScriptObjectState *)o,
                (struct ScriptMotion *)&o->state, (struct ScriptVec *)pos)) {
                stop = 1;
            }
            break;
            case 0x8b: {
                int a = ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)s[1]);
                int b = ScriptObject_ReadOperand(&o->command, (o->command.pc[0] >> 16) & 255,
                    (u16)(o->command.pc[1] >> 16));
                o->h18e = a;
                o->h190 = b;
                o->command.pc += 2;
                break;
            }
        case 0x8c:
            o->b3 = (u16)ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)w);
            o->command.pc++;
            break;
        case 0x8d:
            o->b5 = (u16)ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)w);
            o->command.pc++;
            break;
            case 0x8e: {
                int a = (short)ScriptObject_ReadOperand(&o->command, (w >> 20) & 15, (u16)s[2]);
                int b = ScriptObject_ReadOperand(&o->command, (o->command.pc[0] >> 16) & 15, (u16)(o->command.pc[2] >>
                    16));
                Script_SetCellPlayback(o, (u16)o->command.pc[1], (u16)(o->command.pc[1] >> 16), a, b);
                o->command.pc += 3;
                break;
            }
            case 0x8f: {
                int a = (short)ScriptObject_ReadOperand(&o->command, (w >> 20) & 15, (u16)w);
                int b = ScriptObject_ReadOperand(&o->command, (o->command.pc[0] >> 16) & 15, (u16)o->command.pc[1]);

                Script_SetAnimationMask(o, a, b);
                o->command.pc += 2;
                break;
            }
        case 0x90:
            o->h8c = ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)w);
            o->command.pc++;
            break;
        case 0x4e:
            switch ((w >> 16) & 15) {
            case 0:
                o->name = (void *)s[1];
                o->command.pc += 2;
                break;
                case 1: {
                    int i = ScriptObject_ReadOperand(&o->command, (w >> 20) & 15, (u16)w);

                    o->name = ((void **)o->command.pc[1])[i];
                    o->command.pc += 2;
                    break;
                }
            case 2:
                o->name = Script_GetSharedHandle(ScriptObject_ReadOperand(&o->command, (w >> 20) & 15, (u16)w));
                o->command.pc++;
                break;
            }
            Script_QueueSpriteLoad(o);
            break;
        case 0x6b:
            o->command.pc = s + 4;
            break;
        case 0x6c:
            if (o->b6) {
                stop = 1;
            } else {
                int y = o->b2 ? o->y : o->yy;

                offset = s[1];
                int size = s[2] * 2;
                int a = ScriptObject_ReadOperand(&o->command, (w >> 16) & 255, (u16)s[3]);
                int b = ScriptObject_ReadOperand(&o->command, (o->command.pc[0] >> 16) & 255,
                    (u16)(o->command.pc[3] >> 16));
                int c = ScriptObject_ReadOperand(&o->command, (o->command.pc[0] >> 16) & 255, (u16)o->command.pc[4]);
                void *p = Task_PostLocked(size, 4, 0);

                MIi_CpuClear16((u16)(a | (b << 5) | (c << 10)), p, size);
                Script_UploadSpritePalette((struct ScriptSprite *)o, p, y + (int)offset, size);
                Task_InvokeLocked(p);
                o->command.pc += 5;
            }
            break;
            case 0x6d: {
                int a = ScriptObject_ReadOperand(&o->command, (w >> 20) & 15, (u16)s[1]);
                int b = (short)ScriptObject_ReadOperand(&o->command, (o->command.pc[0] >> 16) & 15,
                    (u16)(o->command.pc[1] >> 16));
                Script_SetSpritePaletteTransition(o, a, b);
                o->command.pc += 2;
                break;
            }
        case 0x6e:
            if (o->b6) {
                stop = 1;
            } else {
                o->command.pc = s + 1;
            }
            break;
        }
        if (o->command.pc != start) {
            o->command.timer = 0;
        }
    }
    if (o->b0 && !o->b2) {
        Script_TickCellAnimations(o);
    }
    if (o->b0 && o->state.flag) {
        Script_UpdateMotion((struct ScriptObjectState *)o, (struct ScriptMotion *)&o->state,
            (struct ScriptVec *)&o->pos);
    }
    o->command.timer++;
    return 1;
}
