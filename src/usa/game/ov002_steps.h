/* Step functions for the scene, duel and turn. */
#ifndef GAME_OV002_STEPS_H_
#define GAME_OV002_STEPS_H_

typedef int (*Ov002Step)(void);

extern Ov002Step gOv002_DuelSceneSteps[];
extern Ov002Step gOv002_DuelSteps[];
extern Ov002Step gOv002_TurnSteps[];

#endif
