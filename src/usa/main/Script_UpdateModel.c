#include "../game/script_objects.h"

enum {
    MODEL_SET_MESH = 0x40,
    MODEL_SET_MESH_AT,          /* with its texture and palette addresses moved */
    MODEL_LOAD,
    MODEL_LOAD_SHARED,          /* with another model's files, or hung from another */
    MODEL_UNLOAD,
    MODEL_SHOW,
    MODEL_SET_POSITION,
    MODEL_MOVE,
    MODEL_ROTATE,
    MODEL_SCALE,
    MODEL_FADE,
    MODEL_SHAKE,
    MODEL_FADE_BRIGHTNESS,
    MODEL_SET_PALETTE_BRIGHTNESS,       /* of one palette; a negative number: put it back */
    MODEL_SET_TEXTURE_FILE = 0x4e,      /* 0x4e also loads backgrounds and sprites */
    MODEL_SET_VERTICES,
    MODEL_SET_TEXCOORDS,
    MODEL_SET_BILLBOARD,
    MODEL_SET_UNSCALED,
    MODEL_SET_FLAG5,
    MODEL_SET_FLAG6,
    MODEL_SET_DEPTH_UPDATE,
    MODEL_SET_HIDE_WHILE_BUSY,
    MODEL_SET_LIGHTS,
    MODEL_SET_FLAG9,
    MODEL_SHOW_NODES,
    MODEL_ENABLE_MATERIALS,
    MODEL_SET_ALPHA_SCALE,
    MODEL_SET_ZERO_ALPHA,
    MODEL_SET_MATERIAL_LIGHTS,
    MODEL_SET_TEXTURE_MATRIX,
    MODEL_SET_ANIMATION_MODES,
    MODEL_LOAD_ANIMATION,
    MODEL_UNLOAD_ANIMATION,
    MODEL_DESCRIBE_TEXTURE,     /* for MODEL_SET_TEXTURE */
    MODEL_SET_TEXTURE,
    MODEL_SET_PALETTE,
    MODEL_SKIP_TEXTURE,
    MODEL_SKIP_PALETTE,
    MODEL_MOVE_TEXTURE,
    MODEL_MOVE_PALETTE,
    MODEL_SET_ID_RANGES,
    MODEL_SET_ID,
    MODEL_WAIT = 0x6e
};

/* Where MODEL_SET_TEXTURE_FILE takes the name from. */
enum { NAME_IN_COMMAND, NAME_FROM_LIST, NAME_FROM_PATHS };

extern int Object3d_SetTextureOverride(Object3d *object, int index, int address,
    ModelTexture *texture);
extern int Object3d_RequestTextureMove(Object3d *object, int index, u32 address, int mode);
extern int Object3d_SetPaletteOverride(Object3d *object, int index, int address);
extern int Object3d_RequestPaletteMove(Object3d *object, int index, u32 address, int mode);
extern int Object3d_AdjustPaletteBrightness(Object3d *object, int index, int amount);
extern int Object3d_DiscardPaletteBackup(Object3d *object);
extern int Object3d_SetNodeVisibilityMask(Object3d *object, int bit, int enabled);
extern int Object3d_SetMaterialEnableMask(Object3d *object, int bit, int enabled);
extern int Object3d_SetAlphaScaleMask(Object3d *object, int bit, int enabled);
extern int Object3d_SetZeroAlphaMask(Object3d *object, int bit, int enabled);
extern int Object3d_SetMaterialLights(Object3d *object, int index, u32 flags);
extern int Object3d_SetTextureMatrixOverride(Object3d *object, int index, int value);

extern int gTextureSizeTexels[];            /* texture sizes in pixels, by their code */

/* The value of an operand: word & 0xffff, or a half of a later word, read as mode says. */
#define OPERAND(mode, half) ScriptObject_ReadOperand(&model->state, mode, (u16)(half))
/* The two operands of the commands that have a mode for each. */
#define FIRST() OPERAND(FIRST_MODE(word), word)
#define SECOND() OPERAND(SECOND_MODE(*model->state.pc), model->state.pc[1])

