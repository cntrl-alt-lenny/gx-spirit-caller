#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

extern ScriptModelData gEffectModelData[];

SpriteScript_020cf010 gEffectE0006Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0006Script.commands0, OBJECT_3D },
        { gEffectE0006Script.commands1, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 10, gEffectModelData),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 48, -16),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_WAIT(OPERAND_NUMBER, 40),
        SC_UNLOAD_MODEL,
        SC_WAIT(OPERAND_NUMBER, 200),
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_GE, 45, 1, 0, gEffectE0006Script.commands2),
        SC_SET(45, 1),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_LE, 45, 6, 0, gEffectE0006Script.commands3),
        SC_SET(45, 6),
    },
    {
        SC_SET(24, 10),
        SC_CALCULATE(OPERAND_VALUE, SC_ADD, 24, 45),
        SC_LOAD_MODEL(OPERAND_VALUE, 24, gEffectModelData),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 48, -16),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 40),
        SC_SHOW_MODEL(OPERAND_NUMBER, 1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 40, 0),
        SC_WAIT(OPERAND_NUMBER, 70),
        SC_MOVE(OPERAND_NUMBER, SC_ASYNC, 30, 0, 248, 48),
        SC_ROTATE(OPERAND_NUMBER, SC_ASYNC, 30, 39, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 130),
        SC_UNLOAD_MODEL,
        SC_STOP,
        0,
    },
};
