/* gCardTextViewScript: the script that Ov002_SetCardTextVisible opens. */
#include "game/script_player.h"

extern char data_020ce390[];

struct {
    unsigned int begin;
    ScriptPart parts[1];
    unsigned int end;
} gCardTextViewScript = {
    SCRIPT_BEGIN,
    {
        { data_020ce390, 3 },
    },
    SCRIPT_END,
};
