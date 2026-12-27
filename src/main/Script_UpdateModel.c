/* Run model commands until the script waits or ends. The program counter counts words. */
struct Obj0200c65c;
struct Obj0200c6ac;
struct Obj0200c6fc;
struct Obj0200c74c;
struct Obj02026ed8;
struct Obj02026f28;

typedef unsigned int u32;
typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    Vec v;
    short id;
    signed char mode;
    unsigned char flag : 1;
    unsigned char rest : 7;
} State;

typedef struct {
    u32 a, b, c;
} Entry;

typedef struct {
    int w[11];
} Config;

typedef struct {
    unsigned short b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1, b8 : 1, b9 : 1,
        b10 : 1, rest : 5;
} Flags;

typedef struct {
    unsigned int b0 : 1, b1 : 1, rest : 30;
} Busy;

typedef struct {
    char pad[0x60];
    Busy busy;
} Target;

typedef struct Obj {
    u32 *pc;
    int timer;
    char pad8[0x64];
    int w6c, w70;
    void *w74;
    char pad78[0x2c];
    Target *target;
    int a8;
    Vec pos, rot, scale, v3, v4, v5;
    State s0, s1, s2, s3, s4, s5;
    int w154, w158, w15c;
    unsigned short h160, h162, h164, h166, h168;
    Flags flags;
} Obj;

typedef struct {
    int type, id, mode;
} Query;

typedef struct {
    int w[8];
} Rec_0200bff4;

typedef struct Table_0200c23c Table_0200c23c;
typedef struct state_0200c558_t state_0200c558_t;
typedef struct Obj_0200c79c Obj_0200c79c;
typedef struct state_0200c824_t state_0200c824_t;
typedef struct {
    int resource;
    int pad;
    const char *name80;
    int padc;
    const char *name88;
} Info;

extern int ScriptObject_ReadOperand(void *object, int mode, int operand);
extern int ScriptObject_RunCommand(Obj *object);
extern void *Script_GetSharedHandle(int index);
extern int Script_RunMotionCommand(Entry **script, State *state, Vec *out);
extern int Script_UpdateMotion(char *base, State *state, Vec *out);
extern int LoadQueue_CancelParts(Query *);

typedef Obj Obj02025880;
typedef Obj Main;
typedef Obj MainObj;
extern int func_02025880(Obj02025880 *object);
extern int Script_ResetModel(Obj *, Config *);
extern int Script_FreeModelMotions(Obj *);
extern int Script_QueueModelLoad(Obj *object);
extern int Script_LoadModel(Obj *, Config *in, int id, int parent);
extern int Script_FreeModelResources(Main *);
extern int Script_SetAnimationModes(MainObj *, int mode, unsigned int flag, unsigned int val);
extern int Script_LoadModelAnimation(Main *, int idx, unsigned int flags, Info *info);
extern int Script_UnloadModelAnimation(Obj *object, int index, unsigned int flags);
extern int Script_SetModelLightMask(struct Obj *obj, int idx, int value);
extern int Script_SetModelTextureSkipMask(struct Obj02026ed8 *obj, int idx, int value);
extern int Script_SetModelPaletteSkipMask(struct Obj02026f28 *obj, int idx, int value);
extern int Script_SetModelRanges(int *);
extern int Object3d_SetTextureOverride(char *, int key, int val, Rec_0200bff4 *src);
extern int Object3d_RequestTextureMove(void *object, int index, unsigned int address, int mode);
extern int Object3d_SetPaletteOverride(Table_0200c23c *table, int key, int value);
extern int Object3d_RequestPaletteMove(void *object, int index, unsigned int address, int mode);
extern int Object3d_AdjustPaletteBrightness(Target *, int index, int amount);
extern int Object3d_DiscardPaletteBackup(state_0200c558_t *);
extern int Object3d_SetNodeVisibilityMask(struct Obj0200c65c *obj, int bit, int enabled);
extern int Object3d_SetMaterialEnableMask(struct Obj0200c6ac *obj, int bit, int enabled);
extern int Object3d_SetAlphaScaleMask(struct Obj0200c6fc *obj, int bit, int enabled);
extern int Object3d_SetZeroAlphaMask(struct Obj0200c74c *obj, int bit, int enabled);
extern int Object3d_SetMaterialLights(Obj_0200c79c *object, int index, unsigned int flags);
extern int Object3d_SetTextureMatrixOverride(state_0200c824_t *object, int index, int value);

