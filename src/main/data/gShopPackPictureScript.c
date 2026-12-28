/* gShopPackPictureScript: the script that shows a pack in the shop (Ov008_ShowPackInfo). */
#include "game/script_player.h"

extern char data_020f8720[];
extern char data_020f8764[];
extern char data_020f87a4[];

struct {
    unsigned int begin;
    ScriptPart parts[3];
    unsigned int end;
} gShopPackPictureScript = {
    SCRIPT_BEGIN,
    {
        { data_020f8720, 3 },
        { data_020f8764, 3 },
        { data_020f87a4, 3 },
    },
    SCRIPT_END,
};
