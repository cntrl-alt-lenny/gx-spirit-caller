/* data_020cd460: the script that func_ov002_022b9da4 keeps as `cutIn`. */
#include "game/script_player.h"

extern char data_020cd488[];
extern char data_020cd56c[];
extern char data_020cd704[];
extern char data_020cd958[];

struct {
    unsigned int begin;
    ScriptPart parts[4];
    unsigned int end;
} data_020cd460 = {
    SCRIPT_BEGIN,
    {
        { data_020cd488, 3 },
        { data_020cd56c, 3 },
        { data_020cd704, 3 },
        { data_020cd958, 3 },
    },
    SCRIPT_END,
};
