#ifndef GAME_SCRIPT_LIGHTS_H_
#define GAME_SCRIPT_LIGHTS_H_

typedef struct { unsigned short v[4]; } LightColours;
typedef struct { short v[12]; } LightDirections;
typedef struct { unsigned int id[4]; } LightIds;

extern const LightColours gScriptLightColours;
extern const LightDirections gDefaultLightDirections;
extern const LightIds gScriptLightIds;

#endif
