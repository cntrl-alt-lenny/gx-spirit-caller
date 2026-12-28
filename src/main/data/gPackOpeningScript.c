/* gPackOpeningScript: the script of a pack that opens and its cards (Ov008_StartOpeningScript). */
#include "game/script_player.h"

extern char data_020f87f0[];
extern char data_020f89b0[];

struct {
    unsigned int begin;
    ScriptPart parts[2];
    unsigned int end;
} gPackOpeningScript = {
    SCRIPT_BEGIN,
    {
        { data_020f87f0, 3 },
        { data_020f89b0, 3 },
    },
    SCRIPT_END,
};
