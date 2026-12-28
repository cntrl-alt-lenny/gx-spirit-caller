/* gBattleCutInScript: the script that Ov002_UpdateBattleDamageEffect keeps as `cutIn`. */
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern unsigned int gBattleCutInModelCommands0[];
extern unsigned int gBattleCutInModelCommands1[];
extern unsigned int gBattleCutInModelCommands2[];
extern unsigned int gBattleCutInModelCommands3[];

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
