#ifndef GAME_RTC_DATE_H_
#define GAME_RTC_DATE_H_

/* The year counts from 2000. */
typedef struct {
    int year, month, day, weekday;
} RtcDate;

typedef struct {
    int hour, minute, second;
} RtcTime;

#endif /* GAME_RTC_DATE_H_ */
