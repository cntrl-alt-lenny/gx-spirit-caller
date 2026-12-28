/* gRecipeMenuScript: the script that Ov006_OpenRecipeMenu opens. */
#include "game/script_player.h"

extern char gRecipeMenuBackgroundCommands[];
extern char gRecipeMenuSharedSpriteCommands[];
extern char gRecipeMenuSprite8Commands[];

struct {
    unsigned int begin;
    ScriptPart parts[10];
    unsigned int end;
} gRecipeMenuScript = {
    SCRIPT_BEGIN,
    {
        { gRecipeMenuBackgroundCommands, 4 },
        { gRecipeMenuSharedSpriteCommands, 5 },
        { gRecipeMenuSharedSpriteCommands, 5 },
        { gRecipeMenuSharedSpriteCommands, 5 },
        { gRecipeMenuSharedSpriteCommands, 5 },
        { gRecipeMenuSharedSpriteCommands, 5 },
        { gRecipeMenuSharedSpriteCommands, 5 },
        { gRecipeMenuSharedSpriteCommands, 5 },
        { gRecipeMenuSharedSpriteCommands, 5 },
        { gRecipeMenuSprite8Commands, 5 },
    },
    SCRIPT_END,
};
