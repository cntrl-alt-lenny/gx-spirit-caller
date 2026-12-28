/* gDisplayCardScript: the script that Ov009_SetDisplayCardShown opens. */
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern u32 gDisplayCardModelCommands0[];
extern u32 gDisplayCardModelCommands1[];
extern u32 gDisplayCardModelCommands2[];

ScriptList3 gDisplayCardScript = {
    {
        SCRIPT_BEGIN,
        {
            { gDisplayCardModelCommands0, OBJECT_3D },
            { gDisplayCardModelCommands1, OBJECT_3D },
            { gDisplayCardModelCommands2, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
