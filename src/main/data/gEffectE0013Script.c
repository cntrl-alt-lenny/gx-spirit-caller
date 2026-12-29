#include "game/sprite_scripts.h"
#include "game/script_commands.h"

extern unsigned char gEffectE0013Model0FinishCommands[];
extern u32 gEffectE0013ModelCommands1[];
extern u32 gEffectE0013ModelCommands2[];
extern u32 gEffectE0013ModelCommands3[];
extern u32 gEffectE0013ModelCommands4[];
extern u32 gEffectE0013ModelCommands5[];
extern u32 gEffectE0013ModelCommands6[];
extern u32 gEffectE0013ValueSplitCommands[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020cfd10 gEffectE0013Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0013Script.commands0, OBJECT_3D },
        { gEffectE0013ModelCommands1, OBJECT_3D },
        { gEffectE0013ModelCommands2, OBJECT_3D },
        { gEffectE0013ModelCommands3, OBJECT_3D },
        { gEffectE0013ModelCommands4, OBJECT_3D },
        { gEffectE0013ModelCommands5, OBJECT_3D },
        { gEffectE0013ModelCommands6, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 15),
        SC_CALL(gEffectE0013ValueSplitCommands),
        SC_SET(46, 28),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 48, 4, 0, gEffectE0013Script.commands1),
        SC_SET(46, 64),
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 48, 1, 0, gEffectE0013Script.commands2),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 35, 24),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 58),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_JUMP(gEffectE0013Model0FinishCommands),
    },
    {
        SC_SET_POSITION(OPERAND_NUMBER, 28, 171, 226),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_JUMP(gEffectE0013Model0FinishCommands),
    },
};
