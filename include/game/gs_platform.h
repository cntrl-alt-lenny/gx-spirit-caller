#ifndef GAME_GS_PLATFORM_H_
#define GAME_GS_PLATFORM_H_

int Gs_GetMilliseconds(void);
int Gs_OpenSocket(int family, int type, int protocol);  /* -1: failed */

#endif /* GAME_GS_PLATFORM_H_ */
