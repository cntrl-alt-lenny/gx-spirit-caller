#include "game/script_assets.h"
#include "game/script_commands.h"

extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[36];
    u32 commands1[10];
} data_020cf9c0 = {
    SCRIPT_BEGIN,
    {
        { data_020cf9c0.commands0, OBJECT_3D },
        { data_020cf9c0.commands1, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 24, data_020dcfc0),
        SC_SET(36, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 35, -36),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 36),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, -36),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 32, 0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 1, 0x0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 15),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 60),
        SC_WAIT(OPERAND_NUMBER, 21),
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
        0, 0, 0,
    },
};
