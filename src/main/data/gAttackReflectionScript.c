/* gAttackReflectionScript: the script of the reflection (Ov007_UpdateAttack). */
#include "game/script_player.h"

extern char data_020d0f00[];

struct {
    unsigned int begin;
    ScriptPart parts[1];
    unsigned int end;
} gAttackReflectionScript = {
    SCRIPT_BEGIN,
    {
        { data_020d0f00, 3 },
    },
    SCRIPT_END,
};
