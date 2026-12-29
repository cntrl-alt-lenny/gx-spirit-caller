#ifndef GAME_SCRIPT_ASSETS_H_
#define GAME_SCRIPT_ASSETS_H_

#include "../game/script_objects.h"

extern ScriptBackgroundData gStaffRollBackgrounds[];
extern const char *gEffectE0013NumberGlyphPaths[];
extern const char *gEffectE0014NumberGlyphPaths[];
extern const char *gEffectE1138DigitTexturePaths[];
extern ScriptModelData gDuelEffectSubPopupModels[];

/* Readers index the descriptors. The unexplained bytes extend to the next label. */
struct StaffRollMeshes {
    ScriptMeshData entries[7];
    u32 unexplained[3];
};
extern struct StaffRollMeshes gStaffRollPairGameMeshes;

struct StaffRollModel {
    ScriptModelData entry;
    u32 unexplained;
};
extern struct StaffRollModel gStaffRollPairGamePairMarkModel;

struct DuelMeshes {
    ScriptMeshData entries[17];
    u32 unexplained;
};
extern struct DuelMeshes gDuelEffectsMeshes;

struct FieldModels {
    ScriptModelData entries[10];
    u32 unexplained[2];
};
extern struct FieldModels gDuelFieldAndCardModels;

struct EffectMeshes {
    ScriptMeshData entries[2];
    u32 unexplained[2];
};
extern struct EffectMeshes gEffectNumberMeshes;

struct FloatAnimation {
    ScriptModelData model;
    char unexplained[4];
};
extern struct FloatAnimation gMonplaneFloatAnimation;

struct DetailModels {
    ScriptModelData entries[2];
    char unexplained[8];
};
extern struct DetailModels gDetailBaseModels;

struct PackMeshes {
    ScriptMeshData entries[7];
    char unexplained[12];
};
extern struct PackMeshes gPackMeshes;

struct PackModels {
    ScriptModelData entries[7];
    char unexplained[12];
};
extern struct PackModels gPackModels;

struct PackPictureMesh {
    ScriptMeshData entries[1];
    char unexplained[4];
};
extern struct PackPictureMesh gPackInfoMesh;

struct SharedCardModels {
    ScriptModelData entries[9];
    char unexplained[4];
};
extern struct SharedCardModels gSharedCardModels;

struct TrunkAndListAnimations {
    ScriptAnimationData entries[13];
    char unexplained[4];
};
extern struct TrunkAndListAnimations gTrunkAndListAnimations;

extern ScriptBackgroundData gTrunkBackgrounds[];
extern ScriptSpriteData gTrunkSprites[];
extern ScriptModelData gEffectModelData[];
extern ScriptModelData gMonplaneModels[];
extern ScriptModelData gMonplaneGuardModels[];
extern ScriptModelData gDuelModelData[];
extern ScriptModelData gFMagicModelData[];
extern ScriptMeshData gDuelEffectSubMeshes[];
extern ScriptModelData gDuelResultModelData[];
extern ScriptSpriteData gRecipeListSprites[];

#endif
