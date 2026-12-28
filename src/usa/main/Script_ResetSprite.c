#include "../game/script_objects.h"

extern int Script_QueueSpriteLoad(ScriptSprite *sprite);

int Script_ResetSprite(ScriptSprite *sprite, ScriptSpriteData *data) {
    ScriptObjectState save = sprite->state;
    short screen = sprite->screen;

    Fill32(0, sprite, sizeof(*sprite));
    sprite->state = save;
    sprite->screen = screen;
    sprite->still.data = *data;
    sprite->pos = data->pos;
    sprite->visible = 1;
    sprite->isStill = 1;
    sprite->active = 1;
    sprite->motion.slot = -1;
    sprite->motion.active = 0;
    if (sprite->screen == 0) {
        volatile u32 *r = &REG_DISPCNT;
        u32 planes = (*r & PLANES_MASK) >> 8;

        *r = (*r & ~PLANES_MASK) | PLANES(planes | PLANE_OBJ);
    } else {
        volatile u32 *r = &REG_DB_DISPCNT;
        u32 planes = (*r & PLANES_MASK) >> 8;

        *r = (*r & ~PLANES_MASK) | PLANES(planes | PLANE_OBJ);
    }
    GraphicsLoad_Init(&sprite->still.load);
    sprite->still.load.layer = (unsigned short)(sprite->screen == 0 ? LAYER_OBJ : LAYER_DB_OBJ);
    sprite->still.load.tileOffset = (data->flags & 4) ? -1 : data->pictureOffset;
    sprite->still.load.paletteOffset = (data->flags & 8) ? -1 : (short)data->paletteOffset;
    sprite->still.load.useExtendedPalette = (unsigned short)(data->colourMode == 1 ? 1 : 0);
    Script_QueueSpriteLoad(sprite);
    return 1;
}
