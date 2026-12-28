#include "../../game/capture_history.h"

/* The original keeps the cleared history in the initialised data section. */
#pragma explicit_zero_data on
CaptureSamplePair gSndCaptureEffectHistory[24] = { { 0, 0 } };
