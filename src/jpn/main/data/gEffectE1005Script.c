#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

extern ScriptModelData gEffectModelData[];

SpriteScript_020d2120 gEffectE1005Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE1005Script.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_CALL(gEffectE1005Script.commands1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 77, gEffectModelData),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 41),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 4),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SET(48, 3),
        SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 48),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 23, 0),
        SC_WAIT(OPERAND_NUMBER, 15),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET(42, 8),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE1005Script.commands2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, gEffectE1005Script.commands3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, gEffectE1005Script.commands4),
    },
    {
        SC_SET(42, 8),
        SC_RETURN,
    },
    {
        SC_SET(42, 13),
        SC_RETURN,
    },
    {
        SC_SET(42, 17),
        SC_RETURN,
        0,
    },
};