typedef struct {
    int pad[2];
    struct {
        unsigned char id, pad1[3];
        unsigned short x, y;
        int pad8[5];
        int enabled;
    } rec;
} Settings;

extern Settings data_0219a8ec;
extern int data_020c68cc[];
#define EVAL(w) ScriptObject_ReadOperand(object,((w)>>16)&255,(unsigned short)(w))
#define FIRST(w) ScriptObject_ReadOperand(object,((w)>>20)&15,(unsigned short)(w))
#define SECOND() ScriptObject_ReadOperand(object,(*object->pc>>16)&15,(unsigned short)object->pc[1])

int Script_UpdateModel(Obj *object) {
    Settings *settings = &data_0219a8ec;
    int stop = 0;
    u32 *start = object->pc;
    u32 word;

    while (!stop && !ScriptObject_RunCommand(object)) {
        word = *object->pc;
        switch (word >> 24) {
            case 0x40: {
                int n = EVAL(word);

                Script_ResetModel(object, &((Config *)object->pc[1])[n]);
                object->pc += 2;
                break;
            }
            case 0x41: {
                int n = EVAL(word);
                int y = object->pc[3], x = object->pc[2];
                Config c = ((Config *)object->pc[1])[n];

                if (x != (int)0x80000000) {
                    c.w[5] += x;
                }
                if (y != (int)0x80000000) {
                    c.w[6] += y;
                }
                Script_ResetModel(object, &c);
                object->pc += 4;
                break;
            }
            case 0x42: {
                int n = EVAL(word);
                Config *c = (Config *)object->pc[1];

                Script_LoadModel(object, &c[n], -1, -1);
                object->pc += 2;
                break;
            }
            case 0x43: {
                int n = EVAL(word);
                Config *c = (Config *)object->pc[1];
                u32 v = object->pc[2];

                Script_LoadModel(object, &c[n], (short)v, (short)(v >> 16));
                object->pc += 3;
                break;
            }
        case 0x44:
            if (object->flags.b2) {
                if (object->flags.b10) {
                    Query q;

                    q.type = 0;
                    q.id = (int)object;
                    q.mode = 3;
                    LoadQueue_CancelParts(&q);
                }
                Script_FreeModelMotions(object);
                object->pc++;
            } else {
                if (object->target && object->target->busy.b1) {
                    stop = 1;
                } else {
                    Script_FreeModelResources(object);
                    object->pc++;
                }
            }
            break;
        case 0x45:
            object->flags.b1 = (unsigned short)EVAL(word);
            object->pc++;
            break;
            case 0x46: {
                Vec *pos = &object->pos;

                pos->x = (short)ScriptObject_ReadOperand(object, (word >> 16) & 255,
                    (unsigned short)object->pc[1]) << 4;
                pos->y = (short)ScriptObject_ReadOperand(object, (*object->pc >> 16) & 255,
                    (unsigned short)(object->pc[1] >> 16)) << 4;
                pos->z = (short)ScriptObject_ReadOperand(object, (*object->pc >> 16) & 255,
                    (unsigned short)object->pc[2]) << 4;
                object->s0.v = *pos;
                object->pc += 3;
                break;
            }
        case 0x47:
            if (Script_RunMotionCommand((Entry **)object, &object->s0, &object->pos)) {
                stop = 1;
            }
            break;
        case 0x48:
            if (Script_RunMotionCommand((Entry **)object, &object->s1, &object->rot)) {
                stop = 1;
            }
            break;
        case 0x49:
            if (Script_RunMotionCommand((Entry **)object, &object->s2, &object->scale)) {
                stop = 1;
            }
            break;
        case 0x4a:
            if (Script_RunMotionCommand((Entry **)object, &object->s3, &object->v3)) {
                stop = 1;
            }
            break;
        case 0x4b:
            object->s4.mode = 1;
            if (Script_RunMotionCommand((Entry **)object, &object->s4, &object->v4)) {
                stop = 1;
            }
            break;
        case 0x4c:
            if (Script_RunMotionCommand((Entry **)object, &object->s5, &object->v5)) {
                stop = 1;
            }
            break;
            case 0x4d: {
                int n = (short)FIRST(word);

                if (!object->flags.b2) {
                    if (n >= 0) {
                        int v = (short)SECOND();

                        Object3d_AdjustPaletteBrightness(object->target, n, v);
                    } else {
                        Object3d_DiscardPaletteBackup((state_0200c558_t *)object->target);
                    }
                }
                object->pc += 2;
                break;
            }
        case 0x4e:
            switch ((word >> 16) & 15) {
            case 0:
                object->w74 = (void *)object->pc[1];
                object->pc += 2;
                break;
                case 1: {
                    int n = FIRST(word);

                    object->w74 = ((void **)object->pc[1])[n];
                    object->pc += 2;
                    break;
                }
            case 2:
                object->w74 = Script_GetSharedHandle(FIRST(word));
                object->pc++;
                break;
            }
            Script_QueueModelLoad(object);
            break;
            case 0x4f: {
                int n = EVAL(word);

                object->w6c = ((Config *)object->pc[1])[n].w[1];
                object->pc += 2;
                break;
            }
            case 0x50: {
                int n = EVAL(word);

                object->w70 = ((Config *)object->pc[1])[n].w[2];
                object->pc += 2;
                break;
            }
        case 0x51:
            object->flags.b3 = (unsigned short)EVAL(word);
            object->pc++;
            break;
        case 0x52:
            object->flags.b4 = (unsigned short)EVAL(word);
            object->pc++;
            break;
        case 0x53:
            object->flags.b5 = (unsigned short)EVAL(word);
            object->pc++;
            break;
        case 0x54:
            object->flags.b6 = (unsigned short)EVAL(word);
            object->pc++;
            break;
        case 0x55:
            object->flags.b7 = (unsigned short)EVAL(word);
            object->pc++;
            break;
        case 0x56:
            object->flags.b8 = (unsigned short)EVAL(word);
            object->h166 = object->pc[1];
            object->pc += 2;
            break;
            case 0x57: {
                int n = (short)FIRST(word);
                int v = SECOND();

                Script_SetModelLightMask(object, n, v);
                object->pc += 2;
                break;
            }
        case 0x58:
            object->flags.b9 = (unsigned short)EVAL(word);
            object->pc++;
            break;
            case 0x59: {
                int n = (short)FIRST(word);
                int v = SECOND();

                Object3d_SetNodeVisibilityMask((struct Obj0200c65c *)object->target, n, v);
                object->pc += 2;
                break;
            }
            case 0x5a: {
                int n = (short)FIRST(word);
                int v = SECOND();

                Object3d_SetMaterialEnableMask((struct Obj0200c6ac *)object->target, n, v);
                object->pc += 2;
                break;
            }
            case 0x5b: {
                int n = (short)FIRST(word);
                int v = SECOND();

                Object3d_SetAlphaScaleMask((struct Obj0200c6fc *)object->target, n, v);
                object->pc += 2;
                break;
            }
            case 0x5c: {
                int n = (short)FIRST(word);
                int v = SECOND();

                Object3d_SetZeroAlphaMask((struct Obj0200c74c *)object->target, n, v);
                object->pc += 2;
                break;
            }
            case 0x5d: {
                int n = (short)FIRST(word);
                int v = SECOND();

                Object3d_SetMaterialLights((Obj_0200c79c *)object->target, n, v);
                object->pc += 2;
                break;
            }
            case 0x5e: {
                int n = EVAL(word);

                if (!object->flags.b2) {
                    Object3d_SetTextureMatrixOverride((state_0200c824_t *)object->target, n, object->pc[1]);
                }
                object->pc += 2;
                break;
            }
            case 0x5f: {
                int n = ScriptObject_ReadOperand(object, (word >> 16) & 15,
                    (unsigned short)object->pc[1]);
                Script_SetAnimationModes(object, (unsigned short) * object->pc,
                    (unsigned short)(object->pc[1] >> 16), n);
                object->pc += 2;
                break;
            }
            case 0x60: {
                int n = ScriptObject_ReadOperand(object, (word >> 16) & 255,
                    (unsigned short)object->pc[1]);
                u32 v = object->pc[1];

                Script_LoadModelAnimation(object, v >> 24, (v >> 16) & 255,
                    (Info *)& ((Config *)object->pc[2])[n]);
                object->pc += 3;
                break;
            }
        case 0x61:
            Script_UnloadModelAnimation(object, (signed char)(word >> 8), word & 255);
            object->pc++;
            break;
            case 0x62: {
                int n = EVAL(word);
                unsigned char *c = (unsigned char *)& ((Config *)object->pc[1])[n];

                settings->rec.id = c[0x10];
                settings->rec.x = data_020c68cc[c[0x11]];
                settings->rec.y = data_020c68cc[c[0x12]];
                settings->rec.enabled = !(c[0x13] & 1);
                object->pc += 2;
                break;
            }
            case 0x63: {
                int n = EVAL(word);

                if (!object->flags.b2) {
                    Object3d_SetTextureOverride((char *)object->target, n, object->pc[1],
                        (Rec_0200bff4 *)&settings->rec);
                }
                object->pc += 2;
                break;
            }
            case 0x64: {
                int n = EVAL(word);

                if (!object->flags.b2) {
                    Object3d_SetPaletteOverride((Table_0200c23c *)object->target, n, object->pc[1]);
                }
                object->pc += 2;
                break;
            }
            case 0x65: {
                int n = (short)FIRST(word);
                int v = SECOND();

                Script_SetModelTextureSkipMask((struct Obj02026ed8 *)object, n, v);
                object->pc += 2;
                break;
            }
            case 0x66: {
                int n = (short)FIRST(word);
                int v = SECOND();

                Script_SetModelPaletteSkipMask((struct Obj02026f28 *)object, n, v);
                object->pc += 2;
                break;
            }
            case 0x67: {
                int n = ScriptObject_ReadOperand(object, (word >> 16) & 255,
                    (unsigned short)(object->pc[1] >> 16));
                if (!object->flags.b2) {
                    Object3d_RequestTextureMove(object->target, n, object->pc[2], (unsigned short)object->pc[1]);
                }
                object->pc += 3;
                break;
            }
            case 0x68: {
                int n = ScriptObject_ReadOperand(object, (word >> 16) & 255,
                    (unsigned short)(object->pc[1] >> 16));
                if (!object->flags.b2) {
                    Object3d_RequestPaletteMove(object->target, n, object->pc[2], (unsigned short)object->pc[1]);
                }
                object->pc += 3;
                break;
            }
            case 0x69: {
                int v[3];

                v[0] = ScriptObject_ReadOperand(object, (word >> 16) & 255,
                    (unsigned short)object->pc[1]);
                v[1] = ScriptObject_ReadOperand(object, (*object->pc >> 16) & 255,
                    (unsigned short)(object->pc[1] >> 16));
                v[2] = ScriptObject_ReadOperand(object, (*object->pc >> 16) & 255,
                    (unsigned short)object->pc[2]);
                Script_SetModelRanges(v);
                object->pc += 3;
                break;
            }
        case 0x6a:
            object->h162 = ScriptObject_ReadOperand(object, (word >> 16) & 255,
                (unsigned short)object->pc[1]);
            object->h164 = ScriptObject_ReadOperand(object, (*object->pc >> 16) & 255,
                (unsigned short)(object->pc[1] >> 16));
            object->pc += 2;
            break;
        case 0x6e:
            if (func_02025880(object)) {
                stop = 1;
            } else {
                object->pc++;
            }
            break;
        }
        if (object->pc != start) {
            object->timer = 0;
        }
    }
    if (object->flags.b0) {
        if (object->s0.flag) {
            Script_UpdateMotion((char *)object, &object->s0, &object->pos);
        }
        if (object->s1.flag) {
            Script_UpdateMotion((char *)object, &object->s1, &object->rot);
        }
        if (object->s2.flag) {
            Script_UpdateMotion((char *)object, &object->s2, &object->scale);
        }
        if (object->s3.flag) {
            Script_UpdateMotion((char *)object, &object->s3, &object->v3);
        }
        if (object->s4.flag) {
            Script_UpdateMotion((char *)object, &object->s4, &object->v4);
        }
        if (object->s5.flag) {
            Script_UpdateMotion((char *)object, &object->s5, &object->v5);
        }
    }
    object->timer++;
    return 1;
}
