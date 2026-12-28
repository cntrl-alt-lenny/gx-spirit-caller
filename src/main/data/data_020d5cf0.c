#include "game/script_assets.h"
#include "game/script_commands.h"

extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[4];
    u32 end;
    u32 commands0[49];
    u32 commands1[48];
    u32 commands2[5];
    u32 commands3[3];
    u32 commands4[7];
    u32 commands5[10];
} data_020d5cf0 = {
    SCRIPT_BEGIN,
    {
        { data_020d5cf0.commands0, OBJECT_3D },
        { data_020d5cf0.commands1, OBJECT_3D },
        { data_020d5cf0.commands4, OBJECT_3D },
        { data_020d5cf0.commands5, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 125, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 24),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 3, 0),
        SC_WAIT(OPERAND_NUMBER, 15),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 16),
        SC_MOVE(OPERAND_VALUE, SC_ASYNC, 9, 35, 36, 37),
        SC_ROTATE(OPERAND_NUMBER, SC_ASYNC, 9, 64, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 9),
        SC_UNLOAD_MODEL,
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, -40),
        SC_WAIT(OPERAND_NUMBER, 51),
        SC_LOAD_MODEL(OPERAND_NUMBER, 66, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 1),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 11, 11, 11),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
        SC_WAIT(OPERAND_NUMBER, 21),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 31, 0, 0),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 15, 0, 0, 0),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_WAIT(OPERAND_NUMBER, 12),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 2, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 40),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 1, 0x0),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x16000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0x1500),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 12, 31, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 42),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, -24),
        SC_MOVE(OPERAND_VALUE, SC_ASYNC, 9, 35, 36, 37),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020d5cf0.commands2),
        SC_ROTATE(OPERAND_NUMBER, SC_ASYNC, 9, 64, -64, 0),
        SC_JUMP(data_020d5cf0.commands3),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_ASYNC, 9, 64, 64, 0),
        SC_JUMP(data_020d5cf0.commands3),
    },
    {
        SC_WAIT(OPERAND_NUMBER, 9),
        SC_UNLOAD_MODEL,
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
    {
        SC_SET_MESH(OPERAND_NUMBER, 9, data_020cdd30.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 59),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_UNLOAD_MODEL,
        SC_STOP,
        0, 0, 0,
    },
};
