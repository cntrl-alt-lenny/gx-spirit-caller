/* gOv006_CardInfoScript: the script that Ov006_ShowCardInfo opens. */
#include "game/script_player.h"

extern char data_020fb860[];
extern char data_020fb8bc[];
extern char data_020fb92c[];

struct {
    unsigned int begin;
    ScriptPart parts[3];
    unsigned int end;
} gOv006_CardInfoScript = {
    SCRIPT_BEGIN,
    {
        { data_020fb860, 3 },
        { data_020fb8bc, 3 },
        { data_020fb92c, 3 },
    },
    SCRIPT_END,
};
