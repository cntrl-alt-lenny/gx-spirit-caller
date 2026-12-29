#include "../game/script_views.h"
#include "../game/script_lights.h"

typedef struct {
    short a, b, c;
} Tri;

#include "../game/script_objects.h"

extern void VEC_Fx16Normalize(short *a, short *out);

int Script_ResetLights(ScriptLightSet *o) {
    LightDirections big = gDefaultLightDirections;
    LightColours small = gScriptLightColours;
    int i;
    short *dst;
    short *src;
    short *arg;

    src = big.v;
    arg = src;
    dst = &o->lights[0].x;
    for (i = 0; i < 4; i++) {
        VEC_Fx16Normalize(arg, src);
        *(Tri *)dst = *(Tri *)src;
        dst[3] = small.v[i];
        src += 3;
        dst += 4;
        arg += 3;
    }
    return 1;
}
