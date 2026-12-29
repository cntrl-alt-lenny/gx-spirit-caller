/* gPackInfoScript: the script that Ov006_ShowPackInfo opens. */
#include "../../game/picture_scripts.h"
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

ScriptList3 gPackInfoScript = {
    {
        SCRIPT_BEGIN,
        {
            { gPackInfoModel0Commands, OBJECT_3D },
            { gPackInfoModel1Commands, OBJECT_3D },
            { gPackInfoModel2Commands, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
