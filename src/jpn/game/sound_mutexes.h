#ifndef GAME_SOUND_MUTEXES_H_
#define GAME_SOUND_MUTEXES_H_

#include <nitro/os_thread.h>

extern OSMutex gSndMutex;
extern OSMutex gSndStreamPlayerMutex;
extern OSMutex gSoundLoaderMutex;
extern OSMutex gSoundStreamMutex;

#endif
