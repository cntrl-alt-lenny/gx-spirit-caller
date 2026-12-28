#include "../game/script_objects.h"

#include "../game/sprite_list.h"

extern int Script_SetAnimationMask(ScriptSprite *sprite, int index, int on);

int Script_LoadAnimatedSprite(ScriptSprite *sprite, ScriptAnimationData *data, int source) {
    ScriptObjectState saved;
    SpriteFiles files;
    short screen;
    ScriptSprite *other;

    saved = sprite->state;
    screen = sprite->screen;
    Fill32(0, sprite, sizeof(*sprite));
    sprite->state = saved;
    sprite->screen = screen;
    sprite->animated.data = *data;
    sprite->pos = data->pos;
    sprite->isStill = 0;
    sprite->visible = 1;
    sprite->active = 1;
    sprite->motion.slot = -1;
    sprite->motion.active = 0;
    if (sprite->screen == 0) {
        u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;

        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | ((planes | PLANE_OBJ) << 8);
    } else {
        u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | ((planes | PLANE_OBJ) << 8);
    }
    files.ncer = data->ncer;
    files.nanr = data->nanr;
    if (data->flags & 2) {
        files.ncgr = 0;
        files.nclr = 0;
    } else {
        files.ncgr = data->ncgr;
        files.nclr = data->nclr;
    }
    if (source >= 0) {
        other = Script_FindObject(Script_GetCurrent(), OBJECT_SPRITE, source);
        sprite->animated.set.animations = other->animated.set.animations;
        sprite->animated.set.cells = other->animated.set.cells;
        CellAnimation_CreateAll(sprite->animated.set.animations, sprite->animated.set.cells,
            sprite->animated.set.cellAnimations);
    } else {
        SpriteSet_Load(&sprite->animated.set.animations, &sprite->animated.set.cells,
            sprite->animated.set.cellAnimations, data->pictureOffset, data->paletteOffset,
            sprite->screen == 0 ? VRAM_2D_MAIN : VRAM_2D_SUB, &files,
            data->flags & 1, data->colourMode == 1 ? 0x200 : 0x20, sprite->animated.set.loaded);
    }
    Script_SetAnimationMask(sprite, -1, 1);
    return 1;
}
