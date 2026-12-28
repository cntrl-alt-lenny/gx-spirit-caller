/* gDisplayCardScript: the script that Ov009_SetDisplayCardShown opens. */
#include "game/script_player.h"

extern char gDisplayCardModelCommands0[];
extern char gDisplayCardModelCommands1[];
extern char gDisplayCardModelCommands2[];

struct {
    unsigned int begin;
    ScriptPart parts[3];
    unsigned int end;
} gDisplayCardScript = {
    SCRIPT_BEGIN,
    {
        { gDisplayCardModelCommands0, 3 },
        { gDisplayCardModelCommands1, 3 },
        { gDisplayCardModelCommands2, 3 },
    },
    SCRIPT_END,
};
