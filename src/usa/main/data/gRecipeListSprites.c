/* Card and icon sprites for the list scripts. */
#include "../../game/script_objects.h"

extern char gTrunkAndRecipeListCardPicturePath[];
extern char gPath_Duel2D_MOBJ_wl_icons_LZ5bg[];
extern char gPath_Duel2D_MOBJ_wf_icons_LZ5bg[];

ScriptSpriteData gRecipeListSprites[] = {
    { gTrunkAndRecipeListCardPicturePath, 1, 2, 0, 0, 0, { 0, 0, 0 }, 0x5 },
    { gTrunkAndRecipeListCardPicturePath, 1, 2, 0, 0, 0, { 0, 0, 0 }, 0x9 },
    { gPath_Duel2D_MOBJ_wl_icons_LZ5bg, 1, 1, 0, 128000, 1024, { 0, 0, 0 }, 0x1 },
    { gPath_Duel2D_MOBJ_wf_icons_LZ5bg, 1, 1, 0, 128000, 1024, { 0, 0, 0 }, 0x1 },
};
