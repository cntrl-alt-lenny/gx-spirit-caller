/* Overlay 2 values. */
#ifndef GAME_OV002_VALUES_H_
#define GAME_OV002_VALUES_H_

extern short gOv002_AttackSoundTicksAt0And9[];
extern short gOv002_AttackSoundTicksAt0And9And17[];
extern short gOv002_AttackSoundTicksAt0And7And16And24[];
extern short gOv002_AttackSoundTicksAt0And16[];
extern short gOv002_AttackSoundTicksAt0And16And32[];
extern short gOv002_AttackSoundTicksAt0And13And26And39[];
extern short gOv002_AttackSoundTicksAt0And6[];
extern short gOv002_AttackSoundTicksAt0And10[];
enum { AI_ATTACK_REPLY_CARDS = 61, AI_DAMAGE_STEP_REPLY_CARDS = 23 };
extern const unsigned short gOv002_AiAttackReplyCardIds[AI_ATTACK_REPLY_CARDS];
extern const unsigned short gOv002_AiDamageStepReplyCards[AI_DAMAGE_STEP_REPLY_CARDS];
extern unsigned short gOv002_AiExchangeCardPriority[26];
extern const int gOv002_DestinyBoardCardIds[5];
extern const unsigned int gOv002_HandCardY[2];
extern const int gOv002_PhaseBarHeights[6];
extern const unsigned int gOv002_EndPhaseDestroyCardIds[2];
extern const int gOv002_ValkyrionTributeFilterIds[3];
extern const int gOv002_FieldRowStartX[2];
extern const int gOv002_SlotBaseY[4];
extern const unsigned short gOv002_DuelBonusCardIds[44];
extern const short gOv002_FieldSpellTypeModifiers[6][24];
extern const int gOv002_HandScrolledBaseX[2];
extern const int gOv002_PileColumnX[2];
extern const int gOv002_PileBaseY[2];
extern const int gOv002_PileFieldAndGraveOffsetY[2];
/* The area next to each one, for the local player's half. gOv002_AreaInFront goes upwards. */
extern const signed char gOv002_AreaInFront[16];
extern const signed char gOv002_CursorDownAreas[16];
extern const signed char gOv002_BoardCursorMovesRight[16];
extern const signed char gOv002_CursorLeftAreas[16];
/* x of the two scroll arrows */
extern const int gOv002_HandArrowX[2];
extern int gOv002_PortraitExpressionLetters[];
extern signed char gOv002_LooksPortraitPathFormat[32];
extern signed char gOv002_DuelistPortraitPathFormat[32];
extern signed char gOv002_FallbackPortraitPath[28];
extern signed char gOv002_ResultWinSuffix[4];
extern signed char gOv002_ResultLoseSuffix[8];
extern signed char gOv002_PuzzleResultPathFormat[32];
extern signed char gOv002_ResultDrawSuffix[8];
extern signed char gOv002_MatchResultPathFormat[32];
extern signed char gOv002_StatusPhasePathFormat[32];
extern signed char gOv002_SmallPhasePathFormat[32];
extern int gOv002_MiniMonsterFrameOrder3[];
extern int gOv002_MelchidFrameSequence[];
extern int gOv002_MiniMonsterDefaultFrames[];
/* "[END]" */
extern unsigned char gOv002_PuzzleEndMark[8];
/* "TurnPlayer" */
extern unsigned char gOv002_PuzzleKeyTurnPlayer[12];
/* "PlayerLP" */
extern unsigned char gOv002_PuzzlePlayerLpKey[12];
/* "Phase" */
extern unsigned char gOv002_PuzzlePhaseKey[8];
/* "CardIn" */
extern unsigned char gOv002_PuzzleCardKey[8];
/* "=" */
extern unsigned char gOv002_PuzzleEqualsSign[4];
/* "_Face" */
extern unsigned char gOv002_PuzzleFaceKey[8];
/* "_Turn" */
extern unsigned char gOv002_PuzzleKeyTurnSuffix[8];
/* "_Param" */
extern unsigned char gOv002_PuzzleParamKey[8];
/* "EquipAct" */
extern unsigned char gOv002_PuzzleEquipActKey[12];
/* "SrcPlayer" */
extern unsigned char gOv002_PuzzleSrcPlayerKey[12];
/* "SrcLocate" */
extern unsigned char gOv002_PuzzleSourceLocationKey[12];
/* "SrcCardID" */
extern unsigned char gOv002_PuzzleSrcCardIdKey[12];
/* "DstPlayer" */
extern unsigned char gOv002_PuzzleDstPlayerKey[12];
/* "DstLocate" */
extern unsigned char gOv002_PuzzleKeyDstLocate[12];
/* "Type" */
extern unsigned char gOv002_PuzzleEffectTypeKey[8];
/* "ONLYINTURN" */
extern unsigned char gOv002_PuzzleOnlyInTurnType[12];
/* "ONLYFACETURN" */
extern unsigned char gOv002_PuzzleOnlyFaceTurnKey[16];
/* "ONLYFACE" */
extern unsigned char gOv002_PuzzleTypeOnlyFace[12];
/* "FOREVER" */
extern unsigned char gOv002_PuzzleTypeForever[8];
/* "PERMANENT" */
extern unsigned char gOv002_PuzzlePermanentValue[12];
/* "DURINGFACE" */
extern unsigned char gOv002_PuzzleDuringFaceKey[12];
/* "EQUIPMENT" */
extern unsigned char gOv002_PuzzleEquipmentTypeName[12];
/* "UNION" */
extern unsigned char gOv002_PuzzleUnionType[8];
/* "CAPTURED" */
extern unsigned char gOv002_PuzzleTypeCaptured[12];
/* Latest placement serial for each position rule and player. */
typedef struct {
    int serial[5][2];
} Ov002RuleSerials;
extern const Ov002RuleSerials gOv002_NoPositionRuleSerials;
extern const int gOv002_PositionRuleCardIds[5];
extern const unsigned int gOv002_OjamaTokenIds[3];
extern const int gOv002_HEROFlashGraveCardIds[4];
/* the three card ids, in the order they are asked for */
extern const int gOv002_ThreeNamedCardIds[3];
extern const int gOv002_ValkyrionTributeCards[3];
extern int gOv002_ExodiaCardIds[5];

#endif
