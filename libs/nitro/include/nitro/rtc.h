/* nitro/rtc.h: the clock.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_RTC_H_
#define NITRO_RTC_H_

#ifdef __cplusplus
extern "C" {
#endif

void RTC_Init(void);
int RTC_GetDate(void *date);
int RTC_GetTime(void *time);
long long RTC_ConvertDateTimeToSecond(const void *date, const void *time);

#ifdef __cplusplus
}
#endif

#endif