int Script_UpdateModel(ScriptModel *model) {
    /* The original reaches the texture from the pool, not by its own label. */
    ScriptModelState *models = (ScriptModelState *)&gScriptModelPool;
    int stop = 0;
    u32 *start = model->state.pc;
    u32 word;

    while (!stop && !ScriptObject_RunCommand(&model->state)) {
        word = *model->state.pc;
        switch (COMMAND(word)) {
        case MODEL_SET_MESH: {
            int n = OPERAND(OPERAND_MODE(word), word);

            Script_ResetModel(model, &((ScriptMeshData *)model->state.pc[1])[n]);
            model->state.pc += 2;
            break;
        }
        case MODEL_SET_MESH_AT: {
            int n = OPERAND(OPERAND_MODE(word), word);
            int palette = model->state.pc[3], texture = model->state.pc[2];
            ScriptMeshData mesh = ((ScriptMeshData *)model->state.pc[1])[n];

            if (texture != SCRIPT_KEEP) {
                mesh.textureAddress += texture;
            }
            if (palette != SCRIPT_KEEP) {
                mesh.paletteAddress += palette;
            }
            Script_ResetModel(model, &mesh);
            model->state.pc += 4;
            break;
        }
        case MODEL_LOAD: {
            int n = OPERAND(OPERAND_MODE(word), word);
            ScriptModelData *data = (ScriptModelData *)model->state.pc[1];

            Script_LoadModel(model, &data[n], -1, -1);
            model->state.pc += 2;
            break;
        }
        case MODEL_LOAD_SHARED: {
            int n = OPERAND(OPERAND_MODE(word), word);
            ScriptModelData *data = (ScriptModelData *)model->state.pc[1];
            u32 others = model->state.pc[2];    /* source, then parent */

            Script_LoadModel(model, &data[n], (short)others, (short)(others >> 16));
            model->state.pc += 3;
            break;
        }
        case MODEL_UNLOAD:
            if (model->isMesh) {
                if (model->loading) {
                    ScriptLoadCancel cancel;

                    cancel.match = 0;
                    cancel.owner = model;
                    cancel.parts = CANCEL_CALLBACK;
                    LoadQueue_CancelParts(&cancel);
                }
                Script_FreeModelMotions(model);
                model->state.pc++;
            } else {
                if (model->resources.object && model->resources.object->uploading) {
                    stop = 1;
                } else {
                    Script_FreeModelResources(model);
                    model->state.pc++;
                }
            }
            break;
        case MODEL_SHOW:
            model->visible = (u16)OPERAND(OPERAND_MODE(word), word);
            model->state.pc++;
            break;
        case MODEL_SET_POSITION: {
            ScriptVec *pos = &model->pos;

            pos->x = (short)OPERAND(OPERAND_MODE(word), model->state.pc[1]) << 4;
            pos->y = (short)OPERAND(OPERAND_MODE(*model->state.pc), model->state.pc[1] >> 16) << 4;
            pos->z = (short)OPERAND(OPERAND_MODE(*model->state.pc), model->state.pc[2]) << 4;
            model->posMotion.from = *pos;
            model->state.pc += 3;
            break;
        }
        case MODEL_MOVE:
            if (Script_RunMotionCommand(&model->state, &model->posMotion, &model->pos)) {
                stop = 1;
            }
            break;
        case MODEL_ROTATE:
            if (Script_RunMotionCommand(&model->state, &model->rotMotion, &model->rot)) {
                stop = 1;
            }
            break;
        case MODEL_SCALE:
            if (Script_RunMotionCommand(&model->state, &model->scaleMotion, &model->scale)) {
                stop = 1;
            }
            break;
        case MODEL_FADE:
            if (Script_RunMotionCommand(&model->state, &model->alphaMotion, &model->alpha)) {
                stop = 1;
            }
            break;
        case MODEL_SHAKE:
            model->shakeMotion.kind = MOTION_SHAKE;
            if (Script_RunMotionCommand(&model->state, &model->shakeMotion, &model->shake)) {
                stop = 1;
            }
            break;
        case MODEL_FADE_BRIGHTNESS:
            if (Script_RunMotionCommand(&model->state, &model->brightnessMotion,
                &model->brightness)) {
                stop = 1;
            }
            break;
        case MODEL_SET_PALETTE_BRIGHTNESS: {
            int n = (short)FIRST();

            if (!model->isMesh) {
                if (n >= 0) {
                    int amount = (short)SECOND();

                    Object3d_AdjustPaletteBrightness(model->resources.object, n, amount);
                } else {
                    Object3d_DiscardPaletteBackup(model->resources.object);
                }
            }
            model->state.pc += 2;
            break;
        }
        case MODEL_SET_TEXTURE_FILE:
            switch ((word >> 16) & 15) {
            case NAME_IN_COMMAND:
                model->mesh.texture = (const char *)model->state.pc[1];
                model->state.pc += 2;
                break;
            case NAME_FROM_LIST: {
                int n = FIRST();

                model->mesh.texture = ((const char **)model->state.pc[1])[n];
                model->state.pc += 2;
                break;
            }
            case NAME_FROM_PATHS:
                model->mesh.texture = Script_GetSharedHandle(FIRST());
                model->state.pc++;
                break;
            }
            Script_QueueModelLoad(model);
            break;
        case MODEL_SET_VERTICES: {
            int n = OPERAND(OPERAND_MODE(word), word);

            model->mesh.vertices = ((ScriptMeshData *)model->state.pc[1])[n].vertices;
            model->state.pc += 2;
            break;
        }
        case MODEL_SET_TEXCOORDS: {
            int n = OPERAND(OPERAND_MODE(word), word);

            model->mesh.texCoords = ((ScriptMeshData *)model->state.pc[1])[n].texCoords;
            model->state.pc += 2;
            break;
        }
        case MODEL_SET_BILLBOARD:
            model->billboard = (u16)OPERAND(OPERAND_MODE(word), word);
            model->state.pc++;
            break;
        case MODEL_SET_UNSCALED:
            model->unscaled = (u16)OPERAND(OPERAND_MODE(word), word);
            model->state.pc++;
            break;
        case MODEL_SET_FLAG5:
            model->unkFlag5 = (u16)OPERAND(OPERAND_MODE(word), word);
            model->state.pc++;
            break;
        case MODEL_SET_FLAG6:
            model->unkFlag6 = (u16)OPERAND(OPERAND_MODE(word), word);
            model->state.pc++;
            break;
        case MODEL_SET_DEPTH_UPDATE:
            model->depthUpdate = (u16)OPERAND(OPERAND_MODE(word), word);
            model->state.pc++;
            break;
        case MODEL_SET_HIDE_WHILE_BUSY:
            model->hideWhileBusy = (u16)OPERAND(OPERAND_MODE(word), word);
            model->hiddenBy = model->state.pc[1];
            model->state.pc += 2;
            break;
        case MODEL_SET_LIGHTS: {
            int n = (short)FIRST();
            int on = SECOND();

            Script_SetModelLightMask(model, n, on);
            model->state.pc += 2;
            break;
        }
        case MODEL_SET_FLAG9:
            model->unkFlag9 = (u16)OPERAND(OPERAND_MODE(word), word);
            model->state.pc++;
            break;
        case MODEL_SHOW_NODES: {
            int n = (short)FIRST();
            int on = SECOND();

            Object3d_SetNodeVisibilityMask(model->resources.object, n, on);
            model->state.pc += 2;
            break;
        }
        case MODEL_ENABLE_MATERIALS: {
            int n = (short)FIRST();
            int on = SECOND();

            Object3d_SetMaterialEnableMask(model->resources.object, n, on);
            model->state.pc += 2;
            break;
        }
        case MODEL_SET_ALPHA_SCALE: {
            int n = (short)FIRST();
            int on = SECOND();

            Object3d_SetAlphaScaleMask(model->resources.object, n, on);
            model->state.pc += 2;
            break;
        }
        case MODEL_SET_ZERO_ALPHA: {
            int n = (short)FIRST();
            int on = SECOND();

            Object3d_SetZeroAlphaMask(model->resources.object, n, on);
            model->state.pc += 2;
            break;
        }
        case MODEL_SET_MATERIAL_LIGHTS: {
            int n = (short)FIRST();
            int lights = SECOND();

            Object3d_SetMaterialLights(model->resources.object, n, lights);
            model->state.pc += 2;
            break;
        }
        case MODEL_SET_TEXTURE_MATRIX: {
            int n = OPERAND(OPERAND_MODE(word), word);

            if (!model->isMesh) {
                Object3d_SetTextureMatrixOverride(model->resources.object, n, model->state.pc[1]);
            }
            model->state.pc += 2;
            break;
        }
        case MODEL_SET_ANIMATION_MODES: {
            int n = OPERAND(SECOND_MODE(word), model->state.pc[1]);

            Script_SetAnimationModes(model, (u16)*model->state.pc,
                (u16)(model->state.pc[1] >> 16), n);
            model->state.pc += 2;
            break;
        }
        case MODEL_LOAD_ANIMATION: {
            int n = OPERAND(OPERAND_MODE(word), model->state.pc[1]);
            u32 where = model->state.pc[1];

            Script_LoadModelAnimation(model, where >> 24, (where >> 16) & 255,
                &((ScriptModelData *)model->state.pc[2])[n]);
            model->state.pc += 3;
            break;
        }
        case MODEL_UNLOAD_ANIMATION:
            Script_UnloadModelAnimation(model, (signed char)(word >> 8), word & 255);
            model->state.pc++;
            break;
        case MODEL_DESCRIBE_TEXTURE: {
            int n = OPERAND(OPERAND_MODE(word), word);
            ScriptMeshData *mesh = &((ScriptMeshData *)model->state.pc[1])[n];

            models->texture.format = mesh->format;
            models->texture.width = gTextureSizeTexels[mesh->sizeS];
            models->texture.height = gTextureSizeTexels[mesh->sizeT];
            models->texture.opaque = !(mesh->textureFlags & 1);
            model->state.pc += 2;
            break;
        }
        case MODEL_SET_TEXTURE: {
            int n = OPERAND(OPERAND_MODE(word), word);

            if (!model->isMesh) {
                Object3d_SetTextureOverride(model->resources.object, n, model->state.pc[1],
                    &models->texture);
            }
            model->state.pc += 2;
            break;
        }
        case MODEL_SET_PALETTE: {
            int n = OPERAND(OPERAND_MODE(word), word);

            if (!model->isMesh) {
                Object3d_SetPaletteOverride(model->resources.object, n, model->state.pc[1]);
            }
            model->state.pc += 2;
            break;
        }
        case MODEL_SKIP_TEXTURE: {
            int n = (short)FIRST();
            int on = SECOND();

            Script_SetModelTextureSkipMask(model, n, on);
            model->state.pc += 2;
            break;
        }
        case MODEL_SKIP_PALETTE: {
            int n = (short)FIRST();
            int on = SECOND();

            Script_SetModelPaletteSkipMask(model, n, on);
            model->state.pc += 2;
            break;
        }
        case MODEL_MOVE_TEXTURE: {
            int n = OPERAND(OPERAND_MODE(word), model->state.pc[1] >> 16);

            if (!model->isMesh) {
                Object3d_RequestTextureMove(model->resources.object, n, model->state.pc[2],
                    (u16)model->state.pc[1]);
            }
            model->state.pc += 3;
            break;
        }
        case MODEL_MOVE_PALETTE: {
            int n = OPERAND(OPERAND_MODE(word), model->state.pc[1] >> 16);

            if (!model->isMesh) {
                Object3d_RequestPaletteMove(model->resources.object, n, model->state.pc[2],
                    (u16)model->state.pc[1]);
            }
            model->state.pc += 3;
            break;
        }
        case MODEL_SET_ID_RANGES: {
            int counts[3];

            counts[0] = OPERAND(OPERAND_MODE(word), model->state.pc[1]);
            counts[1] = OPERAND(OPERAND_MODE(*model->state.pc), model->state.pc[1] >> 16);
            counts[2] = OPERAND(OPERAND_MODE(*model->state.pc), model->state.pc[2]);
            Script_SetModelRanges(counts);
            model->state.pc += 3;
            break;
        }
        case MODEL_SET_ID:
            model->idMode = OPERAND(OPERAND_MODE(word), model->state.pc[1]);
            model->idOffset = OPERAND(OPERAND_MODE(*model->state.pc), model->state.pc[1] >> 16);
            model->state.pc += 2;
            break;
        case MODEL_WAIT:
            if (Script_IsModelBusy(model)) {
                stop = 1;
            } else {
                model->state.pc++;
            }
            break;
        }
        if (model->state.pc != start) {
            model->state.timer = 0;
        }
    }
    if (model->active) {
        if (model->posMotion.active) {
            Script_UpdateMotion(&model->state, &model->posMotion, &model->pos);
        }
        if (model->rotMotion.active) {
            Script_UpdateMotion(&model->state, &model->rotMotion, &model->rot);
        }
        if (model->scaleMotion.active) {
            Script_UpdateMotion(&model->state, &model->scaleMotion, &model->scale);
        }
        if (model->alphaMotion.active) {
            Script_UpdateMotion(&model->state, &model->alphaMotion, &model->alpha);
        }
        if (model->shakeMotion.active) {
            Script_UpdateMotion(&model->state, &model->shakeMotion, &model->shake);
        }
        if (model->brightnessMotion.active) {
            Script_UpdateMotion(&model->state, &model->brightnessMotion, &model->brightness);
        }
    }
    model->state.timer++;
    return 1;
}
