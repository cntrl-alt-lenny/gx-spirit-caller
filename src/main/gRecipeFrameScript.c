#include "game/script_lists.h"
#include "game/script_objects.h"

extern u32 data_020fb5f0[];
extern u32 gRecipeFrameFirstBackgroundScript[];
extern u32 data_020fb73c[];
extern u32 gRecipeFrameSpriteScript[];

/* Script_CreateObjects stops at the SCRIPT_END high byte or after SCRIPT_OBJECTS entries. */
ScriptList5 gRecipeFrameScript = {
    {
        SCRIPT_BEGIN,
        {
            { gRecipeFrameMainBlendScript, OBJECT_EFFECT },
            { data_020fb5f0, OBJECT_EFFECT },
            { gRecipeFrameFirstBackgroundScript, OBJECT_BACKGROUND },
            { data_020fb73c, OBJECT_BACKGROUND },
            { gRecipeFrameSpriteScript, OBJECT_SPRITE },
        },
        SCRIPT_END,
    },
};
