#include "../game/picture_files.h"
#include "../game/script_lists.h"
#include "../game/script_objects.h"

/* Script_CreateObjects stops at the SCRIPT_END high byte or after SCRIPT_OBJECTS entries. */
ScriptList5 gRecipeFrameScript = {
    {
        SCRIPT_BEGIN,
        {
            { gRecipeFrameMainBlendScript, OBJECT_EFFECT },
            { gRecipeFrameBrightnessScript, OBJECT_EFFECT },
            { gRecipeFrameFirstBackgroundScript, OBJECT_BACKGROUND },
            { gRecipeFrameSecondBackgroundScript, OBJECT_BACKGROUND },
            { gRecipeFrameSpriteScript, OBJECT_SPRITE },
        },
        SCRIPT_END,
    },
};
