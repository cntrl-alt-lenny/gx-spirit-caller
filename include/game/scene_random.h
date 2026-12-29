#ifndef GAME_SCENE_RANDOM_H_
#define GAME_SCENE_RANDOM_H_

typedef struct {
    unsigned long long seed, multiplier, increment;     /* the step wraps at 64 bits */
} SceneRandom;
extern SceneRandom gRandom;

#endif /* GAME_SCENE_RANDOM_H_ */
