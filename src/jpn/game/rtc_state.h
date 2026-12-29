#ifndef GAME_RTC_STATE_H
#define GAME_RTC_STATE_H

typedef struct {
    int busy;
    void (*callback)(int result, int arg);
    void *out;
    void *out2;
    int arg;
    unsigned int command;
    int pending;
    void (*alarm)(void);
    int result;                     /* 0x20: returned by RTC_GetDate and RTC_GetTime */
} RtcState;

extern RtcState gRtcState;

#endif
