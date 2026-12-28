/* gAttackReflectionScript: the script of the reflection (Ov007_UpdateAttack). */
#include "../../game/script_lists.h"
#include "../../game/script_jumps.h"
#include "../../game/script_objects.h"

ScriptList1 gAttackReflectionScript = {
    {
        SCRIPT_BEGIN,
        {
            { gAttackReflectionModelCommands, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
