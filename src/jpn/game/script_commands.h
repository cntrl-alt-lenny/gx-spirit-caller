#ifndef GAME_SCRIPT_COMMANDS_H_
#define GAME_SCRIPT_COMMANDS_H_

#include "../game/script_objects.h"

/* ScriptObjectState.pc points at u32 words. An address names the object or array element
 * itself. OPERAND_NUMBER gives a literal, OPERAND_VALUE reads a shared or local variable.
 * Pack halfwords low first, preserving signed operands until the reader casts to short. */
#define SC_ADDRESS(target) ((u32)&(target))
#define SC_PAIR(low, high) ((u16)(low) | ((u32)(u16)(high) << 16))
#define SC_BYTES(low, high) ((u8)(low) | ((u8)(high) << 8))
#define SC_MODES(first, second) (((first) << 4) | (second))
#define SC_ENCODE(op, mode, arg) (((u32)(op) << 24) | ((u32)(u8)(mode) << 16) | (u16)(arg))

enum {
    SC_ADD, SC_SUBTRACT, SC_MULTIPLY, SC_DIVIDE, SC_REMAINDER, SC_AND, SC_OR,
    SC_XOR, SC_RANDOM, SC_ABS, SC_DIGITS, SC_COS, SC_SIN
};

/* ScriptObject_Compare succeeds if any selected test succeeds. */
enum {
    SC_EQ = 1, SC_NE = 2, SC_GT = 4, SC_GE = SC_GT | SC_EQ, SC_LT = 8,
    SC_LE = SC_LT | SC_EQ, SC_BITS_SET = 16, SC_BITS_CLEAR = 32
};

enum { SC_BRANCH_JUMP, SC_BRANCH_CALL, SC_BRANCH_REPLACE };
enum { SC_CLOSE, SC_PAUSE, SC_START };

/* ScriptObject_RunCommand. Arithmetic and comparisons read a signed right operand.
 * Script_UpdateAll checks saved events with the same comparison. */
#define SC_CALL(target) 0x10000000U, SC_ADDRESS(target)
#define SC_RETURN 0x11000000U
#define SC_SKIP 0x12000000U
#define SC_STOP 0xf0000000U
#define SC_WAIT(mode, frames) SC_ENCODE(0xf2, mode, frames)
#define SC_SET(index, value) SC_ENCODE(0xf5, index, value)
#define SC_COPY(dest, src) SC_ENCODE(0xf6, dest, (u8)(src))
#define SC_CALCULATE(mode, op, index, right) \
    SC_ENCODE(0xf7, mode, SC_BYTES(index, op)), (u16)(right)
#define SC_JUMP(target) 0xf8000000U, SC_ADDRESS(target)
/* Follow with count addresses, indexed by the signed value of variable index. */
#define SC_BRANCH(action, index, count) SC_ENCODE(0xf9, action, SC_BYTES(count, index))
#define SC_WAIT_UNTIL(mode, condition, index, right) \
    SC_ENCODE(0xfa, mode, SC_BYTES(index, condition)), (u16)(right)
#define SC_JUMP_IF(mode, condition, index, right, timeout, target) \
    SC_ENCODE(0xfb, mode, SC_BYTES(index, condition)), SC_PAIR(right, timeout), SC_ADDRESS(target)
#define SC_ADD_EVENT(mode, condition, index, right, target) \
    SC_ENCODE(0xfc, mode, SC_BYTES(index, condition)), (u16)(right), SC_ADDRESS(target)
#define SC_CLEAR_EVENTS 0xfd000000U
#define SC_REPLACE(script) 0xfe000000U, SC_ADDRESS(script)
#define SC_REQUEST(mode, request) SC_ENCODE(0xff, mode, request)

/* Script_RunMotionCommand reads a signed duration directly. The high nibble selects
 * the source of all three signed coordinates. The low nibble controls playback. */
enum { SC_BLOCK, SC_ASYNC, SC_CANCEL };
#define SC_VECTOR(op, mode, arg, x, y, z) SC_ENCODE(op, mode, arg), SC_PAIR(x, y), (u16)(z)
#define SC_MOTION(op, mode, playback, frames, x, y, z) \
    SC_VECTOR(op, SC_MODES(mode, playback), frames, x, y, z)

/* Camera and lights */
#define SC_SET_UP_DISPLAY 0x20000000U
#define SC_DEFAULT_VIEW 0x21000000U
#define SC_SET_EYE(mode, x, y, z) SC_VECTOR(0x22, mode, 0, x, y, z)
#define SC_MOVE_EYE(mode, playback, frames, x, y, z) \
    SC_MOTION(0x23, mode, playback, frames, x, y, z)
