#ifndef GAME_SCENE_RANDOM_H_
#define GAME_SCENE_RANDOM_H_

typedef struct {
    unsigned long long seed, multiplier, increment;     /* the step wraps at 64 bits */
} SceneRandom;
extern SceneRandom gRandom;

/* A random number from 0 to limit - 1. */
static inline unsigned int Random_Below(unsigned int limit) {
    gRandom.seed = gRandom.multiplier * gRandom.seed + gRandom.increment;
    return (unsigned int)(((unsigned long long)(unsigned int)(gRandom.seed >> 32) * limit) >> 32);
}

#endif /* GAME_SCENE_RANDOM_H_ */
