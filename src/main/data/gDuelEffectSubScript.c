/* gDuelEffectSubScript: the second script that Ov002_InitDuelEffects opens. */
#include "game/script_player.h"

extern char data_020e5cc8[];
extern char data_020e5cf0[];
extern char data_020e5d20[];
extern char data_020e5d50[];
extern char data_020e5d80[];
extern char data_020e5db0[];
extern char data_020e5de0[];
extern char data_020e5e10[];
extern char data_020e5e40[];
extern char data_020e5e70[];
extern char data_020e5fc8[];
extern char data_020e64e8[];

struct {
    unsigned int begin;
    ScriptPart parts[12];
    unsigned int end;
} gDuelEffectSubScript = {
    SCRIPT_BEGIN,
    {
        { data_020e5cc8, 3 },
        { data_020e5cf0, 3 },
        { data_020e5d20, 3 },
        { data_020e5d50, 3 },
        { data_020e5d80, 3 },
        { data_020e5db0, 3 },
        { data_020e5de0, 3 },
        { data_020e5e10, 3 },
        { data_020e5e40, 3 },
        { data_020e5e70, 3 },
        { data_020e5fc8, 3 },
        { data_020e64e8, 3 },
    },
    SCRIPT_END,
};
