#include "../../game/script_lights.h"

const unsigned short gWirelessBroadcastMac[4] = { 0xffff, 0xffff, 0xffff, 0 };
const LightColours gScriptLightColours = { { 0x7fff, 0x7fff, 0x7fff, 0x7fff } };
const LightIds gScriptLightIds = { { 0, 1, 2, 3 } };
const LightDirections gDefaultLightDirections = {
    {
        2048, -2048, 2048,
        -2048, -2048, -2048,
        2048, 2048, -2048,
        -2048, 2048, 2048,
    },
};
