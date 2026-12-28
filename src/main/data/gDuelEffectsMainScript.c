/* gDuelEffectsMainScript: the first script that Ov002_InitDuelEffects opens. */
#include "game/script_player.h"

extern char gDuelEffectsMainCameraCommands[];
extern char gDuelEffectsMainLightSetCommands[];
extern char gDuelEffectsMainModel51Commands[];
extern char gDuelEffectsMainModel52Commands[];
extern char gDuelEffectsMainModel53Commands[];
extern char gDuelEffectsMainModel54Commands[];
extern char gDuelEffectsMainModel55Commands[];
extern char gDuelEffectsMainModel56Commands[];
extern char gDuelEffectsMainModel49Commands[];
extern char gDuelEffectsMainModel50Commands[];
extern char gDuelEffectsMainModel57Commands[];
extern char gDuelEffectsMainModel58Commands[];
extern char gDuelEffectsMainModel59Commands[];
extern char gDuelEffectsMainModel60Commands[];
extern char gDuelEffectsMainModel61Commands[];
extern char gDuelEffectsMainModel62Commands[];
extern char gDuelEffectsMainModel63Commands[];
extern char gDuelEffectsMainModel64Commands[];
extern char gDuelEffectsMainModelCommands46[];
extern char gDuelEffectsMainModelCommands47[];
extern char gDuelEffectsMainModelCommands48[];
extern char gDuelEffectsMainModelCommands0[];
extern char gDuelEffectsMainModelCommands1[];
extern char gDuelEffectsMainModelCommands2[];
extern char gDuelEffectsMainModelCommands3[];
extern char gDuelEffectsMainModelCommands4[];
extern char gDuelEffectsMainModelCommands5[];
extern char gDuelEffectsMainModelCommands6[];
extern char gDuelEffectsMainModelCommands7[];
extern char gDuelEffectsMainModelCommands8[];
extern char gDuelEffectsMainModelCommands9[];
extern char gDuelEffectsMainModelCommands10[];
extern char gDuelEffectsMainModelCommands11[];
extern char gDuelEffectsMainModelCommands12[];
extern char gDuelEffectsMainModelCommands13[];
extern char gDuelEffectsMainModelCommands14[];
extern char gDuelEffectsMainModel15Commands[];
extern char gDuelEffectsMainModel16Commands[];
extern char gDuelEffectsMainModel17Commands[];
extern char gDuelEffectsMainModel18Commands[];
extern char gDuelEffectsMainModel19Commands[];
extern char gDuelEffectsMainModel20Commands[];
extern char gDuelEffectsMainModel21Commands[];
extern char gDuelEffectsMainModel22Commands[];
extern char gDuelEffectsMainModel23Commands[];
extern char gDuelEffectsMainModel24Commands[];
extern char gDuelEffectsMainModel25Commands[];
extern char gDuelEffectsMainModel26Commands[];
extern char gDuelEffectsMainModel27Commands[];
extern char gDuelEffectsMainModel28Commands[];
extern char gDuelEffectsMainModel29Commands[];
extern char gDuelEffectsMainModel30Commands[];
extern char gDuelEffectsMainModel31Commands[];
extern char gDuelEffectsMainModel32Commands[];
extern char gDuelEffectsMainModel33Commands[];
extern char gDuelEffectsMainModel34Commands[];
extern char gDuelEffectsMainModelCommands35[];
extern char gDuelEffectsMainModelCommands36[];
extern char gDuelEffectsMainModelCommands37[];
extern char gDuelEffectsMainModelCommands38[];
extern char gDuelEffectsMainModelCommands39[];
extern char gDuelEffectsMainModelCommands40[];
extern char gDuelEffectsMainModelCommands41[];
extern char gDuelEffectsMainModelCommands42[];
extern char gDuelEffectsMainModelCommands43[];
extern char gDuelEffectsMainModelCommands44[];
extern char gDuelEffectsMainModelCommands45[];

