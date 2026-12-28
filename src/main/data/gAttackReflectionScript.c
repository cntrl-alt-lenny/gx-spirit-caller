/* gAttackReflectionScript: the script of the reflection (Ov007_UpdateAttack). */
#include "game/script_player.h"

extern char gAttackReflectionModelCommands[];

struct {
    unsigned int begin;
    ScriptPart parts[1];
    unsigned int end;
} gAttackReflectionScript = {
    SCRIPT_BEGIN,
    {
        { gAttackReflectionModelCommands, 3 },
    },
    SCRIPT_END,
};
