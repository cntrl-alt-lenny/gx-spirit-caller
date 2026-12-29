#include "game/sprite_scripts.h"
#include "game/script_commands.h"

extern unsigned char gEffectE1105PositionCommands[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020cef50 gEffectE1105Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE1105Script.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 109, gEffectModelData),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 2, 0, gEffectE1105Script.commands1),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 36),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 1),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 64, 0, 0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_JUMP(gEffectE1105PositionCommands),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 1),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 11, 11, 11),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 1, 0, gEffectE1105Script.commands2),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
    },
    {
        SC_JUMP(gEffectE1105PositionCommands),
    },
};
