/* game/alarm.h: alarms, functions called at a set time (OS_SetAlarm, OSi_InsertAlarm).
 *
 * From our own matched code; the names are ours. Times are in ticks of OS_GetTick. */
#ifndef GAME_ALARM_H_
#define GAME_ALARM_H_

typedef struct Alarm Alarm;
struct Alarm {
    void (*handler)(void *arg); /* NULL when the alarm is not set */
    void *arg;                  /* 0x04 */
    unsigned int tag;           /* 0x08 */
    unsigned long long time;    /* 0x0c: when it is due */
    Alarm *prev;                /* 0x14 */
    Alarm *next;                /* 0x18 */
    unsigned long long period;  /* 0x1c: 0 for an alarm that rings once */
    unsigned long long start;   /* 0x24: of the first period */
};                              /* 0x2c bytes */

/* Sorted by time, the next one first. */
typedef struct {
    Alarm *head;
    Alarm *tail;
} AlarmQueue;

extern AlarmQueue gOSi_AlarmQueue;

#endif /* GAME_ALARM_H_ */
