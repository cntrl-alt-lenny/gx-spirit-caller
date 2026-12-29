#include "../game/object3d.h"
#include <nitro/mi.h>

/* The offsets count from the start of the file. */
typedef struct NodeAnimationFile {
    char pad00[0x18];
    int frameCount;
    int unk1c;
    int scaleOffset;                /* 0x20 */
    int unk24;
    int rotationOffset;             /* 0x28 */
    int unk2c;
    int translationOffset;          /* 0x30 */
    int unk34;
    int trackOffset;                /* 0x38 */
} NodeAnimationFile;

/* The movement of a model's nodes; the values stay in the file. */
NodeAnimation *Object3d_CreateNodeAnimation(NodeAnimationFile *file) {
    NodeAnimation *animation = Memory_AllocForGroup(sizeof(NodeAnimation), 4, 0);

    if (animation) {
        Fill32(0, animation, sizeof(NodeAnimation));
        animation->frameCount = file->frameCount;
        animation->scales = (int *)((char *)file + file->scaleOffset);
        animation->rotations = (int *)((char *)file + file->rotationOffset);
        animation->translations = (int *)((char *)file + file->translationOffset);
        animation->unk10 = file->unk34;
        animation->tracks = (NodeTrack *)((char *)file + file->trackOffset);
    }
    return animation;
}
