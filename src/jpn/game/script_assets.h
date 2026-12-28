#ifndef GAME_SCRIPT_ASSETS_H_
#define GAME_SCRIPT_ASSETS_H_

#include "../game/script_objects.h"

extern ScriptModelData data_020e50b0[];

/* Readers index the descriptors. The unexplained bytes extend to the next label. */
struct StaffRollMeshes {
    ScriptMeshData entries[7];
    u32 unexplained[3];
};
extern struct StaffRollMeshes data_020c6d00;

struct StaffRollModel {
    ScriptModelData entry;
    u32 unexplained;
};
extern struct StaffRollModel data_020c6eb0;

struct DuelMeshes {
    ScriptMeshData entries[17];
    u32 unexplained;
};
extern struct DuelMeshes data_020cdc50;

struct FieldModels {
    ScriptModelData entries[10];
    u32 unexplained[2];
};
extern struct FieldModels data_020ce0e0;

struct EffectMeshes {
    ScriptMeshData entries[2];
    u32 unexplained[2];
};

struct FloatAnimation {
    ScriptModelData model;
    char unexplained[4];
};
extern struct FloatAnimation data_020f78f0;

struct DetailModels {
    ScriptModelData entries[2];
    char unexplained[8];
};
extern struct DetailModels data_020f7d90;

struct PackMeshes {
    ScriptMeshData entries[7];
    char unexplained[12];
};
extern struct PackMeshes data_020f7f00;

struct PackModels {
    ScriptModelData entries[7];
    char unexplained[12];
};
extern struct PackModels data_020f82c0;

struct PackPictureMesh {
    ScriptMeshData entries[1];
    char unexplained[4];
};
extern struct PackPictureMesh data_020fa000;

struct SharedCardModels {
    ScriptModelData entries[9];
    char unexplained[4];
};
extern struct SharedCardModels data_020fa1e0;

struct TrunkAndListAnimations {
    ScriptAnimationData entries[13];
    char unexplained[4];
};
extern struct TrunkAndListAnimations data_020fb2a0;

#endif
