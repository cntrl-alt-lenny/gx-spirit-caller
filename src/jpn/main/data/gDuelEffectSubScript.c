/* gDuelEffectSubScript: the second script that Ov002_InitDuelEffects opens. */
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern u32 gDuelEffectSubModelCommands0[];
extern u32 gDuelEffectSubModelCommands1[];
extern u32 gDuelEffectSubModelCommands2[];
extern u32 gDuelEffectSubModelCommands3[];
extern u32 gDuelEffectSubModelCommands4[];
extern u32 gDuelEffectSubModelCommands5[];
extern u32 gDuelEffectSubModelCommands6[];
extern u32 gDuelEffectSubModelCommands7[];
extern u32 gDuelEffectSubModelCommands8[];
extern u32 gDuelEffectSubStat9ModelCommands[];
extern u32 gDuelEffectSubDetailModelCommands[];
extern u32 gDuelEffectSubPopupModelCommands[];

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
