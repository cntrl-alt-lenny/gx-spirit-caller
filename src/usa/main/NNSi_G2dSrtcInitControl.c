#include "../game/library_objects.h"

extern void NNSi_G2dSrtcSetInitialValue(G2dSrtControl *control);

void NNSi_G2dSrtcInitControl(G2dSrtControl *control, int type) {
    control->type = type;
    NNSi_G2dSrtcSetInitialValue(control);
}
