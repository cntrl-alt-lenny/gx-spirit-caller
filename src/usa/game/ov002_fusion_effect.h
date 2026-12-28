#ifndef GAME_OV002_FUSION_EFFECT_H_
#define GAME_OV002_FUSION_EFFECT_H_

#include "ov002_effect.h"
#include "ov002_effect_choices.h"

/* Selection counts ambiguous matches and tracks outstanding material codes.
 * Step 0x64 reuses those words for total attack and the material index in each slot. */
typedef struct {
    char pad0[0x494];
    u32 start;
    u16 copies[128];
    char pad598[0x10];
    int step;
    union { char pad5ac[0xf0]; int summonSlot; };
    int fusionId;                   /* 0x69c */
    int fusionCopy;
    u32 required;
    union { int ambiguousMatches, totalAttack; };
    u32 index;                      /* number chosen, then next material to move */
    union { int unk6b0, blockSubstitutes; };
    union { int materialCodes[MONSTER_SLOTS], materialBySlot[MONSTER_SLOTS]; };
} Ov002FusionState;

/* Directly addressing this view keeps the original material loop. */
extern Ov002FusionState gOv002_Chain;
#define FUSION gOv002_Chain

int Ov002_GetFusionMaterialCount(int fusionId); /* number of materials */
void Ov002_LoadFusionRequirements(void);
int Ov002_MatchFusionMaterialCard(int cardId, int use);
int Ov002_MatchFusionMaterialSlot(int player, int slot, int use);

#endif /* GAME_OV002_FUSION_EFFECT_H_ */
