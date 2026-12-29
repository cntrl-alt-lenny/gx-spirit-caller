#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

extern ScriptModelData gEffectModelData[];

SpriteScript_020d2120 gEffectE1029Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE1029Script.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_CALL(gEffectE1029Script.commands1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 98, gEffectModelData),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 32),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 4),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SET(48, 1),
        SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 48),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 19, 0),
        SC_WAIT(OPERAND_NUMBER, 25),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET(42, 5),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE1029Script.commands2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, gEffectE1029Script.commands3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, gEffectE1029Script.commands4),
    },
    {
        SC_SET(42, 5),
        SC_RETURN,
    },
    {
        SC_SET(42, 7),
        SC_RETURN,
    },
    {
        SC_SET(42, 11),
        SC_RETURN,
        0,
    },
};
