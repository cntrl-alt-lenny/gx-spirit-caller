#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

ScriptList4 gShopInfoBackgroundScript = {
    {
        SCRIPT_BEGIN,
        {
            { gShopInfoBackgroundCameraCommands, OBJECT_CAMERA },
            { gShopInfoBackgroundLightSetCommands, OBJECT_LIGHTS },
            { gShopInfoBackgroundEffect0Commands, OBJECT_EFFECT },
            { gShopInfoBackgroundEffect1Commands, OBJECT_EFFECT },
        },
        SCRIPT_END,
    },
};
