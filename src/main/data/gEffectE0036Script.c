#include "game/sprite_scripts.h"
#include "game/script_commands.h"

extern unsigned char gEffectE0036FinishCommands[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020cf640 gEffectE0036Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0036Script.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 66, gEffectModelData),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 1),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 11, 11, 11),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE0036FinishCommands),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
    },
};
