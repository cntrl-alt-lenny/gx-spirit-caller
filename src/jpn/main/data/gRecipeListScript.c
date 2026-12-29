#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern u32 gRecipeListBackgroundCommands[];
extern u32 gRecipeListAnimatedSpriteCommands8[];
extern u32 gRecipeListAnimatedSpriteCommands12[];

ScriptList35 gRecipeListScript = {
    {
        SCRIPT_BEGIN,
        {
            { gRecipeListBackgroundCommands, OBJECT_BACKGROUND },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands8, OBJECT_SPRITE },
            { gRecipeListAnimatedSpriteCommands12, OBJECT_SPRITE },
        },
        SCRIPT_END,
    },
};
