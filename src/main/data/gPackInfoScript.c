/* gPackInfoScript: the script that Ov006_ShowPackInfo opens. */
#include "game/script_player.h"

extern char gPackInfoModel0Commands[];
extern char gPackInfoModel1Commands[];
extern char gPackInfoModel2Commands[];

struct {
    unsigned int begin;
    ScriptPart parts[3];
    unsigned int end;
} gPackInfoScript = {
    SCRIPT_BEGIN,
    {
        { gPackInfoModel0Commands, 3 },
        { gPackInfoModel1Commands, 3 },
        { gPackInfoModel2Commands, 3 },
    },
    SCRIPT_END,
};
