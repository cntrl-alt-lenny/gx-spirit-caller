/* gPackOpeningScript: the script of a pack that opens and its cards (Ov008_StartOpeningScript). */
#include "game/script_player.h"

extern char gPackOpeningModelCommands0[];
extern char gPackOpeningModelCommands1[];

struct {
    unsigned int begin;
    ScriptPart parts[2];
    unsigned int end;
} gPackOpeningScript = {
    SCRIPT_BEGIN,
    {
        { gPackOpeningModelCommands0, 3 },
        { gPackOpeningModelCommands1, 3 },
    },
    SCRIPT_END,
};
