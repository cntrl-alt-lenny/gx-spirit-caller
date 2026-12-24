/* data_020f84e0: the script that shows a card in the shop (Ov008_ShowCardInfo). */
#include "game/script_player.h"

extern char data_020f8500[];
extern char data_020f8544[];
extern char data_020f8584[];

struct {
    unsigned int begin;
    ScriptPart parts[3];
    unsigned int end;
} data_020f84e0 = {
    SCRIPT_BEGIN,
    {
        { data_020f8500, 3 },
        { data_020f8544, 3 },
        { data_020f8584, 3 },
    },
    SCRIPT_END,
};
