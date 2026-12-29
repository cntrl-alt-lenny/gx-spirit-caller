#include "../../game/script_lights.h"

const unsigned short gWirelessBroadcastMac[4] = { 0xffff, 0xffff, 0xffff, 0 };
enum { LIGHT_WHITE = 31 | (31 << 5) | (31 << 10) };
const LightColours gScriptLightColours = { { LIGHT_WHITE, LIGHT_WHITE, LIGHT_WHITE, LIGHT_WHITE } };
const LightIds gScriptLightIds = { { 0, 1, 2, 3 } };
const LightDirections gDefaultLightDirections = {
    {
        { 2048, -2048, 2048 },
        { -2048, -2048, -2048 },
        { 2048, 2048, -2048 },
        { -2048, 2048, 2048 },
    },
};
