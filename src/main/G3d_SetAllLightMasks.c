/* G3d_SetAllLightMasks: shape-clone of G3d_SetAllCullModes — iterate i = 0..(f_18-1)
 * and call NNS_G3dMdlSetMdlLightEnableFlag (vs NNS_G3dMdlSetMdlCullMode) on each index.
 */

#include <nitro/types.h>

typedef struct {
    u8 _pad[0x18];
    u8 f_18;
} state_020853dc_t;

extern void NNS_G3dMdlSetMdlLightEnableFlag(state_020853dc_t *p, int i, int arg2);

void G3d_SetAllLightMasks(state_020853dc_t *p, int arg1) {
    u32 i;
    for (i = 0; i < p->f_18; i++) {
        NNS_G3dMdlSetMdlLightEnableFlag(p, i, arg1);
    }
}
