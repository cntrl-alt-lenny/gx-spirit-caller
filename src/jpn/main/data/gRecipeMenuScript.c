/* gRecipeMenuScript: the script that Ov006_OpenRecipeMenu opens. */
#include "../../game/script_lists.h"
#include "../../game/script_jumps.h"
#include "../../game/script_objects.h"

extern u32 gRecipeMenuBackgroundCommands[];
extern u32 gRecipeMenuSharedSpriteCommands[];

ScriptList10 gRecipeMenuScript = {
    {
        SCRIPT_BEGIN,
        {
            { gRecipeMenuBackgroundCommands, OBJECT_BACKGROUND },
            { gRecipeMenuSharedSpriteCommands, OBJECT_SPRITE },
            { gRecipeMenuSharedSpriteCommands, OBJECT_SPRITE },
            { gRecipeMenuSharedSpriteCommands, OBJECT_SPRITE },
            { gRecipeMenuSharedSpriteCommands, OBJECT_SPRITE },
            { gRecipeMenuSharedSpriteCommands, OBJECT_SPRITE },
            { gRecipeMenuSharedSpriteCommands, OBJECT_SPRITE },
            { gRecipeMenuSharedSpriteCommands, OBJECT_SPRITE },
            { gRecipeMenuSharedSpriteCommands, OBJECT_SPRITE },
            { gRecipeMenuSprite8Commands, OBJECT_SPRITE },
        },
        SCRIPT_END,
    },
};
