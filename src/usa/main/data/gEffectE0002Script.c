#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

extern int gEffectE0002AnimationReturnCommands;
extern u32 gEffectE0002ModelCommands4[];
extern u32 gEffectE0002ModelCommands2[];
extern u32 gEffectE0002ModelCommands3[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020ce650 gEffectE0002Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0002Script.commands0, OBJECT_3D },
        { gEffectE0002Script.commands3, OBJECT_3D },
        { gEffectE0002ModelCommands2, OBJECT_3D },
        { gEffectE0002ModelCommands3, OBJECT_3D },
        { gEffectE0002ModelCommands4, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gEffectE0002Script.commands1),
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 1),
        SC_JUMP(gEffectE0002Script.commands2),
    },
    {
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 2),
        SC_JUMP(gEffectE0002Script.commands2),
    },
    {
        SC_WAIT(OPERAND_NUMBER, 30),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 36),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
        SC_LOAD_MODEL(OPERAND_NUMBER, 3, gEffectModelData),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 18, 18, 18),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 30, 0),
        SC_WAIT(OPERAND_NUMBER, 145),
        SC_UNLOAD_MODEL,
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gEffectE0002Script.commands4),
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 1),
        SC_JUMP(gEffectE0002Script.commands5),
    },
    {
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 2),
        SC_JUMP(gEffectE0002Script.commands5),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 36),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 4, gEffectModelData),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 18, 18, 18),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gEffectE0002Script.commands6),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x14000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0xd600),
        SC_JUMP(gEffectE0002Script.commands7),
    },
    {
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x13000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0xc100),
        SC_JUMP(gEffectE0002Script.commands7),
    },
    {
        SC_COPY(50, 35),
        SC_COPY(51, 36),
        SC_COPY(52, 37),
        SC_JUMP(gEffectE0002Script.commands8),
    },
    {
        SC_COPY(51, 36),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 51, 2),
        SC_MOVE(OPERAND_VALUE, SC_ASYNC, 60, 50, 51, 52),
        SC_SET(48, 0),
    },
    {
        SC_CALL(gEffectE0002Script.commands12),
        SC_WAIT(OPERAND_NUMBER, 1),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 1),
        SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 48, 60, 0, gEffectE0002Script.commands10),
        SC_JUMP(gEffectE0002Script.commands9),
    },
    {
        SC_COPY(51, 36),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 51, -2),
        SC_MOVE(OPERAND_VALUE, SC_ASYNC, 60, 50, 51, 52),
        SC_SET(48, 0),
    },
    {
        SC_CALL(gEffectE0002Script.commands12),
        SC_WAIT(OPERAND_NUMBER, 1),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 1),
        SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 48, 60, 0, gEffectE0002Script.commands8),
        SC_JUMP(gEffectE0002Script.commands11),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gEffectE0002Script.commands13),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 20, 1, 0, gEffectE0002AnimationReturnCommands),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 20, 2, 0, gEffectE0002AnimationReturnCommands),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    },
};
