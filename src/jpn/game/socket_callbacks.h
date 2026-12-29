#ifndef GAME_SOCKET_CALLBACKS_H_
#define GAME_SOCKET_CALLBACKS_H_

typedef void *(*AllocFn)(int, int);
typedef void (*FreeFn)(int block, void *p, int size);
extern AllocFn gSocAlloc;
extern FreeFn gSocFree;
typedef void (*fn_02074720_t)(void *q);
extern fn_02074720_t gCpsFree;
extern void (*gCpsNotify)(void);

#endif
