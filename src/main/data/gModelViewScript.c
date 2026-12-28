/* gModelViewScript: the script that Ov006_OpenModelView opens. */
#include "game/script_player.h"

extern char gModelViewCameraCommands[];
extern char gModelViewLightSetCommands[];
extern char gModelViewEffect0Commands[];
extern char gModelViewEffect1Commands[];
extern char gModelViewEffect2Commands[];
extern char gModelViewEffect3Commands[];
extern char gModelViewModel0Commands[];
extern char gModelViewModel1Commands[];

struct {
    unsigned int begin;
    ScriptPart parts[8];
    unsigned int end;
} gModelViewScript = {
    SCRIPT_BEGIN,
    {
        { gModelViewCameraCommands, 1 },
        { gModelViewLightSetCommands, 2 },
        { gModelViewEffect0Commands, 6 },
        { gModelViewEffect1Commands, 6 },
        { gModelViewEffect2Commands, 6 },
        { gModelViewEffect3Commands, 6 },
        { gModelViewModel0Commands, 3 },
        { gModelViewModel1Commands, 3 },
    },
    SCRIPT_END,
};
