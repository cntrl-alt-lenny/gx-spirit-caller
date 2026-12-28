/* gModelViewScript: the script that Ov006_OpenModelView opens. */
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern u32 gModelViewEffect3Commands[];
extern u32 gModelViewModel0Commands[];
extern u32 gModelViewModel1Commands[];

ScriptList8 gModelViewScript = {
    {
        SCRIPT_BEGIN,
        {
            { gModelViewCameraCommands, OBJECT_CAMERA },
            { gModelViewLightSetCommands, OBJECT_LIGHTS },
            { gModelViewEffect0Commands, OBJECT_EFFECT },
            { gModelViewEffect1Commands, OBJECT_EFFECT },
            { gModelViewEffect2Commands, OBJECT_EFFECT },
            { gModelViewEffect3Commands, OBJECT_EFFECT },
            { gModelViewModel0Commands, OBJECT_3D },
            { gModelViewModel1Commands, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
