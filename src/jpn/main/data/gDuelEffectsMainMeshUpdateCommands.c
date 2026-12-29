#include "../../game/script_commands.h"

extern int gDuelEffectsMainMeshUpdate_Return;
extern u32 gDuelEffectsMainMeshFilePath[];
extern u32 gDuelEffectsMainMeshPosition[];
extern u32 gDuelEffectsMainMeshRotate[];
extern u32 gDuelEffectsMainMeshSelectVertices[];
extern u32 gDuelEffectsMainMeshScale[];
extern unsigned char gDuelEffectsMainMeshFade[];

u32 gDuelEffectsMainMeshUpdateCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 1, 0, gDuelEffectsMainMeshUpdate_Return),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 256, 0, gDuelEffectsMainMeshUpdateCommands[12]),
    SC_CALL(gDuelEffectsMainMeshFilePath),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -257),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 256),

    /* data_020e41f0 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 512, 0, gDuelEffectsMainMeshUpdateCommands[19]),
    SC_CALL(gDuelEffectsMainMeshPosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -513),

    /* data_020e420c */
    SC_CALL(gDuelEffectsMainMeshRotate),
    SC_CALL(gDuelEffectsMainMeshScale),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 6, 0, gDuelEffectsMainMeshUpdateCommands[32]),
    SC_CALL(gDuelEffectsMainMeshSelectVertices),
    SC_CALL(gDuelEffectsMainMeshFade),
    SC_JUMP(gDuelEffectsMainMeshUpdateCommands[36]),

    /* data_020e4240 */
    SC_CALL(gDuelEffectsMainMeshFade),
    SC_JUMP(gDuelEffectsMainMeshUpdateCommands[36]),

    /* data_020e4250 */
    SC_SET(32, 0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectsMainMeshUpdateCommands),
};
