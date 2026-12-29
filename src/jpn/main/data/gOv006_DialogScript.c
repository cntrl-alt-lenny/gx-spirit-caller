/* gOv006_DialogScript: the script that Ov006_OpenDialog opens. */
#include "../../game/list_scripts.h"
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

ScriptList2 gOv006_DialogScript = {
    {
        SCRIPT_BEGIN,
        {
            { gOv006_DialogSpriteCommands0, OBJECT_SPRITE },
            { gOv006_DialogSpriteCommands1, OBJECT_SPRITE },
        },
        SCRIPT_END,
    },
};
