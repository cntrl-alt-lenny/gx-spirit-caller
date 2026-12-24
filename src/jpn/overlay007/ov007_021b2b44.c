#include "../game/ov007_core.h"

int Ov007_SetPosition(EffectView *view, int position) {
    Script_SetSharedValue(SHARED_POSITION, position);
    return 1;
}
