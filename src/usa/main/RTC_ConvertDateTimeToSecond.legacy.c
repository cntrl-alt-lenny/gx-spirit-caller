extern int RTCi_ConvertTimeToSecond(int *time);
struct RtcDate;
extern unsigned int RTC_ConvertDateToDay(struct RtcDate *date);

long long RTC_ConvertDateTimeToSecond(void *date, void *time) {
    int days = RTC_ConvertDateToDay(date);
    int secs;
    if (days == -1) {
        return -1;
    }
    secs = RTCi_ConvertTimeToSecond(time);
    if (secs == -1) {
        return -1;
    }
    return (long long)days * 86400 + secs;
}
