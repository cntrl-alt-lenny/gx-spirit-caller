#ifndef GAME_OV002_EFFECT_SET_H_
#define GAME_OV002_EFFECT_SET_H_

/* Ov002_InitDuelEffects indexes the same list from two labels a halfword apart. */
typedef struct { short field, set; } EffectSetPair;
extern EffectSetPair gOv002_DuelEffectSetByField[];
/* The second label points at the set column of the first pair. */
extern short gOv002_DuelPlaceEffectSets[][2];

#endif
