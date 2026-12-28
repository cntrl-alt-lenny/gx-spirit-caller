/* Cps_SetComputePriority: set the thread priority that enter_computebound uses. */

extern int gCpsComputePriority;

void Cps_SetComputePriority(int priority) {
    gCpsComputePriority = priority;
}
