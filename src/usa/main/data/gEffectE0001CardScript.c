#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

extern int gEffectE0001CardStop;
extern u32 gEffectE0001CardMesh8Commands[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020d6690 gEffectE0001CardScript = {
    SCRIPT_BEGIN,
    {
        { gEffectE0001CardScript.commands0, OBJECT_3D },
        { gEffectE0001CardScript.commands1, OBJECT_3D },
        { gEffectE0001CardScript.commands2, OBJECT_3D },
        { gEffectE0001CardScript.commands3, OBJECT_3D },
        { gEffectE0001CardScript.commands4, OBJECT_3D },
        { gEffectE0001CardScript.commands5, OBJECT_3D },
        { gEffectE0001CardMesh8Commands, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 60),
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 1, 0, gEffectE0001CardStop),
        SC_SET(48, -2),
        SC_CALL(gEffectE0001CardScript.commands6),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 2, 0, gEffectE0001CardStop),
        SC_SET(48, -1),
        SC_CALL(gEffectE0001CardScript.commands6),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 4, 0, gEffectE0001CardStop),
        SC_SET(48, 0),
        SC_CALL(gEffectE0001CardScript.commands6),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 8, 0, gEffectE0001CardStop),
        SC_SET(48, 1),
        SC_CALL(gEffectE0001CardScript.commands6),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 16, 0, gEffectE0001CardStop),
        SC_SET(48, 2),
        SC_CALL(gEffectE0001CardScript.commands6),
        SC_STOP,
    },
    {
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 2, gEffectModelData),
        SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 1, 0x0),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0x0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, -64, 64, 0),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 256, 0, gEffectE0001CardScript.commands7),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, -64, -64, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 48, -1),
    },
    {
        SC_COPY(24, 48),
        SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 24, 70),
        SC_CALCULATE(OPERAND_VALUE, SC_ADD, 35, 24),
        SC_COPY(38, 35),
        SC_COPY(39, 36),
        SC_COPY(40, 37),
        SC_SET(38, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 39, 54),
        SC_COPY(24, 48),
        SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 24, 2),
        SC_CALCULATE(OPERAND_VALUE, SC_ADD, 39, 24),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_MOVE(OPERAND_VALUE, SC_BLOCK, 24, 38, 39, 40),
        SC_WAIT(OPERAND_NUMBER, 12),
        SC_MOVE(OPERAND_VALUE, SC_BLOCK, 24, 35, 36, 37),
        SC_UNLOAD_MODEL,
        SC_RETURN,
    },
};
