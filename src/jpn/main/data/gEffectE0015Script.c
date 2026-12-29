#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"
extern ScriptModelData gEffectModelData[];

SpriteScript_020cfb90 gEffectE0015Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0015Script.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 33, gEffectModelData),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 12, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE0015FinishCommands),
        SC_SCALE(OPERAND_NUMBER, SC_ASYNC, 60, 16, 20, 16),
    },
};
