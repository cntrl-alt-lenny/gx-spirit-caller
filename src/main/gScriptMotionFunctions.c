/* gScriptMotionFunctions (8 bytes = 2 pointers). */

extern int Vector_Interpolate(int elapsed, int duration, int *start, int *target, int *out);
extern int Script_ComputeDampedShake(int elapsed, int duration, int unused, int *target, int *out);

void *gScriptMotionFunctions[2] = {
    (void *)Vector_Interpolate,
    (void *)Script_ComputeDampedShake,
};
