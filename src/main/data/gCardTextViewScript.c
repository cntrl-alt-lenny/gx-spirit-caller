/* gCardTextViewScript: the script that Ov002_SetCardTextVisible opens. */
#include "game/script_player.h"

extern char gCardTextViewModelCommands[];

CardTextViewScript gCardTextViewScript = {{
    SCRIPT_BEGIN,
    {
        { gCardTextViewModelCommands, 3 },
    },
    SCRIPT_END,
}};
