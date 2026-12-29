#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

extern ScriptModelData gDuelResultModelData[];

SpriteScript_020d6880 gEffectDuelResultScript = {
    SCRIPT_BEGIN,
    {
        { gEffectDuelResultScript.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_COPY(46, 45),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 1, 0, gEffectDuelResultScript.commands1),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 2, 0, gEffectDuelResultScript.commands2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 3, 0, gEffectDuelResultScript.commands3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 4, 0, gEffectDuelResultScript.commands4),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 5, 0, gEffectDuelResultScript.commands5),
        SC_JUMP(gEffectDuelResultScript.commands8),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 46, 3),
        SC_JUMP(gEffectDuelResultScript.commands6),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 46, 6),
        SC_JUMP(gEffectDuelResultScript.commands6),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 46, 9),
        SC_JUMP(gEffectDuelResultScript.commands6),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 46, 12),
        SC_JUMP(gEffectDuelResultScript.commands6),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 46, 15),
        SC_JUMP(gEffectDuelResultScript.commands6),
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 46, gDuelResultModelData),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 96, 156),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 8, 8, 8),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 30),
    },
    {
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 30, 0),
        SC_WAIT(OPERAND_NUMBER, 200),
        SC_JUMP(gEffectDuelResultScript.commands7),
        SC_STOP,
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 46, gDuelResultModelData),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 100, 168),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 30),
    },
    {
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 30, 0),
        SC_WAIT(OPERAND_NUMBER, 200),
        SC_JUMP(gEffectDuelResultScript.commands9),
        SC_STOP,
        0, 0,
    },
};
