#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

extern int gEffectE0007Model0StopCommands;
extern u32 gEffectE0007ModelCommands1[];
extern u32 gEffectE0007ModelCommands2[];
extern u32 gEffectE0007ModelCommands3[];
extern u32 gEffectE0007ModelCommands4[];
extern u32 gEffectE0007ModelCommands5[];
extern u32 gEffectE0007ModelCommands6[];
extern u32 gEffectE0007ModelCommands7[];
extern u32 gEffectE0007ModelCommands8[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020cf0f0 gEffectE0007Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0007Script.commands0, OBJECT_3D },
        { gEffectE0007ModelCommands1, OBJECT_3D },
        { gEffectE0007ModelCommands2, OBJECT_3D },
        { gEffectE0007ModelCommands3, OBJECT_3D },
        { gEffectE0007ModelCommands4, OBJECT_3D },
        { gEffectE0007ModelCommands5, OBJECT_3D },
        { gEffectE0007ModelCommands6, OBJECT_3D },
        { gEffectE0007ModelCommands7, OBJECT_3D },
        { gEffectE0007ModelCommands8, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 19, gEffectModelData),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
        SC_COPY(48, 45),
        SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 48, 256),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 48, 1),
        SC_COPY(32, 48),
        SC_COPY(48, 45),
        SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 48, 4096),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 48, 1),
        SC_JUMP_IF(OPERAND_VALUE, SC_NE, 48, 32, 0, gEffectE0007Model0StopCommands),
        SC_WAIT(OPERAND_NUMBER, 155),
        SC_SHOW_MODEL(OPERAND_NUMBER, 1),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 148, 224),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 39, 0, 0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 10),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 110, 0),
        SC_WAIT(OPERAND_NUMBER, 75),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    },
};
