/* gBattleCutInScript: the script that Ov002_UpdateBattleDamageEffect keeps as `cutIn`. */
#include "../../game/duel_scripts.h"
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

ScriptList4 gBattleCutInScript = {
    {
        SCRIPT_BEGIN,
        {
            { gBattleCutInModelCommands0, OBJECT_3D },
            { gBattleCutInModelCommands1, OBJECT_3D },
            { gBattleCutInModelCommands2, OBJECT_3D },
            { gBattleCutInModelCommands3, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
