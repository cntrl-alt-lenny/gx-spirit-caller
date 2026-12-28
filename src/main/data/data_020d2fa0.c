#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char data_020d3074[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[30];
    u32 commands1[10];
    u32 commands2[7];
} data_020d2fa0 = {
    SCRIPT_BEGIN,
    {
        { data_020d2fa0.commands0, OBJECT_3D },
        { data_020d2fa0.commands2, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_CALL(data_020d3074),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_COPY(46, 34),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 46, 100),
        SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0x0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d2fa0.commands1),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 16),
    },
    {
        SC_MOVE(OPERAND_VALUE, SC_ASYNC, 30, 35, 36, 37),
        SC_WAIT(OPERAND_NUMBER, 60),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 60, 0),
        SC_WAIT(OPERAND_NUMBER, 15),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET_MESH(OPERAND_NUMBER, 8, data_020cdd30.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 58),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
};
