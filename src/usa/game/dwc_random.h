#ifndef GAME_DWC_RANDOM_H_
#define GAME_DWC_RANDOM_H_

typedef struct {
    unsigned long long x;
    unsigned long long mul;
    unsigned long long add;
} RandContext;

extern RandContext gDwcRandomState;

#endif
