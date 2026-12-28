#ifndef GAME_SCRIPT_ASSETS_H_
#define GAME_SCRIPT_ASSETS_H_

#include "game/script_objects.h"

extern ScriptBackgroundData data_020c70e0[];
extern const char *data_020cfce0[];
extern const char *data_020d0450[];
extern const char *data_020d5240[];
extern ScriptModelData data_020e5190[];

/* Readers index the descriptors. The unexplained bytes extend to the next label. */
struct StaffRollMeshes {
    ScriptMeshData entries[7];
    u32 unexplained[3];
};
extern struct StaffRollMeshes data_020c6de0;

struct StaffRollModel {
    ScriptModelData entry;
    u32 unexplained;
};
extern struct StaffRollModel data_020c6f90;

struct DuelMeshes {
    ScriptMeshData entries[17];
    u32 unexplained;
};
extern struct DuelMeshes data_020cdd30;

struct FieldModels {
    ScriptModelData entries[10];
    u32 unexplained[2];
};
extern struct FieldModels data_020ce1c0;

struct EffectMeshes {
    ScriptMeshData entries[2];
    u32 unexplained[2];
};
extern struct EffectMeshes data_020d6a00;

struct FloatAnimation {
    ScriptModelData model;
    char unexplained[4];
};
extern struct FloatAnimation data_020f79d0;

struct DetailModels {
    ScriptModelData entries[2];
    char unexplained[8];
};
extern struct DetailModels data_020f7e70;

struct PackMeshes {
    ScriptMeshData entries[7];
    char unexplained[12];
};
extern struct PackMeshes data_020f7fe0;

struct PackModels {
    ScriptModelData entries[7];
    char unexplained[12];
};
extern struct PackModels data_020f83a0;

struct PackPictureMesh {
    ScriptMeshData entries[1];
    char unexplained[4];
};
extern struct PackPictureMesh data_020fa0e0;

struct SharedCardModels {
    ScriptModelData entries[9];
    char unexplained[4];
};
extern struct SharedCardModels data_020fa2c0;

struct TrunkAndListAnimations {
    ScriptAnimationData entries[13];
    char unexplained[4];
};
extern struct TrunkAndListAnimations data_020fb380;

#endif
