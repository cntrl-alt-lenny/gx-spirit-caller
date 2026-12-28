/* Card and icon sprites for the list scripts. */
#include "../../game/script_objects.h"

extern char data_020fa645[];
extern char gPath_Duel2D_MOBJ_wl_icons_LZ5bg[];
extern char gPath_Duel2D_MOBJ_wf_icons_LZ5bg[];

ScriptSpriteData data_020faf60[] = {
    { data_020fa645, 1, 2, 0, 0, 0, { 0, 0, 0 }, 0x5 },
    { data_020fa645, 1, 2, 0, 0, 0, { 0, 0, 0 }, 0x9 },
    { gPath_Duel2D_MOBJ_wl_icons_LZ5bg, 1, 1, 0, 128000, 1024, { 0, 0, 0 }, 0x1 },
    { gPath_Duel2D_MOBJ_wf_icons_LZ5bg, 1, 1, 0, 128000, 1024, { 0, 0, 0 }, 0x1 },
};
