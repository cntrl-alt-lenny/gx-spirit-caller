#include <runtime/stdio.h>

#include "../game/script_objects.h"

extern void Task_Invoke(void *block);
extern void *Object3d_LoadFile(const char *path);
extern int Object3d_FreeNodeAnimation(void *block);
extern int Object3d_FreeMatrixTracks(MatrixTracks *tracks);
struct NodeAnimationFile;
struct MatrixTrackFile;
extern NodeAnimation *Object3d_CreateNodeAnimation(struct NodeAnimationFile *file);
extern MatrixTracks *Object3d_CreateMatrixTracks(struct MatrixTrackFile *file);
extern int Object3d_SetNodeAnimationMode(Object3d *object, int mode, u32 value, int flag);
extern int Object3d_SetMatrixAnimationMode(Object3d *object, u32 mode, u32 value, int flag);
extern int Archive_GetFileAddress(int path);
extern int Archive_Unmount(void *archive);
extern int Archive_MountImage(MountedArchive *archive, const char *name, struct NarcHeader *file);
extern const char gScriptModelArchiveName[];      /* "ARC" */
extern const char gModelPathFormat[];      /* "ARC:/%s" */

/* Gives the 3D object the node and matrix animations (flags: ANIMATE_*) of an archive: the one
 * of data, kept in the given slot, or for a slot of -1 the model's own. A model that uses
 * another's files takes the one in that model's slot. An archive already in a slot from 0 up is
 * freed first, also in a model that borrows its files. */
int Script_LoadModelAnimation(ScriptModel *model, int slot, u32 flags,
    const ScriptModelData *data) {
    ScriptModelResources *resources = &model->resources;
    MountedArchive archive;
    char name[0x20];
    void *file;

    slot = (signed char)slot;
    if (slot >= 0 && resources->animationFiles[slot] != 0) {
        Task_Invoke(resources->animationFiles[slot]);
        resources->animationFiles[slot] = 0;
    }
    if (resources->borrowed) {
        ScriptModel *source = Script_FindObject(Script_GetCurrent(), OBJECT_3D, resources->source);

        /* the pointer starts at slot 0, so slot -1 is resources.file */
        file = (source->resources.slotFiles + 1)[slot];
        (resources->slotFiles + 1)[slot] = file;
    } else if (slot < 0) {
        file = resources->file;
    } else {
        file = Object3d_LoadFile(data->archive);
        resources->animationFiles[slot] = file;
    }
    if (Archive_MountImage(&archive, gScriptModelArchiveName, file) == 0) {
        return 0;
    }
    if ((flags & ANIMATE_NODES) &&
        (resources->object->nodeAnimation == 0 || !(flags & ANIMATE_KEEP))) {
        if (resources->object->nodeAnimation != 0) {
            Object3d_FreeNodeAnimation(resources->object->nodeAnimation);
            resources->object->nodeAnimation = 0;
            resources->animations &= ~ANIMATE_NODES;
        }
        if (data->nodeAnimation != 0) {
            sprintf(name, gModelPathFormat, data->nodeAnimation);
            resources->object->nodeAnimation =
                Object3d_CreateNodeAnimation(
                    (struct NodeAnimationFile *)Archive_GetFileAddress((int)name));
            resources->animations |= ANIMATE_NODES;
            Object3d_SetNodeAnimationMode(resources->object, 0, 0, 1);
            Object3d_SetNodeAnimationMode(resources->object, 1, 0, 1);
        }
    }
    if ((flags & ANIMATE_MATRICES) &&
        (resources->object->matrixTracks == 0 || !(flags & ANIMATE_KEEP))) {
        if (resources->object->matrixTracks != 0) {
            Object3d_FreeMatrixTracks(resources->object->matrixTracks);
            resources->object->matrixTracks = 0;
            resources->animations &= ~ANIMATE_MATRICES;
        }
        if (data->matrixAnimation != 0) {
            sprintf(name, gModelPathFormat, data->matrixAnimation);
            resources->object->matrixTracks =
                Object3d_CreateMatrixTracks(
                    (struct MatrixTrackFile *)Archive_GetFileAddress((int)name));
            resources->animations |= ANIMATE_MATRICES;
            Object3d_SetMatrixAnimationMode(resources->object, 0, 0, 1);
            Object3d_SetMatrixAnimationMode(resources->object, 1, 0, 1);
        }
    }
    Archive_Unmount(&archive);
    return 1;
}
