#include "../game/script_views.h"
#include "../game/script_objects.h"

struct ScriptObjectState;
extern void VEC_Fx16Normalize(short *v, short *out);

int Script_UpdateLights(ScriptLightSet *o) {
    unsigned int *start = o->state.pc;
    ScriptLightDirection v;
    int index, red, green, blue;

    while (ScriptObject_RunCommand(&o->state) == 0) {
        switch (*o->state.pc >> 24) {
        case 0x30:
            Script_ResetLights(o);
            o->state.pc++;
            break;
        case 0x31:
            index = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 20) & 15, (unsigned short) * o->state.pc);
            v.x = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 15, (unsigned short)o->state.pc[1]);
            v.y = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 15, (unsigned short)(o->state.pc[1] >>
                16));
            v.z = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 15, (unsigned short)o->state.pc[2]);
            VEC_Fx16Normalize(&v.x, &v.x);
            o->lights[index].direction = v;
            o->state.pc += 3;
            break;
        case 0x32:
            index = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 20) & 15, (unsigned short) * o->state.pc);
            red = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 15, (unsigned short)o->state.pc[1]);
            green = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 15, (unsigned short)(o->state.pc[1] >>
                16));
            blue = ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 15, (unsigned short)o->state.pc[2]);
            o->lights[index].colour = red | (green << 5) | (blue << 10);
            o->state.pc += 3;
            break;
        }
        if (o->state.pc != start) {
            o->state.timer = 0;
        }
    }
    o->state.timer++;
    return 1;
}
