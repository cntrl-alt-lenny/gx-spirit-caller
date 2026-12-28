/* gBattleSupportsScript: the script that Ov002_UpdateBattleDamageEffect keeps as `supports`. */
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern unsigned int gBattleSupportsModelCommands[];

ScriptList20 gBattleSupportsScript = {
    {
        SCRIPT_BEGIN,
        {
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
            { gBattleSupportsModelCommands, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
