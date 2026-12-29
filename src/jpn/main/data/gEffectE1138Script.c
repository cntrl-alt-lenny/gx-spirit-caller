#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"
extern u32 gEffectE1138ModelCommands[];
extern u32 gEffectE1138KakeCommands[];
extern u32 gEffectE1138Tens0Commands[];
extern u32 gEffectE1138Units0Commands[];
extern u32 gEffectE1138Tens1Commands[];
extern u32 gEffectE1138Units1Commands[];
extern u32 gEffectE1138Tens2Commands[];
extern u32 gEffectE1138Units2Commands[];
extern u32 gEffectE1138ValueCommands[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020d5270 gEffectE1138Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE1138Script.commands0, OBJECT_3D },
        { gEffectE1138ModelCommands, OBJECT_3D },
        { gEffectE1138KakeCommands, OBJECT_3D },
        { gEffectE1138Tens0Commands, OBJECT_3D },
        { gEffectE1138Units0Commands, OBJECT_3D },
        { gEffectE1138Tens1Commands, OBJECT_3D },
        { gEffectE1138Units1Commands, OBJECT_3D },
        { gEffectE1138Tens2Commands, OBJECT_3D },
        { gEffectE1138Units2Commands, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_SET(48, 3),
        SC_CALL(gEffectE1138ValueCommands),
        SC_SET(48, 0),
        SC_CALL(gEffectE1138ValueCommands),
        SC_SET(46, 143),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, gEffectE1138Script.commands1),
        SC_SET(46, 140),
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 11, 11, 11),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 41, 0, 0, gEffectE1138FadeOut),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
    },
};
