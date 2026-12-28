/* gRecipeMenuScript: the script that Ov006_OpenRecipeMenu opens. */
#include "game/script_player.h"

extern char data_020fbeb8[];
extern char data_020fbed4[];
extern char data_020fbf3c[];

struct {
    unsigned int begin;
    ScriptPart parts[10];
    unsigned int end;
} gRecipeMenuScript = {
    SCRIPT_BEGIN,
    {
        { data_020fbeb8, 4 },
        { data_020fbed4, 5 },
        { data_020fbed4, 5 },
        { data_020fbed4, 5 },
        { data_020fbed4, 5 },
        { data_020fbed4, 5 },
        { data_020fbed4, 5 },
        { data_020fbed4, 5 },
        { data_020fbed4, 5 },
        { data_020fbf3c, 5 },
    },
    SCRIPT_END,
};
