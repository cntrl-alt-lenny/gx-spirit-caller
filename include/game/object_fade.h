#ifndef GAME_OBJECT_FADE_H_
#define GAME_OBJECT_FADE_H_

typedef struct {
    int active;
    int value;
    short start;
    short end;
    short duration;
    short elapsed;
} FadeState;
extern FadeState gObject3dFade;

#endif
