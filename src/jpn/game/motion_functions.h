#ifndef GAME_MOTION_FUNCTIONS_H_
#define GAME_MOTION_FUNCTIONS_H_

#include "script_objects.h"

typedef int (*MotionFunction)(int, int, ScriptMotion *, ScriptVec *, ScriptVec *);
extern MotionFunction gScriptMotionFunctions[2];

#endif
