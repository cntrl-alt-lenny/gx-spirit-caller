/* Cps_SetComputePriority: set the thread priority that enter_computebound uses. */

#include "../game/cps_data.h"

void Cps_SetComputePriority(int priority) {
    gCpsComputePriority = priority;
}
