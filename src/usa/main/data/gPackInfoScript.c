/* gPackInfoScript: the script that Ov006_ShowPackInfo opens. */
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern u32 gPackInfoModel0Commands[];
extern u32 gPackInfoModel1Commands[];
extern u32 gPackInfoModel2Commands[];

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
