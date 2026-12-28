/* gShopPackPictureScript: the script that shows a pack in the shop (Ov008_ShowPackInfo). */
#include "game/script_player.h"

extern char gShopPackPictureModel0Commands[];
extern char gShopPackPictureModel1Commands[];
extern char gShopPackPictureModel2Commands[];

struct {
    unsigned int begin;
    ScriptPart parts[3];
    unsigned int end;
} gShopPackPictureScript = {
    SCRIPT_BEGIN,
    {
        { gShopPackPictureModel0Commands, 3 },
        { gShopPackPictureModel1Commands, 3 },
        { gShopPackPictureModel2Commands, 3 },
    },
    SCRIPT_END,
};
