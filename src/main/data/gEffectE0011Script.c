#include "game/sprite_scripts.h"
#include "game/script_commands.h"

extern unsigned char gEffectE0011Model0FinishCommands[];
extern u32 gEffectE0011ModelCommands1[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020cfa90 gEffectE0011Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0011Script.commands0, OBJECT_3D },
        { gEffectE0011ModelCommands1, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 60),
        SC_LOAD_MODEL(OPERAND_NUMBER, 25, gEffectModelData),
        SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE0011Model0FinishCommands),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
    },
};
