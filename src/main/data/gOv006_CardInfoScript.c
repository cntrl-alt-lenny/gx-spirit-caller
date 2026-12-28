/* gOv006_CardInfoScript: the script that Ov006_ShowCardInfo opens. */
#include "game/script_player.h"

extern char gOv006_CardInfoModelCommands0[];
extern char gOv006_CardInfoModelCommands1[];
extern char gOv006_CardInfoModelCommands2[];

struct {
    unsigned int begin;
    ScriptPart parts[3];
    unsigned int end;
} gOv006_CardInfoScript = {
    SCRIPT_BEGIN,
    {
        { gOv006_CardInfoModelCommands0, 3 },
        { gOv006_CardInfoModelCommands1, 3 },
        { gOv006_CardInfoModelCommands2, 3 },
    },
    SCRIPT_END,
};
