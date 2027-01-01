/* game/main_core.h — shared declarations for ARM9 main. */
#ifndef GAME_MAIN_CORE_H_
#define GAME_MAIN_CORE_H_

#include "game/types.h"

/* gObject3dState.objects: the original also has this address by itself. */
struct Object3d;
extern struct Object3d *gObject3dState_Objects;

#endif /* GAME_MAIN_CORE_H_ */