#define SC_SET_TARGET(mode, x, y, z) SC_VECTOR(0x24, mode, 0, x, y, z)
#define SC_MOVE_TARGET(mode, playback, frames, x, y, z) \
    SC_MOTION(0x25, mode, playback, frames, x, y, z)
#define SC_CAMERA_SHAKE(mode, playback, frames, x, y, z) \
    SC_MOTION(0x26, mode, playback, frames, x, y, z)
#define SC_CAMERA_PLANES(mode, visible) SC_ENCODE(0x27, mode, visible)
#define SC_SET_PRIORITY(mode, priority) SC_ENCODE(0x28, mode, priority)
#define SC_SET_CLEAR_COLOUR(mode, alpha, red, green, blue) \
    SC_ENCODE(0x29, mode, 0), SC_PAIR(alpha, red), SC_PAIR(green, blue)
#define SC_RESET_LIGHTS 0x30000000U
#define SC_LIGHT_DIRECTION(indexMode, xyzMode, index, x, y, z) \
    SC_VECTOR(0x31, SC_MODES(indexMode, xyzMode), index, x, y, z)
#define SC_LIGHT_COLOUR(indexMode, rgbMode, index, red, green, blue) \
    SC_VECTOR(0x32, SC_MODES(indexMode, rgbMode), index, red, green, blue)

/* Models. Mesh offsets are full words. Source and parent are signed halfwords. */
#define SC_SET_MESH(mode, index, meshes) SC_ENCODE(0x40, mode, index), SC_ADDRESS(meshes)
#define SC_SET_MESH_AT(mode, index, meshes, textureOffset, paletteOffset) \
    SC_ENCODE(0x41, mode, index), SC_ADDRESS(meshes), (textureOffset), (paletteOffset)
#define SC_LOAD_MODEL(mode, index, models) SC_ENCODE(0x42, mode, index), SC_ADDRESS(models)
#define SC_LOAD_SHARED(mode, index, models, source, parent) \
    SC_ENCODE(0x43, mode, index), SC_ADDRESS(models), SC_PAIR(source, parent)
#define SC_UNLOAD_MODEL 0x44000000U
#define SC_SHOW_MODEL(mode, visible) SC_ENCODE(0x45, mode, visible)
#define SC_SET_POSITION(mode, x, y, z) SC_VECTOR(0x46, mode, 0, x, y, z)
#define SC_MOVE(mode, playback, frames, x, y, z) SC_MOTION(0x47, mode, playback, frames, x, y, z)
#define SC_ROTATE(mode, playback, frames, x, y, z) SC_MOTION(0x48, mode, playback, frames, x, y, z)
#define SC_SCALE(mode, playback, frames, x, y, z) SC_MOTION(0x49, mode, playback, frames, x, y, z)
#define SC_FADE(mode, playback, frames, alpha, y, z) \
    SC_MOTION(0x4a, mode, playback, frames, alpha, y, z)
#define SC_SHAKE(mode, playback, frames, x, y, z) SC_MOTION(0x4b, mode, playback, frames, x, y, z)
#define SC_MODEL_BRIGHTNESS(mode, playback, frames, amount, y, z) \
    SC_MOTION(0x4c, mode, playback, frames, amount, y, z)

/* Two independently sourced halfwords. The first is a signed index. */
#define SC_INDEXED(op, indexMode, valueMode, index, value) \
    SC_ENCODE(op, SC_MODES(indexMode, valueMode), index), (u16)(value)
#define SC_PALETTE_BRIGHTNESS(indexMode, amountMode, index, amount) \
    SC_INDEXED(0x4d, indexMode, amountMode, index, amount)

/* Models, backgrounds and sprites take a file directly, from a list or from shared paths. */
#define SC_FILE(path) 0x4e000000U, SC_ADDRESS(path)
#define SC_FILE_LIST(mode, index, paths) \
    SC_ENCODE(0x4e, SC_MODES(mode, 1), index), SC_ADDRESS(paths)
#define SC_FILE_PATH(mode, index) SC_ENCODE(0x4e, SC_MODES(mode, 2), index)

#define SC_SET_VERTICES(mode, index, meshes) SC_ENCODE(0x4f, mode, index), SC_ADDRESS(meshes)
#define SC_SET_TEX_COORDS(mode, index, meshes) SC_ENCODE(0x50, mode, index), SC_ADDRESS(meshes)
#define SC_BILLBOARD(mode, on) SC_ENCODE(0x51, mode, on)
#define SC_UNSCALED(mode, on) SC_ENCODE(0x52, mode, on)
#define SC_FLAG5(mode, on) SC_ENCODE(0x53, mode, on)
#define SC_FLAG6(mode, on) SC_ENCODE(0x54, mode, on)
#define SC_DEPTH_UPDATE(mode, on) SC_ENCODE(0x55, mode, on)
#define SC_HIDE_WHILE_BUSY(mode, on, model) SC_ENCODE(0x56, mode, on), (u16)(model)
#define SC_LIGHTS(indexMode, onMode, index, on) SC_INDEXED(0x57, indexMode, onMode, index, on)
#define SC_FLAG9(mode, on) SC_ENCODE(0x58, mode, on)
#define SC_SHOW_NODES(indexMode, onMode, index, on) SC_INDEXED(0x59, indexMode, onMode, index, on)
#define SC_ENABLE_MATERIALS(indexMode, onMode, index, on) \
    SC_INDEXED(0x5a, indexMode, onMode, index, on)
