/* Labels at individual fields of the two battle cards. */
#ifndef GAME_OV002_BATTLE_FIELDS_H_
#define GAME_OV002_BATTLE_FIELDS_H_

#include "ov002_battle.h"

typedef struct {
    int value;
    char pad4[sizeof(Ov002BattleCard) - sizeof(int)];
} Ov002BattleField;

extern Ov002BattleField gOv002_BattleSides_EffectSuppression[];
/* Separate labels keep the original loads for the two sides' stats. */
/* mode */
extern Ov002BattleField gOv002_BattleSides_Defending[];
extern Ov002BattleField gOv002_BattleSides_BaseAttack[];
extern Ov002BattleField gOv002_BattleStats_BaseDefense[];
/* atk */
extern Ov002BattleField gOv002_BattleStats_Attack[];
/* def */
extern Ov002BattleField gOv002_BattleStats_Defense[];
extern Ov002BattleField gOv002_BattleSides_Type[];
/* destroy */
extern Ov002BattleField gOv002_BattleDestroyed[];

#endif
