/* NNS_G3dTexGetRequiredSize: u16 field at 0xc, returned <<3. */
#include "../game/model_resources.h"

int NNS_G3dTexGetRequiredSize(const unsigned short *p) {
    return (int)p[0xc / 2] << 3;
}
