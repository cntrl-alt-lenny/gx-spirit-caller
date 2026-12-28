/* gShopPackPictureScript: the script that shows a pack in the shop (Ov008_ShowPackInfo). */
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern u32 gShopPackPictureModel0Commands[];
extern u32 gShopPackPictureModel1Commands[];
extern u32 gShopPackPictureModel2Commands[];

ScriptList3 gShopPackPictureScript = {
    {
        SCRIPT_BEGIN,
        {
            { gShopPackPictureModel0Commands, OBJECT_3D },
            { gShopPackPictureModel1Commands, OBJECT_3D },
            { gShopPackPictureModel2Commands, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
