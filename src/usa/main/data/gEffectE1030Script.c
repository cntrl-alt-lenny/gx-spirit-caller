#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

extern unsigned char gEffectE1030Scale2[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020d2ef0 gEffectE1030Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE1030Script.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_CALL(gEffectE1030Script.commands1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 99, gEffectModelData),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 4),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SET(48, 6),
        SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 48, 48),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 40),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET(42, 3),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE1030Script.commands2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, gEffectE1030Script.commands3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, gEffectE1030Scale2),
    },
    {
        SC_SET(42, 3),
        SC_RETURN,
    },
    {
        SC_SET(42, 5),
        SC_RETURN,
    },
};
