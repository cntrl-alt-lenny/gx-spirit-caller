/* gOv006_CardInfoScript: the script that Ov006_ShowCardInfo opens. */
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern u32 gOv006_CardInfoModelCommands0[];
extern u32 gOv006_CardInfoModelCommands1[];
extern u32 gOv006_CardInfoModelCommands2[];

ScriptList3 gOv006_CardInfoScript = {
    {
        SCRIPT_BEGIN,
        {
            { gOv006_CardInfoModelCommands0, OBJECT_3D },
            { gOv006_CardInfoModelCommands1, OBJECT_3D },
            { gOv006_CardInfoModelCommands2, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