#define SC_ALPHA_SCALE(indexMode, onMode, index, on) SC_INDEXED(0x5b, indexMode, onMode, index, on)
#define SC_ZERO_ALPHA(indexMode, onMode, index, on) SC_INDEXED(0x5c, indexMode, onMode, index, on)
#define SC_MATERIAL_LIGHTS(indexMode, maskMode, index, mask) \
    SC_INDEXED(0x5d, indexMode, maskMode, index, mask)
#define SC_TEXTURE_MATRIX(mode, index, matrix) SC_ENCODE(0x5e, mode, index), SC_ADDRESS(matrix)
#define SC_ANIMATION_MODES(valueMode, animationMode, value, flags) \
    SC_ENCODE(0x5f, SC_MODES(0, valueMode), animationMode), SC_PAIR(value, flags)
/* The signed slot byte selects the archive. Slot -1 uses the model's own file. */
#define SC_LOAD_ANIMATION(mode, index, slot, flags, models) \
    SC_ENCODE(0x60, mode, 0), SC_PAIR(index, SC_BYTES(flags, slot)), SC_ADDRESS(models)
#define SC_UNLOAD_ANIMATION(slot, flags) SC_ENCODE(0x61, 0, SC_BYTES(flags, slot))
#define SC_DESCRIBE_TEXTURE(mode, index, meshes) SC_ENCODE(0x62, mode, index), SC_ADDRESS(meshes)
#define SC_SET_TEXTURE(mode, index, address) SC_ENCODE(0x63, mode, index), (address)
#define SC_SET_PALETTE(mode, index, address) SC_ENCODE(0x64, mode, index), (address)
#define SC_SKIP_TEXTURE(indexMode, onMode, index, on) SC_INDEXED(0x65, indexMode, onMode, index, on)
#define SC_SKIP_PALETTE(indexMode, onMode, index, on) SC_INDEXED(0x66, indexMode, onMode, index, on)
#define SC_MOVE_TEXTURE(indexMode, moveMode, index, address) \
    SC_ENCODE(0x67, indexMode, 0), SC_PAIR(moveMode, index), (address)
#define SC_MOVE_PALETTE(indexMode, moveMode, index, address) \
    SC_ENCODE(0x68, indexMode, 0), SC_PAIR(moveMode, index), (address)
#define SC_ID_RANGES(mode, first, cycle, offset) SC_VECTOR(0x69, mode, 0, first, cycle, offset)
#define SC_ID(mode, idMode, offset) SC_ENCODE(0x6a, mode, 0), SC_PAIR(idMode, offset)

/* Shared loads and palette changes. Size counts bytes for backgrounds, colours for sprites. */
#define SC_SKIP_FOUR_WORDS 0x6b000000U, 0, 0, 0
#define SC_FILL_BG_PALETTE(mode, offset, bytes, red, green, blue) \
    SC_ENCODE(0x6c, mode, 0), (offset), (bytes), SC_PAIR(red, green), (u16)(blue)
#define SC_FILL_SPRITE_PALETTE(mode, offset, colours, red, green, blue) \
    SC_ENCODE(0x6c, mode, 0), (offset), (colours), SC_PAIR(red, green), (u16)(blue)
#define SC_PALETTE_TRANSITION(amountMode, framesMode, amount, frames) \
    SC_ENCODE(0x6d, SC_MODES(amountMode, framesMode), 0), SC_PAIR(amount, frames)
#define SC_WAIT_LOAD 0x6e000000U

/* Backgrounds and sprites skip the last word of a static position command. */
#define SC_BACKGROUND(mode, index, backgrounds) \
    SC_ENCODE(0x70, mode, index), SC_ADDRESS(backgrounds)
#define SC_BACKGROUND_AT(mode, index, backgrounds, tileOffset, paletteOffset) \
    SC_ENCODE(0x71, mode, index), SC_ADDRESS(backgrounds), (tileOffset), (paletteOffset)
