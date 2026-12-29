#ifndef GAME_RUNTIME_STATE_H_
#define GAME_RUNTIME_STATE_H_

#include "game/types.h"

/* Initialise the runtime, seed its random generator, sort arrays and handle termination. */

extern int Rand_Next(void);
extern int Runtime_RaiseSignal(int n);
extern void Runtime_SetRandomSeed(u32 seed);
extern void Runtime_SortArray(void *base, u32 count, u32 size, int (*compare)(const void *,
    const void *));
extern void __call_static_initializers(void);
extern void __destroy_global_chain(void);
extern void abort(void);
extern void exit(int arg);
extern int rand(void);

extern char BuildInfo[];

typedef void (*ctor_fn)(void);
extern ctor_fn ARM9_CTOR_START[];

#endif /* GAME_RUNTIME_STATE_H_ */
