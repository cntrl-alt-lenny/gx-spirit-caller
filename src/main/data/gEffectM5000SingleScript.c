#include "game/sprite_scripts.h"
#include "game/script_commands.h"

extern int gEffectM5000SingleModelStop;
extern unsigned char gEffectM5000SingleEffectCommands[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020d6330 gEffectM5000SingleScript = {
    SCRIPT_BEGIN,
    {
        { gEffectM5000SingleScript.commands0, OBJECT_3D },
        { gEffectM5000SingleEffectCommands, OBJECT_EFFECT },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 30),
        SC_LOAD_MODEL(OPERAND_NUMBER, 149, gEffectModelData),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 28, 0, 0, gEffectM5000SingleScript.commands1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 30, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, -160),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 160),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 3, 3, 3),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 15, 31, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 250),
        SC_UNLOAD_MODEL,
    },
    {
        SC_STOP,
        SC_WAIT(OPERAND_NUMBER, 50),
        SC_LOAD_MODEL(OPERAND_NUMBER, 150, gEffectModelData),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 28, 0, 0, gEffectM5000SingleModelStop),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 50, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 48),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 112),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 3, 3, 3),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_DEPTH_UPDATE(OPERAND_NUMBER, 1),
        SC_WAIT(OPERAND_NUMBER, 35),
        SC_UNLOAD_MODEL,
    },
};
