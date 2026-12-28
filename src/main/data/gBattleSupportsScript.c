/* gBattleSupportsScript: the script that Ov002_UpdateBattleDamageEffect keeps as `supports`. */
#include "game/script_player.h"

extern char data_020cd0e8[];

struct {
    unsigned int begin;
    ScriptPart parts[20];
    unsigned int end;
} gBattleSupportsScript = {
    SCRIPT_BEGIN,
    {
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
        { data_020cd0e8, 3 },
    },
    SCRIPT_END,
};
