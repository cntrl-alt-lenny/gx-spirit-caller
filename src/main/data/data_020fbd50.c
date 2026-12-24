/* data_020fbd50: the script that Ov006_OpenDialog opens. */
#include "game/script_player.h"

extern char data_020fbd68[];
extern char data_020fbd84[];

struct {
    unsigned int begin;
    ScriptPart parts[2];
    unsigned int end;
} data_020fbd50 = {
    SCRIPT_BEGIN,
    {
        { data_020fbd68, 5 },
        { data_020fbd84, 5 },
    },
    SCRIPT_END,
};
