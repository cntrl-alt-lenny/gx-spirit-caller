/* gPackOpeningScript: the script of a pack that opens and its cards (Ov008_StartOpeningScript). */
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern u32 gPackOpeningModelCommands0[];
extern u32 gPackOpeningModelCommands1[];

ScriptList2 gPackOpeningScript = {
    {
        SCRIPT_BEGIN,
        {
            { gPackOpeningModelCommands0, OBJECT_3D },
            { gPackOpeningModelCommands1, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
