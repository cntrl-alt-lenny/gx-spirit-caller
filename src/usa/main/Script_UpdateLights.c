typedef struct {
    char pad0[0x68];
    short v[16];
} Obj;

typedef struct {
    short x, y, z;
} Tri;

typedef struct {
    unsigned int *pc;
    int ticks;
    char pad[0x60];
    struct {
        Tri v;
        short color;
    } slots[4];
} Context;

extern int ScriptObject_RunCommand(Context *object);
extern int ScriptObject_ReadOperand(void *object, int mode, int operand);
extern int Script_ResetLights(Obj *o);
extern void VEC_Fx16Normalize(short *v, short *out);

int Script_UpdateLights(Context *o) {
    unsigned int *start = o->pc;
    Tri v;
    int index, red, green, blue;

    while (ScriptObject_RunCommand(o) == 0) {
        switch (*o->pc >> 24) {
        case 0x30:
            Script_ResetLights((Obj *)o);
            o->pc++;
            break;
        case 0x31:
            index = ScriptObject_ReadOperand(o, (*o->pc >> 20) & 15, (unsigned short) * o->pc);
            v.x = ScriptObject_ReadOperand(o, (*o->pc >> 16) & 15, (unsigned short)o->pc[1]);
            v.y = ScriptObject_ReadOperand(o, (*o->pc >> 16) & 15, (unsigned short)(o->pc[1] >>
                16));
            v.z = ScriptObject_ReadOperand(o, (*o->pc >> 16) & 15, (unsigned short)o->pc[2]);
            VEC_Fx16Normalize(&v.x, &v.x);
            o->slots[index].v = v;
            o->pc += 3;
            break;
        case 0x32:
            index = ScriptObject_ReadOperand(o, (*o->pc >> 20) & 15, (unsigned short) * o->pc);
            red = ScriptObject_ReadOperand(o, (*o->pc >> 16) & 15, (unsigned short)o->pc[1]);
            green = ScriptObject_ReadOperand(o, (*o->pc >> 16) & 15, (unsigned short)(o->pc[1] >>
                16));
            blue = ScriptObject_ReadOperand(o, (*o->pc >> 16) & 15, (unsigned short)o->pc[2]);
            o->slots[index].color = red | (green << 5) | (blue << 10);
            o->pc += 3;
            break;
        }
        if (o->pc != start) {
            o->ticks = 0;
        }
    }
    o->ticks++;
    return 1;
}
