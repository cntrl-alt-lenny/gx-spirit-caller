/* gBattleCutInScript: the script that Ov002_UpdateBattleDamageEffect keeps as `cutIn`. */
#include "game/script_player.h"

extern char gBattleCutInModelCommands0[];
extern char gBattleCutInModelCommands1[];
extern char gBattleCutInModelCommands2[];
extern char gBattleCutInModelCommands3[];

struct {
    unsigned int begin;
    ScriptPart parts[4];
    unsigned int end;
} gBattleCutInScript = {
    SCRIPT_BEGIN,
    {
        { gBattleCutInModelCommands0, 3 },
        { gBattleCutInModelCommands1, 3 },
        { gBattleCutInModelCommands2, 3 },
        { gBattleCutInModelCommands3, 3 },
    },
    SCRIPT_END,
};
