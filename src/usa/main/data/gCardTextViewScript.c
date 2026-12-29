/* gCardTextViewScript: the script that Ov002_SetCardTextVisible opens. */
#include "../../game/picture_scripts.h"
#include "../../game/script_player.h"

CardTextViewScript gCardTextViewScript = {{
    SCRIPT_BEGIN,
    {
        { gCardTextViewModelCommands, OBJECT_3D },
    },
    SCRIPT_END,
}};
