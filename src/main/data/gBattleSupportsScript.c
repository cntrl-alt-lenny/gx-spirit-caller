/* gBattleSupportsScript: the script that Ov002_UpdateBattleDamageEffect keeps as `supports`. */
#include "game/script_player.h"

extern char gBattleSupportsModelCommands[];

struct {
    unsigned int begin;
    ScriptPart parts[20];
    unsigned int end;
} gBattleSupportsScript = {
    SCRIPT_BEGIN,
    {
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
        { gBattleSupportsModelCommands, 3 },
    },
    SCRIPT_END,
};
