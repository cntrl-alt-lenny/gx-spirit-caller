#include <nitro/g2.h>
#include <nitro/gx.h>

#include "../game/script_objects.h"

extern int Script_UpdateWindowPlanes(ScriptEffect *o);
extern void Blend_SetWeightsAndBrightness(volatile u16 *ptr, int a, int b, int c, int d, int brightness);

int Script_ApplyEffect(ScriptEffect *o) {
    if (o->active) {
        switch (o->mode) {
        case 1:
            GXx_SetMasterBrightness_((u16 *)0x0400006c, (short)(o->brightness.x >> 4));
            GXx_SetMasterBrightness_((u16 *)0x0400106c, (short)(o->brightness.y >> 4));
            break;
            case 2: {
                int x0 = o->windowStart.x >> 4;
                int y0 = o->windowStart.y >> 4;
                int x1 = o->windowEnd.x >> 4;
                int y1 = o->windowEnd.y >> 4;

                switch (o->window) {
                case 0:
                    *(u16 *)0x04000040 = ((x0 << 8) & 0xff00) | (x1 & 0xff);
                    *(u16 *)0x04000044 = ((y0 << 8) & 0xff00) | (y1 & 0xff);
                    break;
                case 1:
                    *(u16 *)0x04000042 = ((x0 << 8) & 0xff00) | (x1 & 0xff);
                    *(u16 *)0x04000046 = ((y0 << 8) & 0xff00) | (y1 & 0xff);
                    break;
                case 2:
                    *(u16 *)0x04001040 = ((x0 << 8) & 0xff00) | (x1 & 0xff);
                    *(u16 *)0x04001044 = ((y0 << 8) & 0xff00) | (y1 & 0xff);
                    break;
                case 3:
                    *(u16 *)0x04001042 = ((x0 << 8) & 0xff00) | (x1 & 0xff);
                    *(u16 *)0x04001046 = ((y0 << 8) & 0xff00) | (y1 & 0xff);
                    break;
                }
                if ((x0 <= 0 && x1 >= 256) || x0 >= x1 || y0 >= y1) {
                    o->visible = 0;
                } else {
                    o->visible = 1;
                }
                Script_UpdateWindowPlanes(o);
                break;
            }
            case 3: {
                int c = o->blend.x >> 4;
                int d = o->blend.y >> 4;
                int brightness = o->blend.z >> 4;
                int a = o->blendFirst;
                int b = o->blendSecond;

                switch (o->engine) {
                case 0:
                    switch (o->blendType) {
                    case 0:
                        G2x_SetBlendAlpha_((volatile unsigned short *)0x04000050, a, b, c, d);
                        break;
                    case 1:
                        Blend_SetWeightsAndBrightness((volatile u16 *)0x04000050, a, b, c, d, brightness);
                        break;
                    }
                    break;
                case 1:
                    switch (o->blendType) {
                    case 0:
                        G2x_SetBlendAlpha_((volatile unsigned short *)0x04001050, a, b, c, d);
                        break;
                    case 1:
                        Blend_SetWeightsAndBrightness((volatile u16 *)0x04001050, a, b, c, d, brightness);
                        break;
                    }
                    break;
                }
                break;
            }
        }
    }
    return 1;
}
