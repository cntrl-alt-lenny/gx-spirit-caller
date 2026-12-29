/* gShopPackPictureScript: the script that shows a pack in the shop (Ov008_ShowPackInfo). */
#include "../../game/picture_scripts.h"
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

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
