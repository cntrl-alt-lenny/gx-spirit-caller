#include "../game/script_views.h"
#include "../game/script_lights.h"

extern void VEC_Fx16Normalize(short *a, short *out);

int Script_ResetLights(ScriptLightSet *o) {
    LightDirections directions = gDefaultLightDirections;
    LightColours colours = gScriptLightColours;
    int i;
    ScriptLight *dst;
    ScriptLightDirection *src;

    src = directions.vectors;
    dst = o->lights;
    for (i = 0; i < 4; i++) {
        VEC_Fx16Normalize(&directions.vectors[i].x, &src->x);
        dst->direction = *src;
        dst->colour = colours.rgb555[i];
        src++;
        dst++;
    }
    return 1;
}
