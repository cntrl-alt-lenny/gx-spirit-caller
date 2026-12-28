#include <nitro/mi.h>
#include <runtime/stdio.h>

#include "../game/script_objects.h"

/* Shared value of the scripts: 1 when the archive could not be opened or did not fit. */
enum { SHARED_MODEL_NOT_LOADED = 28 };

extern void Task_InvokeLocked(void *block);
extern void *Object3d_LoadFile(const char *path);
extern int Object3d_CheckFileFits(const char *path);
struct NodeAnimationFile;
struct MatrixTrackFile;
struct ModelFile;
extern Model *Object3d_CreateModel(struct ModelFile *file);
extern NodeAnimation *Object3d_CreateNodeAnimation(struct NodeAnimationFile *file);
extern MatrixTracks *Object3d_CreateMatrixTracks(struct MatrixTrackFile *file);
struct ColourTrackFile;
extern ColourTracks *Object3d_CreateColourTracks(struct ColourTrackFile *file);
struct TextureTrackFile;
extern TextureTracks *Object3d_CreateTextureTracks(struct TextureTrackFile *file);
struct VisibilityTrackFile;
extern VisibilityTracks *Object3d_CreateVisibilityTracks(struct VisibilityTrackFile *file);
extern void *Object3d_AllocColourStates(int count);
extern void *Object3d_AllocMatrixStates(int count);
extern void *Object3d_AllocTextureStates(int count);
extern void *Object3d_AllocVisibilityStates(int count);
extern Object3d *Object3d_Create(Model *model);
extern Object3d *Object3d_CreateWithAnimation(Model *model, TextureTracks *animation, int mode);
extern Object3d *Object3d_CreateAnimatedChild(Model *model, Object3d *parent,
    TextureTracks *animation, int mode);
extern int Object3d_SetNodeAnimationMode(Object3d *object, int mode, u32 value, int flag);
extern int Object3d_SetMatrixAnimationMode(Object3d *object, u32 mode, u32 value, int flag);
extern int Object3d_SetColourAnimationMode(Object3d *object, u32 mode, int value, int flag);
extern int Object3d_SetTextureFrameMode(Object3d *object, u32 mode, int value, int flag);
extern int Object3d_SetVisibilityFrameMode(Object3d *object, u32 mode, int value, int flag);
extern void *Archive_GetFileAddress(const char *path);
extern int Archive_Unmount(void *archive);
extern int Archive_MountImage(MountedArchive *archive, const char *name, struct NarcHeader *file);
extern char gScriptModelArchiveName[];            /* "ARC" */
extern char gModelPathFormat[];            /* "ARC:/%s" */
extern u32 gObject3dState_TextureSkipMask;               /* textures to skip in the next model */
extern u32 gModelPaletteSkipMask;               /* palettes to skip in the next model */

/* Loads the model from its archive. source and parent are models of the current script, or -1:
 * one whose files to use, and one to hang the 3D object from. */
