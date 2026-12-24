/* data_020f8a40: the script that func_ov009_021ab7b4 opens. */
#include "game/script_player.h"

extern char data_020f8a60[];
extern char data_020f8aa4[];
extern char data_020f8ae4[];

struct {
    unsigned int begin;
    ScriptPart parts[3];
    unsigned int end;
} data_020f8a40 = {
    SCRIPT_BEGIN,
    {
        { data_020f8a60, 3 },
        { data_020f8aa4, 3 },
        { data_020f8ae4, 3 },
    },
    SCRIPT_END,
};
