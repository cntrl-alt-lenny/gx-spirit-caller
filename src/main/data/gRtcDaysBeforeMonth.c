/* RTC_ConvertDateToDay indexes by month starting at 1 and adds the leap day separately. */
int gRtcDaysBeforeMonth[13] = {
    0, 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334,
};
