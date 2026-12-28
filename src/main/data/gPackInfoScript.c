/* gPackInfoScript: the script that Ov006_ShowPackInfo opens. */
#include "game/script_player.h"

extern char data_020fda60[];
extern char data_020fdacc[];
extern char data_020fdb48[];

struct {
    unsigned int begin;
    ScriptPart parts[3];
    unsigned int end;
} gPackInfoScript = {
    SCRIPT_BEGIN,
    {
        { data_020fda60, 3 },
        { data_020fdacc, 3 },
        { data_020fdb48, 3 },
    },
    SCRIPT_END,
};
