/* Overlay 2 duel labels. */
#ifndef GAME_OV002_DUEL_LABELS_H_
#define GAME_OV002_DUEL_LABELS_H_

#include "types.h"

extern char gOv002_Duel_Slots[];
extern char gOv002_Duel_Hand[];
extern char gOv002_Duel_Deck[];
extern char gOv002_Duel_ExtraDeck[];
extern char gOv002_Duel_Grave[];
extern char gOv002_Duel_RemovedCards[];
extern char gOv002_Duel_Player1Monsters[];
/* AI_STATE.attackScores, reached through its own label. */
extern int gOv002_AiState_AttackScores[];
extern char gOv002_Duel_RemovedCounts[];
/* faceUp of the first player's field zone */
extern char gOv002_Duel_FieldZoneFaceUp[];
/* flags of the first player's Field Spell Zone */
extern char gOv002_Duel_FieldZoneFlags[];
extern char gSharedState_DuelInfo[];
extern char gOv002_Duel_FailedDraw[];
extern char gOv002_DuelInfo_ExtraDeckCount[];
/* Saved target copies. */
extern u32 gOv002_SavedTargetCopies[];
/* Saved record counts. */
extern u32 gOv002_SavedTargetCounts[];
extern char gOv002_Duel_PlayerEffectHead[];
/* FUSION.materialCodes */
extern int gOv002_FusionMaterials[];
extern int gOv002_Duel_Phase;
/* the counter of the first player's field spell zone */
extern char gOv002_Duel_FieldZoneCounter[];
extern u16 gOv002_LinkBuffer_Payload[];
/* These labels are one element before the arrays. Count is one-based here. */
extern u8 gOv002_Chain_EventsOneBased[];
extern u32 gOv002_Chain_EventDetailsOneBased[];
/* sides[0].packed of the battle */
extern char gOv002_BattleSides_CardCopy[];
/* BATTLE.sides[0].slot */
extern int gOv002_BattleSides_Slot[];
extern u16 gOv002_Summon_List[];
/* Interior label at SUMMON.refs. */
extern u16 gOv002_Selection_TributeCopies[];
extern int gOv002_Duel_DuelKind;

#endif
