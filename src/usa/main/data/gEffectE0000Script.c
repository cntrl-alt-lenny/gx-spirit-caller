#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"
extern u32 gEffectE0000ModelCommands1[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020ce420 gEffectE0000Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0000Script.commands0, OBJECT_3D },
        { gEffectE0000ModelCommands1, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 0, gEffectModelData),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0x0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE0000FinishCommands),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 16),
    },
};