#define SC_BG_OFFSETS(tileOffset, paletteOffset) 0x72000000U, (tileOffset), (paletteOffset)
#define SC_UNLOAD_BACKGROUND 0x73000000U
#define SC_BG_LAYER(mode, layer) SC_ENCODE(0x74, mode, layer)
#define SC_SHOW_BG(mode, visible) SC_ENCODE(0x75, mode, visible)
#define SC_BG_POSITION(mode, x, y) SC_VECTOR(0x76, mode, 0, x, y, 0)
#define SC_BG_MOVE(mode, playback, frames, x, y, z) SC_MOTION(0x77, mode, playback, frames, x, y, z)
#define SC_BG_PRIORITY(mode, priority) SC_ENCODE(0x78, mode, priority)

#define SC_SPRITE(mode, index, sprites) SC_ENCODE(0x80, mode, index), SC_ADDRESS(sprites)
#define SC_SPRITE_AT(mode, index, sprites, tileOffset, paletteOffset) \
    SC_ENCODE(0x81, mode, index), SC_ADDRESS(sprites), (tileOffset), (paletteOffset)
#define SC_ANIMATED_SPRITE(mode, index, animations) \
    SC_ENCODE(0x82, mode, index), SC_ADDRESS(animations)
#define SC_ANIMATED_SPRITE_AT(mode, index, animations, tileOffset, paletteOffset) \
    SC_ENCODE(0x83, mode, index), SC_ADDRESS(animations), (tileOffset), (paletteOffset)
#define SC_SHARED_ANIMATION(mode, index, animations, source) \
    SC_ENCODE(0x84, mode, index), SC_ADDRESS(animations), (u16)(source)
#define SC_SPRITE_OFFSETS(tileOffset, paletteOffset) \
    0x85000000U, (tileOffset), (paletteOffset)
#define SC_UNLOAD_SPRITE 0x86000000U
#define SC_SCREEN(mode, screen) SC_ENCODE(0x87, mode, screen)
#define SC_SHOW_SPRITE(mode, visible) SC_ENCODE(0x88, mode, visible)
#define SC_SPRITE_POSITION(mode, x, y) SC_VECTOR(0x89, mode, 0, x, y, 0)
#define SC_MOVE_SPRITE(mode, playback, frames, x, y, z) \
    SC_MOTION(0x8a, mode, playback, frames, x, y, z)
#define SC_SPRITE_ORDER(mode, priority, order) SC_ENCODE(0x8b, mode, 0), SC_PAIR(priority, order)
#define SC_SPRITE_BLEND(mode, on) SC_ENCODE(0x8c, mode, on)
#define SC_HIDE_WHILE_LOADING(mode, on) SC_ENCODE(0x8d, mode, on)
/* Script_TickCellAnimations advances a cell if hold is zero and repeats it if flags & 1. */
#define SC_CELL_PLAYBACK(indexMode, frameMode, hold, flags, index, frame) \
    SC_ENCODE(0x8e, SC_MODES(indexMode, frameMode), 0), SC_PAIR(hold, flags), SC_PAIR(index, frame)
#define SC_ANIMATION_MASK(indexMode, onMode, index, on) \
    SC_INDEXED(0x8f, indexMode, onMode, index, on)
#define SC_SPRITE_FRAME(mode, frame) SC_ENCODE(0x90, mode, frame)

/* Screen effects */
#define SC_FADE_BRIGHTNESS_EFFECT(mode, playback, frames, main, sub, z) \
    SC_MOTION(0xa0, mode, playback, frames, main, sub, z)
#define SC_OPEN_WINDOW(mode, window) SC_ENCODE(0xa1, mode, window)
#define SC_CLOSE_WINDOW 0xa2000000U
#define SC_SET_WINDOW(mode, x1, y1, x2, y2) \
    SC_ENCODE(0xa3, mode, 0), SC_PAIR(x1, y1), SC_PAIR(x2, y2)
#define SC_MOVE_WINDOW_START(mode, playback, frames, x, y, z) \
    SC_MOTION(0xa4, mode, playback, frames, x, y, z)
#define SC_MOVE_WINDOW_END(mode, playback, frames, x, y, z) \
    SC_MOTION(0xa5, mode, playback, frames, x, y, z)
#define SC_INSIDE(mode, planes) SC_ENCODE(0xa6, mode, planes)
#define SC_OUTSIDE(mode, planes) SC_ENCODE(0xa7, mode, planes)
#define SC_BLEND(mode, playback, frames, first, second, brightness) \
    SC_MOTION(0xa8, mode, playback, frames, first, second, brightness)
#define SC_BLEND_PLANES(mode, engine, first, second) \
    SC_ENCODE(0xa9, mode, engine), SC_PAIR(first, second)
#define SC_BLEND_TYPE(mode, type) SC_ENCODE(0xaa, mode, type)

#endif /* GAME_SCRIPT_COMMANDS_H_ */
