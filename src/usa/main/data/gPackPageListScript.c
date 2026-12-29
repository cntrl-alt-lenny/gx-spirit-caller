#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern u32 gPackPageListBase01Commands[];
extern u32 gPackPageListObjectCommands[];
extern u32 gPackPageListCursorCommands[];

ScriptList34 gPackPageListScript = {
    {
        SCRIPT_BEGIN,
        {
            { gPackPageListBase01Commands, OBJECT_BACKGROUND },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListObjectCommands, OBJECT_SPRITE },
            { gPackPageListCursorCommands, OBJECT_SPRITE },
        },
        SCRIPT_END,
    },
};
