#ifndef GAME_SOUND_THREADS_H_
#define GAME_SOUND_THREADS_H_

struct OSThread;
struct OSMutex;

extern struct OSThread gSoundStreamThread;
extern struct OSMutex gSoundMutex0;
extern struct OSMutex gSoundMutex3;
extern struct OSThread gSoundLoaderThread;

#endif /* GAME_SOUND_THREADS_H_ */
