/* gCardInfoPictureScript: the script that shows a card in the shop (Ov008_ShowCardInfo). */
#include "../../game/picture_scripts.h"
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

ScriptList3 gCardInfoPictureScript = {
    {
        SCRIPT_BEGIN,
        {
            { gCardInfoPictureModel0Commands, OBJECT_3D },
            { gCardInfoPictureModel1Commands, OBJECT_3D },
            { gCardInfoPictureModel2Commands, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
