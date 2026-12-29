#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"
extern u32 gEffectE1112ModelBCommands[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020d45f0 gEffectE1112Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE1112Script.commands0, OBJECT_3D },
        { gEffectE1112ModelBCommands, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 121, gEffectModelData),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 1, 0, gEffectE1112Wait48),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 12, 12, 12),
    },
};
