/* gCardInfoPictureScript: the script that shows a card in the shop (Ov008_ShowCardInfo). */
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern u32 gCardInfoPictureModel0Commands[];
extern u32 gCardInfoPictureModel1Commands[];
extern u32 gCardInfoPictureModel2Commands[];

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
