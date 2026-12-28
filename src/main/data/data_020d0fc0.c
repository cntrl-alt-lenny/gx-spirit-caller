#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char data_020d11cc[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[9];
    u32 end;
    u32 commands0[12];
    u32 commands1[12];
    u32 commands2[52];
    u32 commands3[7];
    u32 commands4[7];
    u32 commands5[7];
    u32 commands6[7];
    u32 commands7[7];
} data_020d0fc0 = {
    SCRIPT_BEGIN,
    {
        { data_020d0fc0.commands0, OBJECT_3D },
        { data_020d0fc0.commands1, OBJECT_3D },
        { data_020d0fc0.commands2, OBJECT_3D },
        { data_020d0fc0.commands3, OBJECT_3D },
        { data_020d0fc0.commands4, OBJECT_3D },
        { data_020d0fc0.commands5, OBJECT_3D },
        { data_020d0fc0.commands6, OBJECT_3D },
        { data_020d0fc0.commands7, OBJECT_3D },
        { data_020d11cc, OBJECT_EFFECT },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 39, data_020dcfc0),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 116, 136),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 5, 5, 5),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_WAIT(OPERAND_NUMBER, 210),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 40, data_020dcfc0),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 116, 136),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 5, 5, 5),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_WAIT(OPERAND_NUMBER, 210),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
    {
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 2, 1),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 3, 1),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 4, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 2, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 3, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 4, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 41, data_020dcfc0),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 116, 136),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 5, 5, 5),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_SET_TEXTURE(OPERAND_NUMBER, 4, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 4, 0x0),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x16000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0x1500),
        SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x15000),
        SC_SET_PALETTE(OPERAND_NUMBER, 1, 0xeb00),
        SC_SET_TEXTURE(OPERAND_NUMBER, 2, 0x14000),
        SC_SET_PALETTE(OPERAND_NUMBER, 2, 0xd600),
        SC_SET_TEXTURE(OPERAND_NUMBER, 3, 0x13000),
        SC_SET_PALETTE(OPERAND_NUMBER, 3, 0xc100),
        SC_WAIT(OPERAND_NUMBER, 210),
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
    },
    {
        SC_SET_MESH(OPERAND_NUMBER, 11, data_020cdd30.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 60),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
    {
        SC_SET_MESH(OPERAND_NUMBER, 12, data_020cdd30.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 61),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
    {
        SC_SET_MESH(OPERAND_NUMBER, 13, data_020cdd30.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 62),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
};
