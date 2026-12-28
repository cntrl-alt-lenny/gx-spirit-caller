/* gCardInfoPictureScript: the script that shows a card in the shop (Ov008_ShowCardInfo). */
#include "game/script_player.h"

extern char data_020f8500[];
extern char data_020f8544[];
extern char data_020f8584[];

struct {
    unsigned int begin;
    ScriptPart parts[3];
    unsigned int end;
} gCardInfoPictureScript = {
    SCRIPT_BEGIN,
    {
        { data_020f8500, 3 },
        { data_020f8544, 3 },
        { data_020f8584, 3 },
    },
    SCRIPT_END,
};
