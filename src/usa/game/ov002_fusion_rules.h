/* Check materials and actions for Fusion and Ritual Summons. */
#ifndef GAME_OV002_FUSION_RULES_H_
#define GAME_OV002_FUSION_RULES_H_

#include "ov002_card_word.h"
#include "ov002_effect.h"

int Ov002_CanCompleteRitualLevels(int *levels, int last, int remaining, int limit);
int Ov002_CanFuseFromDeck(int player, int fusionId);
int Ov002_CanFuseFromFieldOrGrave(int player, int fusionId);
int Ov002_CanFuseFromHandOrField(int player, int fusionId);
int Ov002_CanPerformRitualSummon(Ov002Effect *request, int ritualIndex);
int Ov002_CardMatchesFusionRequirement(int requirement, int cardId);
int Ov002_CheckFusionMaterialArray(int fusionId, int materialCount, Ov002CardWord *cards);
void *Ov002_FindHandOrFieldFusionMaterial(int a);
int Ov002_GetDeckFusionMaterialAction(int player, int area, int index);
int Ov002_GetFieldOrGraveFusionAction(int player, int area, int index);
int Ov002_GetHandOrFieldFusionAction(int player, int area, int index);
int Ov002_GetOwnFusionMaterialAction(int player, int area, int index);
int Ov002_GetRemainingRitualLevel(void);
int Ov002_MatchFusionMaterialCard(int cardId, int use);
int Ov002_MatchFusionMaterialSlot(int player, int slot, int use);
int Ov002_SlotMatchesFusionRequirement(int requirement, int player, int slot);

#endif /* GAME_OV002_FUSION_RULES_H_ */
