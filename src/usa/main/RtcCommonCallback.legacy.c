typedef struct {
    int year, month, day, weekday;
} Date;

typedef struct {
    int busy;
    void (*callback)(int, int);
    Date *out;
    Date *out2;
    int arg;
    unsigned command;
    int pending;
    void (*alarm)(void);
} State;

extern State data_021a8358;
extern int RtcBCD2HEX(unsigned int bcd);
extern int RTC_GetDayOfWeek(Date *date);
extern int RTCi_WriteRawStatus2Async();

typedef struct {
    unsigned year : 8;
    unsigned month : 5;
    unsigned pad : 3;
    unsigned day : 6;
    unsigned rest : 10;
} DateBits;

typedef struct {
    unsigned second : 6;
    unsigned pad0 : 2;
    unsigned minute : 7;
    unsigned pad1 : 1;
    unsigned hour : 7;
    unsigned rest : 9;
} TimeBits;

typedef struct {
    unsigned mode : 3;
    unsigned pad0 : 4;
    unsigned flag0 : 1;
    unsigned minute : 6;
    unsigned pad1 : 1;
    unsigned flag1 : 1;
    unsigned hour : 7;
    unsigned flag2 : 1;
    unsigned rest : 8;
} AlarmBits;

typedef struct {
    unsigned short mode : 4;
    unsigned short pad : 2;
    unsigned short flag : 1;
    unsigned short rest : 9;
} StatusBits;

void RtcCommonCallback(int unused, unsigned int message, int error) {
    void (*callback)(int, int);
    Date *out;
    int result;
    unsigned int type;
    unsigned int status;

    if (error != 0) {
        if (data_021a8358.pending != 0) {
            data_021a8358.pending = 0;
        }
        if (data_021a8358.busy != 0) {
            data_021a8358.busy = 0;
        }
        callback = data_021a8358.callback;
        if (callback != 0) {
            data_021a8358.callback = 0;
            callback(6, data_021a8358.arg);
        }
        return;
    }
    type = (unsigned char)((message & 0x7f00) >> 8);
    status = message & 0xff;
    if (type == 0x30) {
        if (data_021a8358.alarm != 0) {
            data_021a8358.alarm();
        }
        return;
    }
    if (status == 0) {
        result = 0;
        switch (data_021a8358.command) {
        case 0:
            out = data_021a8358.out;
            out->year = RtcBCD2HEX(*(unsigned char *)0x027ffde8);
            out->month = RtcBCD2HEX(((DateBits *)0x027ffde8)->month);
            out->day = RtcBCD2HEX(((DateBits *)0x027ffde8)->day);
            out->weekday = RTC_GetDayOfWeek(out);
            break;
        case 1:
            out = data_021a8358.out;
            out->year = RtcBCD2HEX(((TimeBits *)0x027ffdec)->second);
            out->month = RtcBCD2HEX(((TimeBits *)0x027ffdec)->minute);
            out->day = RtcBCD2HEX(((TimeBits *)0x027ffdec)->hour);
            break;
        case 2:
            out = data_021a8358.out;
            out->year = RtcBCD2HEX(*(unsigned int *)0x027ffde8 & 0xff);
            out->month = RtcBCD2HEX(((DateBits *)0x027ffde8)->month);
            out->day = RtcBCD2HEX(((DateBits *)0x027ffde8)->day);
            out->weekday = RTC_GetDayOfWeek(out);
            out = data_021a8358.out2;
            out->year = RtcBCD2HEX(((TimeBits *)0x027ffdec)->second);
            out->month = RtcBCD2HEX(((TimeBits *)0x027ffdec)->minute);
            out->day = RtcBCD2HEX(((TimeBits *)0x027ffdec)->hour);
            break;
        case 6:
            out = data_021a8358.out;
            switch (((StatusBits *)0x027ffdea)->mode) {
            case 4:
                out->year = 1;
                break;
            default:
                out->year = 0;
                break;
            }
            break;
        case 7:
            out = data_021a8358.out;
            if (((StatusBits *)0x027ffdea)->flag) {
                out->year = 1;
            } else {
                out->year = 0;
            }
            break;
        case 8:
            out = data_021a8358.out;
            out->year = ((AlarmBits *)0x027ffdec)->mode;
            out->month = RtcBCD2HEX(((AlarmBits *)0x027ffdec)->minute);
            out->day = RtcBCD2HEX(((AlarmBits *)0x027ffdec)->hour);
            out->weekday = 0;
            if (((AlarmBits *)0x027ffdec)->flag0) {
                out->weekday += 1;
            }
            if (((AlarmBits *)0x027ffdec)->flag1) {
                out->weekday += 2;
            }
            if (((AlarmBits *)0x027ffdec)->flag2) {
                out->weekday += 4;
            }
            break;
        case 9:
            if (data_021a8358.pending == 0) {
                if (data_021a8358.out->year == 1) {
                    if (((StatusBits *)0x027ffdea)->mode != 4) {
                        data_021a8358.pending++;
                        ((StatusBits *)0x027ffdea)->mode = 4;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            data_021a8358.pending = 0;
                            result = 3;
                        }
                    }
                } else {
                    if (((StatusBits *)0x027ffdea)->mode != 0) {
                        data_021a8358.pending++;
                        ((StatusBits *)0x027ffdea)->mode = 0;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            data_021a8358.pending = 0;
                            result = 3;
                        }
                    }
                }
            } else {
                data_021a8358.pending = 0;
            }
            break;
        case 10:
            if (data_021a8358.pending == 0) {
                if (data_021a8358.out->year == 1) {
                    if (((StatusBits *)0x027ffdea)->flag == 0) {
                        data_021a8358.pending++;
                        ((StatusBits *)0x027ffdea)->flag = 1;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            data_021a8358.pending = 0;
                            result = 3;
                        }
                    }
                } else {
                    if (((StatusBits *)0x027ffdea)->flag != 0) {
                        data_021a8358.pending++;
                        ((StatusBits *)0x027ffdea)->flag = 0;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            data_021a8358.pending = 0;
                            result = 3;
                        }
                    }
                }
            } else {
                data_021a8358.pending = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            data_021a8358.pending = 0;
            result = 4;
            break;
        }
    } else {
        data_021a8358.pending = 0;
        switch (status) {
        case 1:
            result = 4;
            break;
        case 2:
            result = 5;
            break;
        case 3:
            result = 1;
            break;
        case 0:
        case 4:
        default:
            result = 6;
            break;
        }
    }
    if (data_021a8358.pending == 0) {
        if (data_021a8358.busy != 0) {
            data_021a8358.busy = 0;
        }
        callback = data_021a8358.callback;
        if (callback != 0) {
            data_021a8358.callback = 0;
            callback(result, data_021a8358.arg);
        }
    }
}
