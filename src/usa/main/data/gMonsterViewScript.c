#include "../../game/picture_scripts.h"
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

ScriptList6 gMonsterViewScript = {
    {
        SCRIPT_BEGIN,
        {
            { gMonsterViewCameraCommands, OBJECT_CAMERA },
            { gMonsterViewLightSetCommands, OBJECT_LIGHTS },
            { gMonsterViewModel0Commands, OBJECT_3D },
            { gMonsterViewModel1Commands, OBJECT_3D },
            { gMonsterViewModel2Commands, OBJECT_3D },
            { gMonsterViewModel3Commands, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
