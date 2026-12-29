#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"
extern ScriptModelData gEffectModelData[];

SpriteScript_020cfb90 gEffectE0012Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0012Script.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 27, gEffectModelData),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE0012FinishCommands),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
    },
};
