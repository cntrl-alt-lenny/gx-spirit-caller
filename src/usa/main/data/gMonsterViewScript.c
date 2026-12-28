#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern u32 gMonsterViewModel0Commands[];
extern u32 gMonsterViewModel1Commands[];
extern u32 gMonsterViewModel2Commands[];
extern u32 gMonsterViewModel3Commands[];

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
