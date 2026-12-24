#include "../game/ov007_core.h"

/* Nothing to free: the script player closes the scripts. */
int Ov007_EndView(EffectView *view) {
    return 1;
}