struct {
    unsigned int begin;
    ScriptPart parts[67];
    unsigned int end;
} gDuelEffectsMainScript = {
    SCRIPT_BEGIN,
    {
        { gDuelEffectsMainCameraCommands, 1 },
        { gDuelEffectsMainLightSetCommands, 2 },
        { gDuelEffectsMainModelCommands0, 3 },
        { gDuelEffectsMainModelCommands1, 3 },
        { gDuelEffectsMainModelCommands2, 3 },
        { gDuelEffectsMainModelCommands3, 3 },
        { gDuelEffectsMainModelCommands4, 3 },
        { gDuelEffectsMainModelCommands5, 3 },
        { gDuelEffectsMainModelCommands6, 3 },
        { gDuelEffectsMainModelCommands7, 3 },
        { gDuelEffectsMainModelCommands8, 3 },
        { gDuelEffectsMainModelCommands9, 3 },
        { gDuelEffectsMainModelCommands10, 3 },
        { gDuelEffectsMainModelCommands11, 3 },
        { gDuelEffectsMainModelCommands12, 3 },
        { gDuelEffectsMainModelCommands13, 3 },
        { gDuelEffectsMainModelCommands14, 3 },
        { gDuelEffectsMainModel15Commands, 3 },
        { gDuelEffectsMainModel16Commands, 3 },
        { gDuelEffectsMainModel17Commands, 3 },
        { gDuelEffectsMainModel18Commands, 3 },
        { gDuelEffectsMainModel19Commands, 3 },
        { gDuelEffectsMainModel20Commands, 3 },
        { gDuelEffectsMainModel21Commands, 3 },
        { gDuelEffectsMainModel22Commands, 3 },
        { gDuelEffectsMainModel23Commands, 3 },
        { gDuelEffectsMainModel24Commands, 3 },
        { gDuelEffectsMainModel25Commands, 3 },
        { gDuelEffectsMainModel26Commands, 3 },
        { gDuelEffectsMainModel27Commands, 3 },
        { gDuelEffectsMainModel28Commands, 3 },
        { gDuelEffectsMainModel29Commands, 3 },
        { gDuelEffectsMainModel30Commands, 3 },
        { gDuelEffectsMainModel31Commands, 3 },
        { gDuelEffectsMainModel32Commands, 3 },
        { gDuelEffectsMainModel33Commands, 3 },
        { gDuelEffectsMainModel34Commands, 3 },
        { gDuelEffectsMainModelCommands35, 3 },
        { gDuelEffectsMainModelCommands36, 3 },
        { gDuelEffectsMainModelCommands37, 3 },
        { gDuelEffectsMainModelCommands38, 3 },
        { gDuelEffectsMainModelCommands39, 3 },
        { gDuelEffectsMainModelCommands40, 3 },
        { gDuelEffectsMainModelCommands41, 3 },
        { gDuelEffectsMainModelCommands42, 3 },
        { gDuelEffectsMainModelCommands43, 3 },
        { gDuelEffectsMainModelCommands44, 3 },
        { gDuelEffectsMainModelCommands45, 3 },
        { gDuelEffectsMainModelCommands46, 3 },
        { gDuelEffectsMainModelCommands47, 3 },
        { gDuelEffectsMainModelCommands48, 3 },
        { gDuelEffectsMainModel49Commands, 3 },
        { gDuelEffectsMainModel50Commands, 3 },
        { gDuelEffectsMainModel51Commands, 3 },
        { gDuelEffectsMainModel52Commands, 3 },
        { gDuelEffectsMainModel53Commands, 3 },
        { gDuelEffectsMainModel54Commands, 3 },
        { gDuelEffectsMainModel55Commands, 3 },
        { gDuelEffectsMainModel56Commands, 3 },
        { gDuelEffectsMainModel57Commands, 3 },
        { gDuelEffectsMainModel58Commands, 3 },
        { gDuelEffectsMainModel59Commands, 3 },
        { gDuelEffectsMainModel60Commands, 3 },
        { gDuelEffectsMainModel61Commands, 3 },
        { gDuelEffectsMainModel62Commands, 3 },
        { gDuelEffectsMainModel63Commands, 3 },
        { gDuelEffectsMainModel64Commands, 3 },
    },
    SCRIPT_END,
};
