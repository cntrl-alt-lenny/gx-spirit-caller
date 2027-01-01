#include "game/rtc_date.h"
#include "game/clock_read.h"
#include "game/rtc_state.h"

extern int RTC_GetDayOfWeek(RtcDate *date);
extern int RTCi_WriteRawStatus2Async();

/* The clock chip's registers as the other processor leaves them in the shared memory. Numbers are
 * packed decimal digits. */
typedef struct {
    unsigned year : 8;
    unsigned month : 5;
    unsigned pad : 3;
    unsigned day : 6;
    unsigned rest : 10;
} DateBits;

typedef struct {
    unsigned hour : 6;
    unsigned pad0 : 2;
    unsigned minute : 7;
    unsigned pad1 : 1;
    unsigned second : 7;
    unsigned rest : 9;
} TimeBits;

/* Each of the three parts counts only if its bit is set. */
typedef struct {
    unsigned weekday : 3;
    unsigned pad0 : 4;
    unsigned useWeekday : 1;
    unsigned hour : 6;
    unsigned pad1 : 1;
    unsigned useHour : 1;
    unsigned minute : 7;
    unsigned useMinute : 1;
    unsigned rest : 8;
} AlarmBits;

typedef struct {
    unsigned short alarm1Mode : 4; /* ALARM1_ON, or 0 for off */
    unsigned short pad : 2;
    unsigned short alarm2On : 1;
    unsigned short rest : 9;
} StatusBits;

typedef struct {
    int weekday, hour, minute;
    int use; /* 1 the weekday, 2 the hour, 4 the minute */
} AlarmTime;

#define RTC_ANSWER_DATE ((DateBits *)0x027ffde8)
#define RTC_ANSWER_STATUS ((StatusBits *)0x027ffdea)
#define RTC_ANSWER_TIME ((TimeBits *)0x027ffdec)
#define RTC_ANSWER_ALARM ((AlarmBits *)0x027ffdec)

#define ALARM1_ON 4
#define RTC_MESSAGE_ALARM 0x30 /* comes without a request: an alarm went off */

/* Takes the clock's answers: writes date or time where the caller asked for them, with the packed
 * digits turned into numbers, and tells the callback.
 * Switching an alarm takes two answers: the first brings the status, which is changed and sent back
 * (`pending`), the second ends the request. */
