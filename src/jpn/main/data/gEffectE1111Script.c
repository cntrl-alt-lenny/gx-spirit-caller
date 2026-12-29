#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"
extern u32 gEffectE1111IconCommands[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020cfa90 gEffectE1111Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE1111Script.commands0, OBJECT_3D },
        { gEffectE1111IconCommands, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 50),
        SC_LOAD_MODEL(OPERAND_NUMBER, 119, gEffectModelData),
        SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE1111Wait60),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
    },
};
