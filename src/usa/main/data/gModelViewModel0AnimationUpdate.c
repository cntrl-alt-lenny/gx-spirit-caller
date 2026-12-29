#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern ScriptModelData gMonplaneModels[];
extern ScriptModelData gMonplaneGuardModels[];
extern int gModelViewModel0AnimationReturn;

u32 gModelViewModel0AnimationUpdate[66] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x4, 0, gModelViewModel0AnimationUpdate[38]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 46, 0x1, 0, gModelViewModel0AnimationUpdate[25]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 46, 0x10, 0, gModelViewModel0AnimationUpdate[16]),
    SC_UNLOAD_ANIMATION(1, ANIMATE_NODES),
    SC_UNLOAD_ANIMATION(-1, ANIMATE_NODES),
    SC_LOAD_ANIMATION(OPERAND_VALUE, 48, 0, ANIMATE_NODES | ANIMATE_MATRICES, gMonplaneGuardModels),
    SC_JUMP(gModelViewModel0AnimationUpdate[25]),

    SC_UNLOAD_ANIMATION(1, ANIMATE_NODES),
    SC_LOAD_ANIMATION(OPERAND_NUMBER, 47, -1, ANIMATE_NODES, gMonplaneModels),
    SC_LOAD_ANIMATION(OPERAND_VALUE, 48, 0, ANIMATE_MATRICES, gMonplaneGuardModels),
    SC_JUMP(gModelViewModel0AnimationUpdate[25]),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 46, 0xc, 0, gModelViewModel0AnimationReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 46, 0x8, 0, gModelViewModel0AnimationUpdate[33]),
    SC_JUMP(gModelViewModel0AnimationReturn),

    SC_LOAD_ANIMATION(OPERAND_NUMBER, 0, 1, ANIMATE_KEEP | ANIMATE_NODES, gMonplaneFloatAnimation.model),
    SC_JUMP(gModelViewModel0AnimationReturn),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 46, 0x10, 0, gModelViewModel0AnimationUpdate[47]),
    SC_UNLOAD_ANIMATION(1, ANIMATE_NODES),
    SC_LOAD_ANIMATION(OPERAND_VALUE, 47, -1, ANIMATE_NODES | ANIMATE_MATRICES, gMonplaneModels),
    SC_JUMP(gModelViewModel0AnimationUpdate[53]),

    SC_UNLOAD_ANIMATION(1, ANIMATE_NODES),
    SC_LOAD_ANIMATION(OPERAND_VALUE, 47, -1, ANIMATE_NODES | ANIMATE_MATRICES, gMonplaneModels),
    SC_JUMP(gModelViewModel0AnimationUpdate[53]),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 46, 0xc, 0, gModelViewModel0AnimationReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 46, 0x4, 0, gModelViewModel0AnimationUpdate[61]),
    SC_JUMP(gModelViewModel0AnimationReturn),

    SC_LOAD_ANIMATION(OPERAND_NUMBER, 0, 1, ANIMATE_KEEP | ANIMATE_NODES, gMonplaneFloatAnimation.model),
    SC_JUMP(gModelViewModel0AnimationReturn),
};