void RtcCommonCallback(int unused, unsigned int message, int error) {
    void (*callback)(int, int);
    RtcDate *date;
    RtcTime *time;
    AlarmTime *alarm;
    int *isOn;
    int result;
    unsigned int type;
    unsigned int status;

    if (error != 0) {
        if (gRtcState.pending != 0) {
            gRtcState.pending = 0;
        }
        if (gRtcState.busy != 0) {
            gRtcState.busy = 0;
        }
        callback = gRtcState.callback;
        if (callback != 0) {
            gRtcState.callback = 0;
            callback(RTC_RESULT_FAILED, gRtcState.arg);
        }
        return;
    }
    type = (unsigned char)((message & 0x7f00) >> 8);
    status = message & 0xff;
    if (type == RTC_MESSAGE_ALARM) {
        if (gRtcState.alarm != 0) {
            gRtcState.alarm();
        }
        return;
    }
    if (status == 0) {
        result = RTC_RESULT_OK;
        switch (gRtcState.command) {
        case RTC_REQUEST_DATE:
            date = gRtcState.out;
            date->year = RtcBCD2HEX(*(unsigned char *)RTC_ANSWER_DATE);
            date->month = RtcBCD2HEX(RTC_ANSWER_DATE->month);
            date->day = RtcBCD2HEX(RTC_ANSWER_DATE->day);
            date->weekday = RTC_GetDayOfWeek(date);
            break;
        case RTC_REQUEST_TIME:
            time = gRtcState.out;
            time->hour = RtcBCD2HEX(RTC_ANSWER_TIME->hour);
            time->minute = RtcBCD2HEX(RTC_ANSWER_TIME->minute);
            time->second = RtcBCD2HEX(RTC_ANSWER_TIME->second);
            break;
        case RTC_REQUEST_DATE_TIME:
            date = gRtcState.out;
            /* the year is read in another way than above only to match */
            date->year = RtcBCD2HEX(*(unsigned int *)RTC_ANSWER_DATE & 0xff);
            date->month = RtcBCD2HEX(RTC_ANSWER_DATE->month);
            date->day = RtcBCD2HEX(RTC_ANSWER_DATE->day);
            date->weekday = RTC_GetDayOfWeek(date);
            time = gRtcState.out2;
            time->hour = RtcBCD2HEX(RTC_ANSWER_TIME->hour);
            time->minute = RtcBCD2HEX(RTC_ANSWER_TIME->minute);
            time->second = RtcBCD2HEX(RTC_ANSWER_TIME->second);
            break;
        case RTC_REQUEST_ALARM1_IS_ON:
            isOn = gRtcState.out;
            switch (RTC_ANSWER_STATUS->alarm1Mode) {
            case ALARM1_ON:
                *isOn = 1;
                break;
            default:
                *isOn = 0;
                break;
            }
            break;
        case RTC_REQUEST_ALARM2_IS_ON:
            isOn = gRtcState.out;
            if (RTC_ANSWER_STATUS->alarm2On) {
                *isOn = 1;
            } else {
                *isOn = 0;
            }
            break;
        case RTC_REQUEST_ALARM_TIME:
            alarm = gRtcState.out;
            alarm->weekday = RTC_ANSWER_ALARM->weekday;
            alarm->hour = RtcBCD2HEX(RTC_ANSWER_ALARM->hour);
            alarm->minute = RtcBCD2HEX(RTC_ANSWER_ALARM->minute);
            alarm->use = 0;
            if (RTC_ANSWER_ALARM->useWeekday) {
                alarm->use += 1;
            }
            if (RTC_ANSWER_ALARM->useHour) {
                alarm->use += 2;
            }
            if (RTC_ANSWER_ALARM->useMinute) {
                alarm->use += 4;
            }
            break;
        case RTC_REQUEST_SWITCH_ALARM1:
            if (gRtcState.pending == 0) {
                if (*(int *)gRtcState.out == 1) {
                    if (RTC_ANSWER_STATUS->alarm1Mode != ALARM1_ON) {
                        gRtcState.pending++;
                        RTC_ANSWER_STATUS->alarm1Mode = ALARM1_ON;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            gRtcState.pending = 0;
                            result = RTC_RESULT_SEND_FAILED;
                        }
                    }
                } else {
                    if (RTC_ANSWER_STATUS->alarm1Mode != 0) {
                        gRtcState.pending++;
                        RTC_ANSWER_STATUS->alarm1Mode = 0;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            gRtcState.pending = 0;
                            result = RTC_RESULT_SEND_FAILED;
                        }
                    }
                }
            } else {
                gRtcState.pending = 0;
            }
            break;
        case RTC_REQUEST_SWITCH_ALARM2:
            if (gRtcState.pending == 0) {
                if (*(int *)gRtcState.out == 1) {
                    if (RTC_ANSWER_STATUS->alarm2On == 0) {
                        gRtcState.pending++;
                        RTC_ANSWER_STATUS->alarm2On = 1;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            gRtcState.pending = 0;
                            result = RTC_RESULT_SEND_FAILED;
                        }
                    }
                } else {
                    if (RTC_ANSWER_STATUS->alarm2On != 0) {
                        gRtcState.pending++;
                        RTC_ANSWER_STATUS->alarm2On = 0;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            gRtcState.pending = 0;
                            result = RTC_RESULT_SEND_FAILED;
                        }
                    }
                }
            } else {
                gRtcState.pending = 0;
            }
            break;
        case 3: /* these eight bring nothing back */
        case 4:
        case 5:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            gRtcState.pending = 0;
            result = RTC_RESULT_UNKNOWN_COMMAND;
            break;
        }
    } else {
        gRtcState.pending = 0;
        switch (status) {
        case 1:
            result = RTC_RESULT_UNKNOWN_COMMAND;
            break;
        case 2:
            result = RTC_RESULT_5;
            break;
        case 3:
            result = RTC_RESULT_BUSY;
            break;
        case 0:
        case 4:
        default:
            result = RTC_RESULT_FAILED;
            break;
        }
    }
    if (gRtcState.pending == 0) {
        if (gRtcState.busy != 0) {
            gRtcState.busy = 0;
        }
        callback = gRtcState.callback;
        if (callback != 0) {
            gRtcState.callback = 0;
            callback(result, gRtcState.arg);
        }
    }
}
