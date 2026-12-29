#ifndef GAME_OV002_EFFECT_SET_H_
#define GAME_OV002_EFFECT_SET_H_

enum { OV002_EFFECT_SET_COUNT = 65 };

typedef struct {
    short field, set;
} EffectSetPair;

extern EffectSetPair gOv002_DuelEffectSetByField[OV002_EFFECT_SET_COUNT];

#endif
