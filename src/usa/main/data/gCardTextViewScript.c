/* gCardTextViewScript: the script that Ov002_SetCardTextVisible opens. */
#include "../../game/script_player.h"

extern unsigned int gCardTextViewModelCommands[];

CardTextViewScript gCardTextViewScript = {{
    SCRIPT_BEGIN,
    {
        { gCardTextViewModelCommands, OBJECT_3D },
    },
    SCRIPT_END,
}};