int Script_LoadModel(ScriptModel *model, const ScriptModelData *data, int source, int parent) {
    ScriptObjectState saved;
    MountedArchive archive;
    char path[32];
    u32 textureSkipMask, paletteSkipMask;
    int i;
    Model *resource;
    TextureTracks *textureTracks;

    saved = model->state;
    textureSkipMask = model->textureSkipMask;
    paletteSkipMask = model->paletteSkipMask;
    Fill32(0, model, sizeof(ScriptModel));
    model->state = saved;
    model->textureSkipMask = textureSkipMask;
    model->paletteSkipMask = paletteSkipMask;
    model->data = *data;
    model->pos = data->pos;
    model->rot.x = 0;
    model->rot.y = 0;
    model->rot.z = 0;
    model->scale.x = 0x1000;
    model->scale.y = 0x1000;
    model->scale.z = 0x1000;
    model->alpha.x = 31 << 4;
    model->alpha.y = 0;
    model->alpha.z = 0;
    model->idMode = MODEL_ID_ZERO;
    model->isMesh = 0;
    model->visible = 1;
    model->active = 1;
    model->unkFlag5 = 1;
    model->lightMask = 15;
    for (i = 0; i < SCRIPT_MODEL_MOTIONS; i++) {
        model->motions[i].slot = -1;
        model->motions[i].active = 0;
    }
    if (source >= 0) {
        model->resources.file = ((ScriptModel *)Script_FindObject(Script_GetCurrent(), OBJECT_3D,
            source))->resources.file;
        model->resources.source = source;
        model->resources.borrowed = 1;
    } else if (Object3d_CheckFileFits(data->archive)) {
        model->resources.file = Object3d_LoadFile(data->archive);
        model->resources.borrowed = 0;
        Script_SetSharedValue(SHARED_MODEL_NOT_LOADED, 0);
    } else {
        model->active = 0;
        Script_SetSharedValue(SHARED_MODEL_NOT_LOADED, 1);
        return 0;
    }
    if (Archive_MountImage(&archive, gScriptModelArchiveName, model->resources.file) == 0) {
        return 0;
    }
    gObject3dState_TextureSkipMask = model->textureSkipMask;
    gModelPaletteSkipMask = model->paletteSkipMask;
    sprintf(path, gModelPathFormat, data->model);
    /* A cast unlike the later ones: otherwise the address of path is kept in a register. */
    model->resources.modelFile = Archive_GetFileAddress(path);
    resource = Object3d_CreateModel(model->resources.modelFile);
    if (data->textureAnimation) {
        sprintf(path, gModelPathFormat, data->textureAnimation);
        textureTracks = Object3d_CreateTextureTracks(Archive_GetFileAddress(path));
        model->resources.animations |= ANIMATE_TEXTURES;
        if (parent >= 0) {
            model->resources.object = Object3d_CreateAnimatedChild(resource,
                Script_GetModelObject(Script_FindObject(Script_GetCurrent(), OBJECT_3D, parent)),
                textureTracks, 1);
        } else {
            model->resources.object = Object3d_CreateWithAnimation(resource, textureTracks, 1);
        }
        model->resources.object->textureStates =
            Object3d_AllocTextureStates(textureTracks->count);
        Object3d_SetTextureFrameMode(model->resources.object, 0, 0, 1);
        Object3d_SetTextureFrameMode(model->resources.object, 1, 0, 1);
    } else if (parent >= 0) {
        model->resources.object = Object3d_CreateChild(resource,
            Script_GetModelObject(Script_FindObject(Script_GetCurrent(), OBJECT_3D, parent)));
    } else {
        model->resources.object = Object3d_Create(resource);
    }
    Task_InvokeLocked(resource);
    if (data->nodeAnimation) {
        sprintf(path, gModelPathFormat, data->nodeAnimation);
        model->resources.object->nodeAnimation =
            Object3d_CreateNodeAnimation(
                Archive_GetFileAddress(path));
        model->resources.animations |= ANIMATE_NODES;
        Object3d_SetNodeAnimationMode(model->resources.object, 0, 0, 1);
        Object3d_SetNodeAnimationMode(model->resources.object, 1, 0, 1);
    }
    if (data->colourAnimation) {
        ColourTracks *tracks;

        sprintf(path, gModelPathFormat, data->colourAnimation);
        tracks = Object3d_CreateColourTracks(Archive_GetFileAddress(path));
        model->resources.object->colourTracks = tracks;
        model->resources.object->colourStates = Object3d_AllocColourStates(tracks->count);
        model->resources.animations |= ANIMATE_COLOURS;
        Object3d_SetColourAnimationMode(model->resources.object, 0, 0, 1);
        Object3d_SetColourAnimationMode(model->resources.object, 1, 0, 1);
    }
    if (data->matrixAnimation) {
        MatrixTracks *tracks;

        sprintf(path, gModelPathFormat, data->matrixAnimation);
        tracks = Object3d_CreateMatrixTracks(
            Archive_GetFileAddress(path));
        model->resources.object->matrixTracks = tracks;
        model->resources.object->matrixStates = Object3d_AllocMatrixStates(tracks->count);
        model->resources.animations |= ANIMATE_MATRICES;
        Object3d_SetMatrixAnimationMode(model->resources.object, 0, 0, 1);
        Object3d_SetMatrixAnimationMode(model->resources.object, 1, 0, 1);
    }
    if (data->visibilityAnimation) {
        VisibilityTracks *tracks;

        sprintf(path, gModelPathFormat, data->visibilityAnimation);
        tracks = Object3d_CreateVisibilityTracks(Archive_GetFileAddress(path));
        model->resources.object->visibilityTracks = tracks;
        model->resources.object->visibilityStates = Object3d_AllocVisibilityStates(tracks->count);
        model->resources.animations |= ANIMATE_VISIBILITY;
        Object3d_SetVisibilityFrameMode(model->resources.object, 0, 0, 1);
        Object3d_SetVisibilityFrameMode(model->resources.object, 1, 0, 1);
    }
    Archive_Unmount(&archive);
    return 1;
}
