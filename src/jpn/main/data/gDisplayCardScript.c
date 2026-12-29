/* gDisplayCardScript: the script that Ov009_SetDisplayCardShown opens. */
#include "../../game/picture_files.h"
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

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
