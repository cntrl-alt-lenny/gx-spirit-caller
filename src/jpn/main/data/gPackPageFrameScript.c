#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern u32 gPackPageFrameModelCommands[];

ScriptList5 gPackPageFrameScript = {
    {
        SCRIPT_BEGIN,
        {
            { gPackPageFrameCameraCommands, OBJECT_CAMERA },
            { gPackPageFrameLightSetCommands, OBJECT_LIGHTS },
            { gPackPageFrameEffectCommands0, OBJECT_EFFECT },
            { gPackPageFrameEffectCommands1, OBJECT_EFFECT },
            { gPackPageFrameModelCommands, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
