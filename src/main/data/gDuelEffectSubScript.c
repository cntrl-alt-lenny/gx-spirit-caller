/* gDuelEffectSubScript: the second script that Ov002_InitDuelEffects opens. */
#include "game/script_player.h"

extern char gDuelEffectSubModelCommands0[];
extern char gDuelEffectSubModelCommands1[];
extern char gDuelEffectSubModelCommands2[];
extern char gDuelEffectSubModelCommands3[];
extern char gDuelEffectSubModelCommands4[];
extern char gDuelEffectSubModelCommands5[];
extern char gDuelEffectSubModelCommands6[];
extern char gDuelEffectSubModelCommands7[];
extern char gDuelEffectSubModelCommands8[];
extern char gDuelEffectSubStat9ModelCommands[];
extern char gDuelEffectSubDetailModelCommands[];
extern char gDuelEffectSubPopupModelCommands[];

struct {
    unsigned int begin;
    ScriptPart parts[12];
    unsigned int end;
} gDuelEffectSubScript = {
    SCRIPT_BEGIN,
    {
        { gDuelEffectSubModelCommands0, 3 },
        { gDuelEffectSubModelCommands1, 3 },
        { gDuelEffectSubModelCommands2, 3 },
        { gDuelEffectSubModelCommands3, 3 },
        { gDuelEffectSubModelCommands4, 3 },
        { gDuelEffectSubModelCommands5, 3 },
        { gDuelEffectSubModelCommands6, 3 },
        { gDuelEffectSubModelCommands7, 3 },
        { gDuelEffectSubModelCommands8, 3 },
        { gDuelEffectSubStat9ModelCommands, 3 },
        { gDuelEffectSubDetailModelCommands, 3 },
        { gDuelEffectSubPopupModelCommands, 3 },
    },
    SCRIPT_END,
};
