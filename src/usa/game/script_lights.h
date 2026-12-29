#ifndef GAME_SCRIPT_LIGHTS_H_
#define GAME_SCRIPT_LIGHTS_H_

#include "script_objects.h"

typedef struct { u16 rgb555[4]; } LightColours;
typedef struct { ScriptLightDirection vectors[4]; } LightDirections;
typedef struct { unsigned int id[4]; } LightIds;

extern const LightColours gScriptLightColours;
extern const LightDirections gDefaultLightDirections;
extern const LightIds gScriptLightIds;

#endif
