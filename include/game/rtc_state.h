#ifndef GAME_RTC_STATE_H
#define GAME_RTC_STATE_H

/* RtcState.command: what the running request does with the clock's answer. Only the first two are
 * asked for in this game; RtcCommonCallback shows what the others do. */
enum {
    RTC_REQUEST_DATE = 0,
    RTC_REQUEST_TIME = 1,
    RTC_REQUEST_DATE_TIME = 2,
    RTC_REQUEST_ALARM1_IS_ON = 6,
    RTC_REQUEST_ALARM2_IS_ON = 7,
    RTC_REQUEST_ALARM_TIME = 8,
    RTC_REQUEST_SWITCH_ALARM1 = 9,
    RTC_REQUEST_SWITCH_ALARM2 = 10
};

/* What the RTC_ functions return and the callback gets. */
enum {
    RTC_RESULT_OK = 0,
    RTC_RESULT_BUSY = 1,            /* another request runs */
    RTC_RESULT_SEND_FAILED = 3,
    RTC_RESULT_UNKNOWN_COMMAND = 4,
    RTC_RESULT_5 = 5,               /* the other processor's answer 2; meaning open */
    RTC_RESULT_FAILED = 6
};

typedef struct {
    int busy;
    void (*callback)(int result, int arg);
    void *out;
    void *out2;
    int arg;
    unsigned int command;           /* 0x14: RTC_REQUEST_... */
    int pending;
    void (*alarm)(void);
    int result;                     /* 0x20: returned by RTC_GetDate and RTC_GetTime */
} RtcState;

extern RtcState gRtcState;

#endif
