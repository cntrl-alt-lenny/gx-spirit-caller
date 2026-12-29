#include "../../game/script_commands.h"

extern u32 gDuelEffectsMainMeshDepthAndId[];
extern u32 gDuelEffectsMainMeshFilePath[];
extern u32 gDuelEffectsMainMeshPosition[];

u32 gDuelEffectsMainBillboardMeshCommands[] = {
    SC_SET(33, 0),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_CALL(gDuelEffectsMainMeshFilePath),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -257),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 256),
    SC_CALL(gDuelEffectsMainMeshPosition),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 8),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -513),
    SC_JUMP(gDuelEffectsMainMeshDepthAndId),
};
