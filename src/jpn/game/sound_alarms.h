#ifndef GAME_SOUND_ALARMS_H_
#define GAME_SOUND_ALARMS_H_

typedef struct {
    void (*handler)(void *arg);
    void *arg;
    unsigned char tag;
} AlarmHandler;

extern AlarmHandler gSNDi_AlarmHandlers[8];

#endif
