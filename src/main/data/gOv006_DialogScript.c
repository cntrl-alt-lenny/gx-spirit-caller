/* gOv006_DialogScript: the script that Ov006_OpenDialog opens. */
#include "game/script_player.h"

extern char gOv006_DialogSpriteCommands0[];
extern char gOv006_DialogSpriteCommands1[];

struct {
    unsigned int begin;
    ScriptPart parts[2];
    unsigned int end;
} gOv006_DialogScript = {
    SCRIPT_BEGIN,
    {
        { gOv006_DialogSpriteCommands0, 5 },
        { gOv006_DialogSpriteCommands1, 5 },
    },
    SCRIPT_END,
};
