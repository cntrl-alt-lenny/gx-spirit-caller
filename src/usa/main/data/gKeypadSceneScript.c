#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

ScriptList4 gKeypadSceneScript = {
    {
        SCRIPT_BEGIN,
        {
            { gKeypadSceneCameraCommands, OBJECT_CAMERA },
            { gKeypadSceneLightSetCommands, OBJECT_LIGHTS },
            { gKeypadSceneEffectCommands0, OBJECT_EFFECT },
            { gKeypadSceneEffectCommands1, OBJECT_EFFECT },
        },
        SCRIPT_END,
    },
};
