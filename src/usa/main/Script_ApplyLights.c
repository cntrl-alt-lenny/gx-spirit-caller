#include "../game/script_views.h"
#include "../game/script_objects.h"

#include "../game/script_lights.h"

int Script_ApplyLights(ScriptLightSet *lights) {
    LightIds ids = gScriptLightIds;
    int i;
    short *light = &lights->lights[0].x;

    for (i = 0; i < 4; i++, light += 4) {
        unsigned int direction = ((u32)(light[0] >> 3) & 0x3ff) |
            (((u32)(light[1] >> 3) << 22) >> 12) |
            (((u32)(light[2] >> 3) << 22) >> 2) | (ids.id[i] << 30);
        *(unsigned int *)0x040004c8 = direction;
        *(unsigned int *)0x040004cc = (u16)light[3] | (ids.id[i] << 30);
    }
    return 1;
}
