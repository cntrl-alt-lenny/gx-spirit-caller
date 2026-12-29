/* gDuelEffectSubScript: the second script that Ov002_InitDuelEffects opens. */
#include "../../game/duel_scripts.h"
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

ScriptList12 gDuelEffectSubScript = {
    {
        SCRIPT_BEGIN,
        {
            { gDuelEffectSubModelCommands0, OBJECT_3D },
            { gDuelEffectSubModelCommands1, OBJECT_3D },
            { gDuelEffectSubModelCommands2, OBJECT_3D },
            { gDuelEffectSubModelCommands3, OBJECT_3D },
            { gDuelEffectSubModelCommands4, OBJECT_3D },
            { gDuelEffectSubModelCommands5, OBJECT_3D },
            { gDuelEffectSubModelCommands6, OBJECT_3D },
            { gDuelEffectSubModelCommands7, OBJECT_3D },
            { gDuelEffectSubModelCommands8, OBJECT_3D },
            { gDuelEffectSubStat9ModelCommands, OBJECT_3D },
            { gDuelEffectSubDetailModelCommands, OBJECT_3D },
            { gDuelEffectSubPopupModelCommands, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
