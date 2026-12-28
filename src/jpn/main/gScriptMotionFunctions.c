#include "../game/motion_functions.h"

/* gScriptMotionFunctions (8 bytes = 2 pointers). */

extern int Vector_Interpolate(int elapsed, int duration, int *start, int *target, int *out);
extern int Script_ComputeDampedShake(int elapsed, int duration, int unused, int *target, int *out);

/* Both calls pass the motion address. The shake routine ignores the third argument. */
MotionFunction gScriptMotionFunctions[2] = {
    (MotionFunction)Vector_Interpolate,
    (MotionFunction)Script_ComputeDampedShake,
};
